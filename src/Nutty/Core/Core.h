#pragma once

#include "Util.h"
#include "Device.h"
#include "nQueue.h"
#include "Window.h"
#include "nMemory.h"

#include <vulkan/vulkan.h>

namespace Nutty {

    class Core
    {
        public:
            Core();
            ~Core();

            void Init(const char* appName, Ref<Window> window);
            void Verbose(bool enableVerboseDebugCallback);

            VkDevice& GetDevice();

            uint32_t GetNumberOfImages(); 

            void CreateCommandBuffers(uint32_t numberOfCmdBuf, VkCommandBuffer* cmdBuffs);
            void FreeCommandBuffers(uint32_t numberOfCmdBuf, VkCommandBuffer* cmdBuffs);

            BufferAndMemory CreateVertexBuffer(const void* vertices, size_t size);

            Ref<nQueue> GetQueue();
            VkImage GetImage(uint32_t index);

            VkRenderPass CreateSimpleRenderPass();
            void DestroyRenderPass(VkRenderPass& renderPass);

            std::vector<VkFramebuffer> CreateFramebuffers(VkRenderPass renderPass);
            void DestroyFramebuffers(uint32_t numOfFramebuffers, VkFramebuffer* framebuffers);
        private:
            void CreateInstance(const char* appName);
            void CreateDebugCallback();
            void CreateSurface(Ref<Window> window);
            void CreateDevice();
            void CreateSwapchain();
            void CreateCommandPool();

            uint32_t GetMemoryTypeIndex(const uint32_t memoryBitType, VkMemoryPropertyFlags flags);
            BufferAndMemory CreateBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags memoryProps);
            void CopyBuffer(const VkBuffer dst, const VkBuffer src, size_t size);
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

            VkCommandBuffer m_CopyCommandBuffer;
    };

}
