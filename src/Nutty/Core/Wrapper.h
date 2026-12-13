#pragma once

#include "Core.h"

namespace Nutty {

    void BeginCommandBuffer(VkCommandBuffer cmdBuf, VkCommandBufferUsageFlags flags);
    void EndCommandBuffer(VkCommandBuffer cmdBuf);

    VkSemaphore CreateSemaphore(VkDevice device);

}
