#pragma once

#include "Util.h"
#include "Device.h"
#include "nQueue.h"

#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

namespace Nutty {

    class Core
    {
        public:
            Core();
            ~Core();

            void Init(const char* pAppName, GLFWwindow* pWindow);
            void Verbose(bool enableVerboseDebugCallback);

            VkDevice& GetDevice();

            uint32_t GetNumberOfImages(); 

            void CreateCommandBuffers(uint32_t numberOfCmdBuf, VkCommandBuffer* cmdBuffs);
            void FreeCommandBuffers(uint32_t numberOfCmdBuf, VkCommandBuffer* cmdBuffs);

            Ref<nQueue> GetQueue();
            VkImage GetImage(uint32_t index);

            VkRenderPass CreateSimpleRenderPass();
            void DestroyRenderPass(VkRenderPass& renderPass);

            std::vector<VkFramebuffer> CreateFramebuffers(VkRenderPass renderPass);
            void DestroyFramebuffers(uint32_t numOfFramebuffers, VkFramebuffer* framebuffers);
        private:
            void CreateInstance(const char* pAppName);
            void CreateDebugCallback();
            void CreateSurface(GLFWwindow* pWindow);
            void CreateDevice();
            void CreateSwapchain();
            void CreateCommandPool();
        public:
            static bool s_VerboseDC;
        private:
            VkInstance m_Instance;
            VkDebugUtilsMessengerEXT m_DebugMessenger;
            VkSurfaceKHR m_Surface;

            VulkanPhysicalDevices m_PhysicalDevices;
            uint32_t m_QueueFamily;

            // This is a logical device handle to the selected physical device
            VkDevice m_Device;
            VkSwapchainKHR m_Swapchain;
            VkSurfaceFormatKHR m_SwapchainSurfaceFormat;
            std::vector<VkImage> m_Images;
            std::vector<VkImageView> m_ImageViews;

            std::vector<VkFramebuffer> m_Framebuffers;

            VkCommandPool m_CommandPool;
            Ref<nQueue> m_Queue;
    };

}
