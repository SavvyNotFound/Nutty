#include "Application.h"

#include <GLFW/glfw3.h>

Application::Application()
{
}

Application::~Application()
{
    m_Core.FreeCommandBuffers(m_NumberOfImages, &m_CommandBuffers[0]);
}

void Application::Verbose(bool verbose)
{
    m_Core.Verbose(verbose);
}

void Application::Init(const char* pAppName, GLFWwindow* window)
{
    m_Core.Init(pAppName, window);
    m_NumberOfImages = m_Core.GetNumberOfImages();
    m_Queue = m_Core.GetQueue();
    CreateCommandBuffers();
    RecordCommandBuffers();
}

void Application::RenderScene()
{
    uint32_t imageIndex = m_Queue->AcquireNextImage();

    m_Queue->SubmitAsync(m_CommandBuffers[imageIndex]);

    m_Queue->Present(imageIndex);
}


void Application::CreateCommandBuffers()
{
    m_CommandBuffers.resize(m_NumberOfImages);
    m_Core.CreateCommandBuffers(m_NumberOfImages, &m_CommandBuffers[0]);
}

void Application::RecordCommandBuffers()
{
    VkClearColorValue clearColor = { 0.117f, 0.117f, 0.117f, 1.0f };

    VkImageSubresourceRange imageRange = {
        .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
        .baseMipLevel = 0,
        .levelCount = 1,
        .baseArrayLayer = 0,
        .layerCount = 1
    };

    for (uint32_t i = 0; i < m_CommandBuffers.size(); i++)
    {
        Nutty::BeginCommandBuffer(m_CommandBuffers[i], VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT);
        vkCmdClearColorImage(m_CommandBuffers[i], m_Core.GetImage(i), VK_IMAGE_LAYOUT_GENERAL, &clearColor, 1, &imageRange);
        Nutty::EndCommandBuffer(m_CommandBuffers[i]);
    }
    NUTTY_INFO("Recorded command buffer");
}
