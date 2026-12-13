#pragma once

#include "Util.h"

namespace Nutty {

    class nQueue
    {
        public:
            nQueue();
            ~nQueue();

            void Init(VkDevice device, VkSwapchainKHR swapchain, uint32_t queueFamily, uint32_t queueIndex);
            void Destroy();

            uint32_t AcquireNextImage();

            void SubmitSync(VkCommandBuffer cmdBuf);
            void SubmitAsync(VkCommandBuffer cmdBuf);

            void Present(uint32_t imageIndex);
            void WaitIdle();
        private:
            void CreateSemaphores();
        private:
            VkDevice m_Device = VK_NULL_HANDLE;
            VkSwapchainKHR m_Swapchain = VK_NULL_HANDLE;
            VkQueue m_Queue = VK_NULL_HANDLE;

            VkSemaphore m_SemRenderComplete;
            VkSemaphore m_SemPresentComplete;
    };

}
