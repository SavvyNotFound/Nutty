#pragma once

#include "Util.h"

#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

namespace Nutty {

    class Core
    {
        public:
            Core();
            ~Core();

            void Init(const char* pAppName, GLFWwindow* pWindow);
        private:
            void CreateInstance(const char* pAppName);
            void CreateDebugCallback();
            void CreateSurface(GLFWwindow* pWindow);
        private:
            VkInstance m_Instance = VK_NULL_HANDLE;
            VkDebugUtilsMessengerEXT m_DebugMessenger = VK_NULL_HANDLE;
            VkSurfaceKHR m_Surface;
    };

}
