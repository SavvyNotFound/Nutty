#include "Application.h"

// TODO: MAKE A PROPER APP GETTER
#define WINDOW_WIDTH 1080
#define WINDOW_HEIGHT 720

Application::Application()
{
}

Application::~Application()
{
    m_Queue->WaitIdle();
    m_Queue.reset();

    m_Pipeline.reset();

    vkDestroyShaderModule(m_Core.GetDevice(), m_VS, NULL);
    vkDestroyShaderModule(m_Core.GetDevice(), m_FS, NULL);
    NUTTY_INFO("Succesfully destroyed shaders");

    m_Core.DestroyFramebuffers(m_Framebuffers.size(), &m_Framebuffers[0]);
    m_Core.DestroyRenderPass(m_RenderPass);
    m_Core.FreeCommandBuffers(m_NumberOfImages, &m_CommandBuffers[0]);
}

void Application::Verbose(bool verbose)
{
    m_Core.Verbose(verbose);
}

void Application::Init(const char* pAppName, Nutty::Ref<Nutty::Window> window)
{
    m_Window = window;
    m_Core.Init(pAppName, m_Window->GetNativeWindow());
    m_NumberOfImages = m_Core.GetNumberOfImages();
    m_Queue = m_Core.GetQueue();
    m_RenderPass = m_Core.CreateSimpleRenderPass();
    m_Framebuffers = m_Core.CreateFramebuffers(m_RenderPass);
    CreateShaders();
    CreatePipeline();
    CreateCommandBuffers();
    RecordCommandBuffers();
}

void Application::RenderScene()
{
    uint32_t imageIndex = m_Queue->AcquireNextImage();

    m_Queue->SubmitAsync(m_CommandBuffers[imageIndex]);

    m_Queue->Present(imageIndex);
    // TEMP: Change into proper fix, not just wait for syncc ;-;
    m_Queue->WaitIdle();
}

void Application::CreatePipeline()
{
    m_Pipeline = Nutty::CreateRef<Nutty::GraphicsPipeline>(m_Core.GetDevice(), m_Window, m_RenderPass, m_VS, m_FS);
}

void Application::CreateCommandBuffers()
{
    m_CommandBuffers.resize(m_NumberOfImages);
    m_Core.CreateCommandBuffers(m_NumberOfImages, &m_CommandBuffers[0]);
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
                .width = WINDOW_WIDTH,
                .height = WINDOW_HEIGHT
            }
        },
        .clearValueCount = 1,
        .pClearValues = &clearValue
    };

    for (uint32_t i = 0; i < m_CommandBuffers.size(); i++)
    {
        Nutty::BeginCommandBuffer(m_CommandBuffers[i], VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT);
            
        renderPassBeginInfo.framebuffer = m_Framebuffers[i];

        vkCmdBeginRenderPass(m_CommandBuffers[i], &renderPassBeginInfo, VK_SUBPASS_CONTENTS_INLINE);

        // The pipeline is bound to cmd buf, not the other way around even if we do it like that,
        // cmd buf hold it
        // not pipeline hold cmd buf
        m_Pipeline->Bind(m_CommandBuffers[i]);

        uint32_t vertexCount = 3;
        uint32_t instanceCount = 2;
        uint32_t firstVertex = 0;
        uint32_t firstInstance = 0;

        vkCmdDraw(m_CommandBuffers[i], vertexCount, instanceCount, firstVertex, firstInstance);

        vkCmdEndRenderPass(m_CommandBuffers[i]);

        Nutty::EndCommandBuffer(m_CommandBuffers[i]);
    }
    NUTTY_INFO("Recorded command buffer");
}

void Application::CreateShaders()
{
    NUTTY_INFO("Creating Shaders");
    m_VS = Nutty::CreateShaderModuleFromText(m_Core.GetDevice(), "Shaders/test.vert");
    m_FS = Nutty::CreateShaderModuleFromText(m_Core.GetDevice(), "Shaders/test.frag");
    NUTTY_INFO("Succesfully Created Shaders");
}
