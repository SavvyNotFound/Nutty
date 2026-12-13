#include "nQueue.h"

#include "Wrapper.h"

namespace Nutty {

    nQueue::nQueue()
    {
    }

    nQueue::~nQueue()
    {
    }

    void nQueue::Init(VkDevice device, VkSwapchainKHR swapchain, uint32_t queueFamily, uint32_t queueIndex)
    {
        m_Device = device;
        m_Swapchain = swapchain;

        vkGetDeviceQueue(device, queueFamily, queueIndex, &m_Queue);
        NUTTY_INFO("Acquired Queue");

        CreateSemaphores();
    }

    void nQueue::Destroy()
    {
        vkDestroySemaphore(m_Device, m_SemPresentComplete, NULL);
        vkDestroySemaphore(m_Device, m_SemRenderComplete, NULL);
        NUTTY_INFO("Destroyed semaphores succesfully");
    }

    uint32_t nQueue::AcquireNextImage()
    {
        uint32_t imageIndex = 0;
        chk(vkAcquireNextImageKHR(m_Device, m_Swapchain, UINT64_MAX, m_SemPresentComplete, NULL, &imageIndex),
                "vkAcquireNextImageKHR error");
        return imageIndex;
    }

    void nQueue::SubmitSync(VkCommandBuffer cmdBuf)
    {
        VkSubmitInfo submitInfo = {
            .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
            .pNext = NULL,
            .waitSemaphoreCount = 0,
            .pWaitSemaphores = VK_NULL_HANDLE,
            .pWaitDstStageMask = VK_NULL_HANDLE,
            .commandBufferCount = 1,
            .pCommandBuffers = &cmdBuf,
            .signalSemaphoreCount = 0,
            .pSignalSemaphores = VK_NULL_HANDLE
        };

        chk(vkQueueSubmit(m_Queue, 1, &submitInfo, NULL), "vkQueueSubmit error");
    }

    void nQueue::SubmitAsync(VkCommandBuffer cmdBuf)
    {
        VkPipelineStageFlags waitFlags = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;

        VkSubmitInfo submitInfo = {
            .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
            .pNext = NULL,
            .waitSemaphoreCount = 1,
            .pWaitSemaphores = &m_SemPresentComplete,
            .pWaitDstStageMask = &waitFlags,
            .commandBufferCount = 1,
            .pCommandBuffers = &cmdBuf,
            .signalSemaphoreCount = 1,
            .pSignalSemaphores = &m_SemRenderComplete
        };

        chk(vkQueueSubmit(m_Queue, 1, &submitInfo, NULL), "vkQueueSubmit error");
    }

    void nQueue::Present(uint32_t imageIndex)
    {
        VkPresentInfoKHR presentInfo = {
            .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
            .pNext = NULL,
            .waitSemaphoreCount = 1,
            .pWaitSemaphores = &m_SemRenderComplete,
            .swapchainCount = 1,
            .pSwapchains = &m_Swapchain,
            .pImageIndices = &imageIndex
        };

        chk(vkQueuePresentKHR(m_Queue, &presentInfo), "vkQueuePresentKHR error");
    }

    void nQueue::WaitIdle()
    {
        NUTTY_INFO("Queue: Waiting idle...");
        vkQueueWaitIdle(m_Queue);
    }

    void nQueue::CreateSemaphores()
    {
        m_SemPresentComplete = CreateSemaphore(m_Device);
        m_SemRenderComplete = CreateSemaphore(m_Device);
    }

}
