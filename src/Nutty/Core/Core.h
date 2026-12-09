#pragma once

#include "Util.h"

#include <vulkan/vulkan.h>

namespace Nutty {

    class Core
    {
        public:
            Core();
            ~Core();

            void Init(const char* pAppName);
        private:
            void CreateInstance(const char* pAppName);
            void CreateDebugCallback();
        private:
            VkInstance m_Instance = VK_NULL_HANDLE;
            VkDebugUtilsMessengerEXT m_DebugMessenger = VK_NULL_HANDLE;
    };

}
