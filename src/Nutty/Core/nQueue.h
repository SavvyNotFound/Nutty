#pragma once

#include "Util.h"

#include <vector>

namespace Nutty {

    class nQueue
    {
        public:
            nQueue();
            ~nQueue();

            void Init(VkDevice device, VkSwapchainKHR swapchain, uint32_t queueFamily, uint32_t queueIndex, uint32_t numOfImages);
            void Destroy();

            uint32_t AcquireNextImage();

            void SubmitSync(VkCommandBuffer cmdBuf);
            void SubmitAsync(VkCommandBuffer cmdBuf, uint32_t imageIndex);

            void Present(uint32_t imageIndex);
            void WaitIdle();
        private:
            void CreateSyncObjects();
        private:
            VkDevice m_Device = VK_NULL_HANDLE;
            VkSwapchainKHR m_Swapchain = VK_NULL_HANDLE;
            VkQueue m_Queue = VK_NULL_HANDLE;

            std::vector<VkSemaphore> m_RenderCompleteSemaphore;
            std::vector<VkSemaphore> m_ImageAvailableSemaphore;

            std::vector<VkFence> m_FencesForInFlight;
            std::vector<VkFence> m_ImagesInFlight;

            uint32_t m_NumberOfImages = 0;
            uint32_t m_CurrentFrameIndex = 0;
    };

}
