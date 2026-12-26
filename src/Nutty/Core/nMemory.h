#pragma once

#include "Nutty/Core/Util.h"

namespace Nutty {

    struct BufferAndMemory
    {
        BufferAndMemory() {}

        VkBuffer Buffer = NULL;
        VkDeviceMemory Memory = NULL;
        VkDeviceSize AllocationSize = 0;

        void Destroy(VkDevice device);
    };

}
