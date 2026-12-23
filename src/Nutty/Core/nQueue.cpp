#include "nQueue.h"

#include "Nutty/Core/Wrapper.h"
#include "Nutty/Application.h"

namespace Nutty {

    nQueue::nQueue()
    {
    }

    nQueue::~nQueue()
    {
    }

    void nQueue::Init(VkDevice device, VkSwapchainKHR swapchain, uint32_t queueFamily, uint32_t queueIndex, uint32_t numOfImages)
    {
        m_Device = device;
        m_Swapchain = swapchain;
        m_NumberOfImages = numOfImages;

        vkGetDeviceQueue(device, queueFamily, queueIndex, &m_Queue);
        NUTTY_INFO("Acquired Queue");

        CreateSyncObjects();
    }

    void nQueue::Destroy()
    {
        for (auto& sem : m_ImageAvailableSemaphore)
            vkDestroySemaphore(m_Device, sem, NULL);

        for (auto& sem : m_RenderCompleteSemaphore)
            vkDestroySemaphore(m_Device, sem, NULL);
        NUTTY_INFO("Destroyed semaphores succesfully");

        for (auto& fence : m_FencesForInFlight)
            vkDestroyFence(m_Device, fence, NULL);
        NUTTY_INFO("Destroyed fences succesfully");
    }

    uint32_t nQueue::AcquireNextImage()
    {
        vkWaitForFences(m_Device, 1, &m_FencesForInFlight[m_CurrentFrameIndex], VK_TRUE, UINT64_MAX);

        uint32_t imageIndex = 0;
        chk(
            vkAcquireNextImageKHR(
                m_Device,
                m_Swapchain, 
                UINT64_MAX, 
                m_ImageAvailableSemaphore[m_CurrentFrameIndex], 
                NULL, 
                &imageIndex
            ),
            "vkAcquireNextImageKHR error"
        );

        if ((m_ImagesInFlight[imageIndex] != VK_NULL_HANDLE) &&
                (m_ImagesInFlight[imageIndex] != m_FencesForInFlight[m_CurrentFrameIndex]))
            vkWaitForFences(m_Device, 1, &m_ImagesInFlight[imageIndex], VK_TRUE, UINT64_MAX);

        m_ImagesInFlight[imageIndex] = m_FencesForInFlight[m_CurrentFrameIndex];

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

    void nQueue::SubmitAsync(VkCommandBuffer cmdBuf, uint32_t imageIndex)
    {
        VkPipelineStageFlags waitFlags[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };

        VkSubmitInfo submitInfo = {
            .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
            .pNext = NULL,
            .waitSemaphoreCount = 1,
            .pWaitSemaphores = &m_ImageAvailableSemaphore[m_CurrentFrameIndex],
            .pWaitDstStageMask = waitFlags,
            .commandBufferCount = 1,
            .pCommandBuffers = &cmdBuf,
            .signalSemaphoreCount = 1,
            .pSignalSemaphores = &m_RenderCompleteSemaphore[imageIndex]
        };

        vkResetFences(m_Device, 1, &m_FencesForInFlight[m_CurrentFrameIndex]);
        chk(vkQueueSubmit(m_Queue, 1, &submitInfo, m_FencesForInFlight[m_CurrentFrameIndex]),
                "vkQueueSubmit error");
    }

    void nQueue::Present(uint32_t imageIndex)
    {
        VkPresentInfoKHR presentInfo = {
            .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
            .pNext = NULL,
            .waitSemaphoreCount = 1,
            .pWaitSemaphores = &m_RenderCompleteSemaphore[imageIndex],
            .swapchainCount = 1,
            .pSwapchains = &m_Swapchain,
            .pImageIndices = &imageIndex
        };

        chk(vkQueuePresentKHR(m_Queue, &presentInfo),
                "vkQueuePresentKHR error");

        m_CurrentFrameIndex = (m_CurrentFrameIndex + 1) % m_NumberOfImages;
    }

    void nQueue::WaitIdle()
    {
        NUTTY_INFO("Queue: Waiting idle...");
        vkQueueWaitIdle(m_Queue);
    }

    void nQueue::CreateSyncObjects()
    {
        m_NumberOfImages = Application::Get().GetCore()->GetNumberOfImages();

        m_ImageAvailableSemaphore.resize(m_NumberOfImages);
        m_RenderCompleteSemaphore.resize(m_NumberOfImages);
        m_FencesForInFlight.resize(m_NumberOfImages);
        m_ImagesInFlight.resize(m_NumberOfImages, VK_NULL_HANDLE);

        for (auto& sem : m_ImageAvailableSemaphore)
            sem = CreateSemaphore(m_Device);

        for (auto& sem : m_RenderCompleteSemaphore)
            sem = CreateSemaphore(m_Device);

        VkFenceCreateInfo fenceCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
            .pNext = NULL,
            .flags = VK_FENCE_CREATE_SIGNALED_BIT
        };

        for (auto& fence : m_FencesForInFlight)
            chk(vkCreateFence(m_Device, &fenceCreateInfo, NULL, &fence),
                    "vkCreateFence error");
    }

}
