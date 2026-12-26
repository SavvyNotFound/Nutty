#include "nMemory.h"

namespace Nutty {

    void BufferAndMemory::Destroy(VkDevice device)
    {
        if (Memory) {
            vkFreeMemory(device, Memory, NULL);
        }

        if (Buffer) {
            vkDestroyBuffer(device, Buffer, NULL);
        }
    }

}
