#pragma once

#include "Util.h"
#include "Device.h"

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
        private:
            void CreateInstance(const char* pAppName);
            void CreateDebugCallback();
            void CreateSurface(GLFWwindow* pWindow);
            void CreateDevice();
            void CreateSwapchain();
        public:
            static bool s_VerboseDC;
        private:
            VkInstance m_Instance = VK_NULL_HANDLE;
            VkDebugUtilsMessengerEXT m_DebugMessenger = VK_NULL_HANDLE;
            VkSurfaceKHR m_Surface = VK_NULL_HANDLE;

            VulkanPhysicalDevices m_PhysicalDevices;
            uint32_t m_QueueFamily;

            // This is a logical device handle to the selected physical device
            VkDevice m_Device = VK_NULL_HANDLE;
            VkSwapchainKHR m_Swapchain = VK_NULL_HANDLE;
            std::vector<VkImage> m_Images;
            std::vector<VkImageView> m_ImageViews;
    };

}
