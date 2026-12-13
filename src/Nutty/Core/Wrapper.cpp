#include "Wrapper.h"

namespace Nutty {

    void BeginCommandBuffer(VkCommandBuffer cmdBuf, VkCommandBufferUsageFlags flags)
    {
        VkCommandBufferBeginInfo cmdBufBeginInfo = {
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
            .pNext = 0,
            .flags = flags,
            .pInheritanceInfo = NULL
        };

        chk(vkBeginCommandBuffer(cmdBuf, &cmdBufBeginInfo), "vkBeginCommandBuffer error");
    }

    void EndCommandBuffer(VkCommandBuffer cmdBuf)
    {
        Nutty::chk(vkEndCommandBuffer(cmdBuf), "vkEndCommandBuffer error");
    }

    VkSemaphore CreateSemaphore(VkDevice device)
    {
        VkSemaphoreCreateInfo semCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
            .pNext = NULL,
            .flags = 0
        };

        VkSemaphore semaphore;
        chk(vkCreateSemaphore(device, &semCreateInfo, NULL, &semaphore), "vkCreateSemaphore error");
        return semaphore;
    }
}
