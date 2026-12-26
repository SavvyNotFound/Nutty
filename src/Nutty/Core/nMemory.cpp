#include "nMemory.h"

namespace Nutty {

    void BufferAndMemory::Destroy(VkDevice device)
    {
        vkDestroyBuffer(device, Buffer, NULL);
        NUTTY_ASSERT(false, "Not implemented BufferAndMemory::Destroy yet");
    }

}
