#include "Application.h"

#include <GLFW/glfw3.h>

Application::Application()
{
}

Application::~Application()
{
    m_Queue->WaitIdle();
    m_Queue.reset();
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
    // TEMP: Change into proper fix, not just wait for syncc ;-;
    m_Queue->WaitIdle();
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
        VkImageMemoryBarrier presentToClearBarrier = {
            .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
            .pNext = NULL,
            .srcAccessMask = VK_ACCESS_MEMORY_READ_BIT,
            .dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
            .oldLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .image = m_Core.GetImage(i),
            .subresourceRange = imageRange
        };

        // change layout to be optimal for presenting
        VkImageMemoryBarrier clearToPresentBarrier = {
            .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
            .pNext = NULL,
            .srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
            .dstAccessMask = VK_ACCESS_MEMORY_READ_BIT,
            .oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            .newLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
            .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .image = m_Core.GetImage(i),
            .subresourceRange = imageRange
        };

        Nutty::BeginCommandBuffer(m_CommandBuffers[i], VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT);

        vkCmdPipelineBarrier(m_CommandBuffers[i], VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                0,                          // dependency flag
                0, NULL,                    // memory barriers
                0, NULL,                    // buffer memory barriers
                1, &presentToClearBarrier   // image memory barriers
        );
        vkCmdClearColorImage(m_CommandBuffers[i], m_Core.GetImage(i), VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &clearColor, 1, &imageRange);

        vkCmdPipelineBarrier(m_CommandBuffers[i], VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
                0,                          
                0, NULL,                    
                0, NULL,                    
                1, &clearToPresentBarrier   
        );

        Nutty::EndCommandBuffer(m_CommandBuffers[i]);
    }
    NUTTY_INFO("Recorded command buffer");
}
