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
        private:
            VkInstance m_Instance = nullptr;
    };

}
