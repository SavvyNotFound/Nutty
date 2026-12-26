#include "Application.h"

#include "Core/Shader.h"
#include "Core/Wrapper.h"

namespace Nutty {

    Application* Application::s_Instance = nullptr;

    Application::Application(ApplicationSpecification spec)
    {
        NUTTY_ASSERT(!s_Instance, "Application has already been created!!!");
        s_Instance = this;

        InitWindowSystem();

        m_Specification = spec;
        WindowSpecification wSpec = spec.WindowSpec;
        m_Window = CreateRef<Window>(wSpec);

        m_Running = true;

        Init();
    }

    Application::~Application()
    {
        m_Queue->WaitIdle();
        m_Queue.reset();

        m_Mesh.Destroy(m_Core->GetDevice());

        m_Pipeline.reset();

        vkDestroyShaderModule(m_Core->GetDevice(), m_VS, NULL);
        vkDestroyShaderModule(m_Core->GetDevice(), m_FS, NULL);
        NUTTY_INFO("Succesfully destroyed shaders");

        m_Core->DestroyFramebuffers(m_Framebuffers.size(), &m_Framebuffers[0]);
        m_Core->DestroyRenderPass(m_RenderPass);
        m_Core->FreeCommandBuffers(m_NumberOfImages, &m_CommandBuffers[0]);

        m_Core.reset();
        m_Window.reset();

        DestroyWindowSystem();
    }

    void Application::SetVerbose(bool verbose)
    {
        m_Core->Verbose(verbose);
    }

    void Application::Init()
    {
        m_Core = CreateRef<Core>();
        SetVerbose(m_Specification.Verbose);
        m_Core->Init(m_Specification.WindowSpec.Name.c_str(), m_Window);
        m_NumberOfImages = m_Core->GetNumberOfImages();
        m_Queue = m_Core->GetQueue();
        m_RenderPass = m_Core->CreateSimpleRenderPass();
        m_Framebuffers = m_Core->CreateFramebuffers(m_RenderPass);
        CreateShaders();
        CreateVertexBuffers();
        CreatePipeline();
        CreateCommandBuffers();
        RecordCommandBuffers();
    }

    void Application::Run()
    {
        // TODO: Sort of an event system...
        // TODO: Cause we need input handling now

        // TODO: EVENT DAMN SYSTEM
        // while (m_Running)
        while (m_Window->Running())
        {
            RenderScene();
            m_Window->PollEvents();
        }
    }

    void Application::Rename(const std::string& name)
    {
        m_Specification.Name = name;
        m_Window->SetTitle(name);
    }

    void Application::RenderScene()
    {
        uint32_t imageIndex = m_Queue->AcquireNextImage();

        m_Queue->SubmitAsync(m_CommandBuffers[imageIndex], imageIndex);

        m_Queue->Present(imageIndex);
    }

    void Application::CreatePipeline()
    {
        m_Pipeline = CreateRef<GraphicsPipeline>(m_Core->GetDevice(), m_Window, m_RenderPass, m_VS, m_FS, &m_Mesh, m_NumberOfImages);
    }

    void Application::CreateCommandBuffers()
    {
        m_CommandBuffers.resize(m_NumberOfImages);
        m_Core->CreateCommandBuffers(m_NumberOfImages, &m_CommandBuffers[0]);
    }

    void Application::CreateVertexBuffers()
    {
        std::vector<Vertex> vertices = {
            Vertex({ 0.00f,-0.90f, 0.00f}, { 0.0, -1.0}), // top middle
            Vertex({ 0.90f, 0.90f, 0.00f}, { 1.0,  1.0}), // bottom right
            Vertex({-0.90f, 0.90f, 0.00f}, {-1.0,  1.0})  // bottom left
        };

        m_Mesh.VertexBufferSize = sizeof(vertices[0]) * vertices.size();
        m_Mesh.VertexBuffer = m_Core->CreateVertexBuffer(vertices.data(), m_Mesh.VertexBufferSize);
    }

    void Application::RecordCommandBuffers()
    {
        VkClearColorValue clearColor = { 0.02745f, 0.03137f, 0.04706f, 1.0f };
        VkClearValue clearValue;
        clearValue.color = clearColor;

        VkRenderPassBeginInfo renderPassBeginInfo = {
            .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
            .pNext = NULL,
            .renderPass = m_RenderPass,
            .renderArea = {
                .offset = {
                    .x = 0,
                    .y = 0
                },
                .extent = {
                    .width = (uint32_t)m_Window->Size().x,
                    .height = (uint32_t)m_Window->Size().y
                }
            },
            .clearValueCount = 1,
            .pClearValues = &clearValue
        };

        for (uint32_t i = 0; i < m_CommandBuffers.size(); i++)
        {
            BeginCommandBuffer(m_CommandBuffers[i], VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT);
                
            renderPassBeginInfo.framebuffer = m_Framebuffers[i];

            vkCmdBeginRenderPass(m_CommandBuffers[i], &renderPassBeginInfo, VK_SUBPASS_CONTENTS_INLINE);

            // The pipeline is bound to cmd buf, not the other way around even if we do it like that,
            // cmd buf hold it
            // not pipeline hold cmd buf
            m_Pipeline->Bind(m_CommandBuffers[i], i);

            uint32_t vertexCount = 3;
            uint32_t instanceCount = 1;
            uint32_t firstVertex = 0;
            uint32_t firstInstance = 0;

            vkCmdDraw(m_CommandBuffers[i], vertexCount, instanceCount, firstVertex, firstInstance);

            vkCmdEndRenderPass(m_CommandBuffers[i]);

            EndCommandBuffer(m_CommandBuffers[i]);
        }
        NUTTY_INFO("Recorded command buffer");
    }

    void Application::CreateShaders()
    {
        NUTTY_INFO("Creating Shaders");
        m_VS = CreateShaderModuleFromText(m_Core->GetDevice(), "Shaders/test.vert");
        m_FS = CreateShaderModuleFromText(m_Core->GetDevice(), "Shaders/test.frag");
        NUTTY_INFO("Succesfully Created Shaders");
    }

}
