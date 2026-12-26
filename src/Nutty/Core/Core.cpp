#include "Core.h"

#include "Nutty/Application.h"

#include "Nutty/Core/Log.h"
#include "Nutty/Core/Device.h"
#include "Nutty/Core/Wrapper.h"

#include <vector>

static VkSurfaceFormatKHR ChooseSurfaceFormatAndColorspace(const std::vector<VkSurfaceFormatKHR>& surfaceFormat);
static uint32_t ChooseNumberOfImages(const VkSurfaceCapabilitiesKHR& surfaceCapabilities);
static VkPresentModeKHR ChoosePresentMode(const std::vector<VkPresentModeKHR>& presentModes);
static VkImageView CreateImageView(VkDevice device, VkImage image, VkFormat format, VkImageAspectFlags aspectFlags, 
        VkImageViewType viewType, uint32_t layerCount, uint32_t mipLevels);

static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(
            VkDebugUtilsMessageSeverityFlagBitsEXT severity,
            VkDebugUtilsMessageTypeFlagsEXT type,
            const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
            void* pUserData
        )
{
    auto Log = [=]<typename... Args>(
                std::format_string<Args...> fmt,
                Args&&... args
            ) 
    {
        switch (severity)
        {
            case VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT:
                if (Nutty::Core::s_VerboseDC)
                    NUTTY_TRACE(fmt, std::forward<Args>(args)...);
                break;
            case VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
                if (Nutty::Core::s_VerboseDC)
                    NUTTY_INFO(fmt, std::forward<Args>(args)...);
                break;
            case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
                NUTTY_WARN(fmt, std::forward<Args>(args)...);
                break;
            case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
                NUTTY_ERROR(fmt, std::forward<Args>(args)...);
                break;
            case VK_DEBUG_UTILS_MESSAGE_SEVERITY_FLAG_BITS_MAX_ENUM_EXT:
                NUTTY_ERROR("My LSP won't shut up if I don't handle this and I dont wanna disable it");
            default:
                NUTTY_ASSERT(false, "Unknown / Unexpected severity in DebugCallback!!");
                break;
        }
    };

    Log("Debug Callback: {}", pCallbackData->pMessage);
    Log("    Severity: {}", Nutty::GetDebugSeverityStr(severity));
    Log("    Type: {}", Nutty::GetDebugType(type));
    Log("    Objects:\n");

    for (uint32_t i = 0; i < pCallbackData->objectCount; i++)
        Log("\t\t\t{}\n", pCallbackData->pObjects[i].objectHandle);

    return VK_FALSE; // calling func shouldn't be aborted
}

namespace Nutty {

    bool Core::s_VerboseDC = false;

    Core::Core()
    {
        NUTTY_INFO("Initiating Startup...");
        m_Queue = CreateRef<nQueue>();
    }

    Core::~Core()
    {
        NUTTY_INFO("Initiating Destruction...");

        vkDeviceWaitIdle(m_Device);
        NUTTY_INFO("Device: Waiting Idle...");
        m_Queue->WaitIdle();

        vkFreeCommandBuffers(m_Device, m_CommandPool, 1, &m_CopyCommandBuffer);
        NUTTY_INFO("Command Pool: Freed copy command buffer");

        vkDestroyCommandPool(m_Device, m_CommandPool, NULL);
        NUTTY_INFO("Succesfully destroyed command pool");

        m_Queue->Destroy();
        m_Queue.reset();

        for (int i = 0; i < m_ImageViews.size(); i++)
            vkDestroyImageView(m_Device, m_ImageViews[i], NULL);
        NUTTY_INFO("Succesfully Destroyed image views");

        vkDestroySwapchainKHR(m_Device, m_Swapchain, NULL);
        NUTTY_INFO("Succesfully Destroyed swapchain");

        vkDestroyDevice(m_Device, NULL);
        NUTTY_INFO("Succesfully Destroyed device");

        PFN_vkDestroySurfaceKHR vkDestroySurface = VK_NULL_HANDLE;
        vkDestroySurface = (PFN_vkDestroySurfaceKHR)vkGetInstanceProcAddr(m_Instance, "vkDestroySurfaceKHR");
        NUTTY_ASSERT(vkDestroySurface, "Cannot find address of vkDestroySurface");
        vkDestroySurface(m_Instance, m_Surface, NULL);
        NUTTY_INFO("Destroyed window surface");

        PFN_vkDestroyDebugUtilsMessengerEXT vkDestroyDebugUtilsMessenger = VK_NULL_HANDLE;
        vkDestroyDebugUtilsMessenger = (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(m_Instance, "vkDestroyDebugUtilsMessengerEXT");
        NUTTY_ASSERT(vkDestroyDebugUtilsMessenger, "Cannot find address of vkDestroyDebugUtilsMessengerEXT");
        vkDestroyDebugUtilsMessenger(m_Instance, m_DebugMessenger, NULL);
        NUTTY_INFO("Destroyed debug utils messenger");

        vkDestroyInstance(m_Instance, nullptr);
        NUTTY_INFO("Destroyed Vulkan Instance");
    }

    void Core::Verbose(bool enableVerboseDebugCallback)
    {
        s_VerboseDC = enableVerboseDebugCallback;
        m_PhysicalDevices.SetVerbose(s_VerboseDC);
    }

    void Core::Init(const char* appName, Ref<Window> window)
    {
        CreateInstance(appName);
        CreateDebugCallback();
        CreateSurface(window);
        m_PhysicalDevices.Init(m_Instance, m_Surface);
        m_QueueFamily = m_PhysicalDevices.SelectDevice(VK_QUEUE_GRAPHICS_BIT, true);
        CreateDevice();
        CreateSwapchain();
        CreateCommandPool();
        m_Queue->Init(m_Device, m_Swapchain, m_QueueFamily, 0, GetNumberOfImages());
        CreateCommandBuffers(1, &m_CopyCommandBuffer);
    }


    void Core::CreateCommandBuffers(uint32_t numberOfCmdBuf, VkCommandBuffer* cmdBuffs)
    {
        VkCommandBufferAllocateInfo cmdBufAllocInfo = {
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
            .pNext = NULL,
            .commandPool = m_CommandPool,
            .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
            .commandBufferCount = numberOfCmdBuf
        };

        chk(vkAllocateCommandBuffers(m_Device, &cmdBufAllocInfo, cmdBuffs),
                "vkAllocateCommandBuffers error");
        NUTTY_INFO("Succesfully allocated command buffer (count: {})", numberOfCmdBuf);
    }

    void Core::FreeCommandBuffers(uint32_t numberOfCmdBuf, VkCommandBuffer* cmdBuffs)
    {
        vkFreeCommandBuffers(m_Device, m_CommandPool, numberOfCmdBuf, cmdBuffs);
        NUTTY_INFO("Succesfully freed command buffer (count: {})", numberOfCmdBuf);
    }

    uint32_t Core::GetNumberOfImages()
    {
        return m_ImageViews.size();
    }

    VkImage Core::GetImage(uint32_t index)
    {
        return m_Images[index];
    }

    Ref<nQueue> Core::GetQueue()
    {
        return m_Queue;
    }

    void Core::CreateInstance(const char* appName)
    {
        std::vector<const char*> Layers = {
            "VK_LAYER_KHRONOS_validation"
        };

        uint32_t count = 0;
        const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&count);

        std::vector<const char*> extensions(glfwExtensions, glfwExtensions + count);
        extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);

        VkApplicationInfo appInfo = {
            .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
            .pNext = NULL,
            .pApplicationName = appName,
            .applicationVersion = VK_MAKE_API_VERSION(0, 1, 0, 0),
            .pEngineName = appName,
            .engineVersion = VK_MAKE_API_VERSION(0, 1, 0, 0),
            .apiVersion = VK_API_VERSION_1_1
        };

        VkInstanceCreateInfo createInfo = {
            .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
            .pNext = NULL,
            .flags = 0,
            .pApplicationInfo = &appInfo,
            .enabledLayerCount = (uint32_t)Layers.size(),
            .ppEnabledLayerNames = Layers.data(),
            .enabledExtensionCount = (uint32_t)extensions.size(),
            .ppEnabledExtensionNames = extensions.data()
        };

        chk(vkCreateInstance(&createInfo, NULL, &m_Instance));
        NUTTY_INFO("Created a Vulkan Instance");
    }

    void Core::CreateDebugCallback()
    {
        VkDebugUtilsMessengerCreateInfoEXT messengerCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT,
            .pNext = NULL,
            .messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
                                VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT |
                                VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
                                VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT,
            .messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                            VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                            VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT,
            .pfnUserCallback = &DebugCallback,
            .pUserData = NULL
        };

        PFN_vkCreateDebugUtilsMessengerEXT vkCreateDebugUtilsMessenger = VK_NULL_HANDLE;
        vkCreateDebugUtilsMessenger = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(m_Instance, "vkCreateDebugUtilsMessengerEXT");
        NUTTY_ASSERT(vkCreateDebugUtilsMessenger, "Cannot find address of vkCreateDebugUtilsMessengerEXT");

        chk(vkCreateDebugUtilsMessenger(m_Instance, &messengerCreateInfo, NULL, &m_DebugMessenger));
    }

    // Not rlly a vertex buffer, more of a storage buffer cause that's how 
    // PVP works (Programmable Vertex Polling)
    BufferAndMemory Core::CreateVertexBuffer(const void* vertices, size_t size)
    {
        // 1. Create Staging Buffer
        VkBufferUsageFlags usageFlags = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
        VkMemoryPropertyFlags memoryProps = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                                            VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

        BufferAndMemory stagingVertexBuffer = CreateBuffer(size, usageFlags, memoryProps);
        
        // 2. Map the mem addr of stage buffer
        void* pMem = NULL;
        VkDeviceSize offset = 0;
        VkMemoryMapFlags memMapFlags = 0;
        chk(vkMapMemory(m_Device, stagingVertexBuffer.Memory, offset, stagingVertexBuffer.AllocationSize, memMapFlags, &pMem),
                "vkMapMemory");
        
        // 3. Copy vertices to staging buffer
        memcpy(pMem, vertices, size);

        // 4. Unmap / Release the mapped memory
        vkUnmapMemory(m_Device, stagingVertexBuffer.Memory);

        // 5. Create final buffer
        usageFlags = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT;
        memoryProps = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
        BufferAndMemory vertexBuffer = CreateBuffer(size, usageFlags, memoryProps);

        // 6. Copy staging buffer to final buffer
        CopyBuffer(vertexBuffer.Buffer, stagingVertexBuffer.Buffer, size);

        // 7. Release staging buffer
        stagingVertexBuffer.Destroy(m_Device);

        return vertexBuffer;
    }

    void Core::CopyBuffer(const VkBuffer dst, const VkBuffer src, size_t size)
    {
        BeginCommandBuffer(m_CopyCommandBuffer, VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT);
        
        VkBufferCopy bufferCopy = {
            .srcOffset = 0,
            .dstOffset = 0,
            .size = size
        };
        vkCmdCopyBuffer(m_CopyCommandBuffer, src, dst, 1, &bufferCopy);

        EndCommandBuffer(m_CopyCommandBuffer);

        m_Queue->SubmitSync(m_CopyCommandBuffer);
        m_Queue->WaitIdle();
    }

    BufferAndMemory Core::CreateBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags memoryProps)
    {
        VkBufferCreateInfo bufferCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
            .size = size,
            .usage = usage,
            .sharingMode = VK_SHARING_MODE_EXCLUSIVE
        };

        BufferAndMemory buffer;

        // 1. Create a buffer
        chk(vkCreateBuffer(m_Device, &bufferCreateInfo, NULL, &buffer.Buffer),
                "vkCreateBuffer");
        NUTTY_INFO("Created buffer");

        // 2. Get buffer memory requirements
        VkMemoryRequirements memoryReqs = {};
        vkGetBufferMemoryRequirements(m_Device, buffer.Buffer, &memoryReqs);
        NUTTY_INFO("Buffer requires {} bytes", (int)memoryReqs.size);

        buffer.AllocationSize = memoryReqs.size;

        // 3. Get Memory type index
        uint32_t memoryTypeIndex = GetMemoryTypeIndex(memoryReqs.memoryTypeBits, memoryProps);

        // 4. Allocate Memory
        VkMemoryAllocateInfo memAllocInfo = {
            .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
            .pNext = NULL,
            .allocationSize = buffer.AllocationSize,
            .memoryTypeIndex = memoryTypeIndex
        };
        chk(vkAllocateMemory(m_Device, &memAllocInfo, NULL, &buffer.Memory),
                "vkAllocateMemory");

        // 5. Bind Memory
        chk(vkBindBufferMemory(m_Device, buffer.Buffer, buffer.Memory, 0),
                "vkBindBufferMemory");

        return buffer;
    }

    void Core::CreateSurface(Ref<Window> window)
    {
        window->CreateVulkanSurface(m_Instance, m_Surface);
        NUTTY_INFO("Created window surface");
    }

    void Core::CreateDevice()
    {
        float queuePriorities[] = { 1.0f };

        VkDeviceQueueCreateInfo queueInfo = {
            .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
            .pNext = NULL,
            .flags = 0, // must be 0, NOTE: Look into why?
            .queueFamilyIndex = m_QueueFamily,
            .queueCount = 1,
            .pQueuePriorities = &queuePriorities[0]
        };

        std::vector<const char*> deviceExtensions = {
            VK_KHR_SWAPCHAIN_EXTENSION_NAME,
            VK_KHR_SHADER_DRAW_PARAMETERS_EXTENSION_NAME
        };

        if (m_PhysicalDevices.Selected().m_Features.geometryShader == VK_FALSE)
            NUTTY_ASSERT(false, "Device doesn't support geometry shader!");

        if (m_PhysicalDevices.Selected().m_Features.tessellationShader == VK_FALSE)
            NUTTY_ASSERT(false, "Device doesn't support tessellation shader!");

        VkPhysicalDeviceFeatures deviceFeatures = { 0 };
        deviceFeatures.geometryShader = VK_TRUE;
        deviceFeatures.tessellationShader = VK_TRUE;

        VkDeviceCreateInfo deviceCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
            .pNext = NULL,
            .flags = 0,
            .queueCreateInfoCount = 1,
            .pQueueCreateInfos = &queueInfo,
            .enabledLayerCount = 0, // DEPRECATED
            .ppEnabledLayerNames = NULL, // DEPRECATED
            .enabledExtensionCount = (uint32_t)deviceExtensions.size(),
            .ppEnabledExtensionNames = deviceExtensions.data(),
            .pEnabledFeatures = &deviceFeatures
        };

        chk(vkCreateDevice(m_PhysicalDevices.Selected().m_PhysicalDevice, &deviceCreateInfo, NULL, &m_Device), 
                "Error during creation of logical device!");

        NUTTY_INFO("Device Created");
    }

    void Core::CreateSwapchain()
    {
        const VkSurfaceCapabilitiesKHR& surfaceCaps = m_PhysicalDevices.Selected().m_SurfaceCapabilities;
        uint32_t numberOfImages = ChooseNumberOfImages(surfaceCaps);

        const std::vector<VkPresentModeKHR>& presentModes = m_PhysicalDevices.Selected().m_PresentModes;
        VkPresentModeKHR presentMode = ChoosePresentMode(presentModes);

        m_SwapchainSurfaceFormat = ChooseSurfaceFormatAndColorspace(m_PhysicalDevices.Selected().m_SurfaceFormats);

        glm::vec2 surfaceExt = {
            surfaceCaps.currentExtent.width,
            surfaceCaps.currentExtent.height
        };
        glm::vec2 windowExt = Application::Get().GetWindow()->Size();

        if (surfaceCaps.currentExtent.width == 0xFFFFFFFF)
            surfaceExt.x = windowExt.x;
        if (surfaceCaps.currentExtent.height == 0xFFFFFFFF)
            surfaceExt.y = windowExt.y;

        VkSwapchainCreateInfoKHR swapchainCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
            .pNext = NULL,
            .flags = 0,
            .surface = m_Surface,
            .minImageCount = numberOfImages,
            .imageFormat = m_SwapchainSurfaceFormat.format,
            .imageColorSpace = m_SwapchainSurfaceFormat.colorSpace,
            .imageExtent = {
                .width  = (uint32_t)surfaceExt.x,
                .height = (uint32_t)surfaceExt.y
            },
            .imageArrayLayers = 1,
            .imageUsage = (VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT),
            .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
            .pQueueFamilyIndices = &m_QueueFamily,
            .preTransform = surfaceCaps.currentTransform,
            .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
            .presentMode = presentMode,
            .clipped = VK_TRUE
        };

        chk(vkCreateSwapchainKHR(m_Device, &swapchainCreateInfo, NULL, &m_Swapchain),
                "vkCreateSwapchainKHR error");
        NUTTY_INFO("Succesfully Created Swapchain");

        uint32_t numberOfSwapchainImages = 0;
        chk(vkGetSwapchainImagesKHR(m_Device, m_Swapchain, &numberOfSwapchainImages, NULL),
                "vkGetSwapchainImagesKHR error (1)");

        m_Images.resize(numberOfSwapchainImages);
        m_ImageViews.resize(numberOfSwapchainImages);
        chk(vkGetSwapchainImagesKHR(m_Device, m_Swapchain, &numberOfSwapchainImages, m_Images.data()),
                "vkGetSwapchainImagesKHR error (2)");
        NUTTY_INFO("Succesfully got images from swapchain");

        int layerCount = 1;
        int mipLevels = 1;
        for (uint32_t i = 0; i < numberOfSwapchainImages; i++)
        {
            m_ImageViews[i] = CreateImageView(m_Device, m_Images[i], m_SwapchainSurfaceFormat.format, 
                    VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_VIEW_TYPE_2D, layerCount, mipLevels);
        }
    }

    void Core::CreateCommandPool()
    {
        VkCommandPoolCreateInfo cmdPoolCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
            .pNext = NULL,
            .flags = 0,
            .queueFamilyIndex = m_QueueFamily
        };

        chk(vkCreateCommandPool(m_Device, &cmdPoolCreateInfo, NULL, &m_CommandPool), 
                "vkCreateCommandPool error");
        NUTTY_INFO("Successfully created command pool");
    }

    VkRenderPass Core::CreateSimpleRenderPass()
    {
        VkAttachmentDescription attachDesc = {
            .flags = 0,
            .format = m_SwapchainSurfaceFormat.format,
            .samples = VK_SAMPLE_COUNT_1_BIT,
            .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
            .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
            .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
            .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR
        };

        VkAttachmentReference attachRef = {
            .attachment = 0,
            .layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL
        };

        VkSubpassDescription subpassDesc = {
            .flags = 0,
            .pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS,
            .inputAttachmentCount = 0,
            .pInputAttachments = NULL,
            .colorAttachmentCount = 1,
            .pColorAttachments = &attachRef,
            .pResolveAttachments = NULL,
            .pDepthStencilAttachment = NULL,
            .preserveAttachmentCount = 0,
            .pPreserveAttachments = NULL
        };

        VkRenderPassCreateInfo renderPassCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
            .pNext = NULL,
            .flags = 0,
            .attachmentCount = 1,
            .pAttachments = &attachDesc,
            .subpassCount = 1,
            .pSubpasses = &subpassDesc,
            .dependencyCount = 0,
            .pDependencies = NULL
        };

        VkRenderPass renderPass;
        chk(vkCreateRenderPass(m_Device, &renderPassCreateInfo, NULL, &renderPass), "vkCreateRenderPass error");
        NUTTY_INFO("Created simple render pass");
        return renderPass;
    }

    std::vector<VkFramebuffer> Core::CreateFramebuffers(VkRenderPass renderPass)
    {
        m_Framebuffers.resize(m_Images.size());

        for (uint32_t i = 0; i < m_Images.size(); i++)
        {
            VkFramebufferCreateInfo fbCreateInfo = {};
            fbCreateInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
            fbCreateInfo.renderPass = renderPass;
            fbCreateInfo.attachmentCount = 1;
            fbCreateInfo.pAttachments = &m_ImageViews[i];
            fbCreateInfo.width = Application::Get().GetWindow()->Size().x;
            fbCreateInfo.height = Application::Get().GetWindow()->Size().y;
            fbCreateInfo.layers = 1;

            chk(vkCreateFramebuffer(m_Device, &fbCreateInfo, NULL, &m_Framebuffers[i]));
        }
        NUTTY_INFO("Succesfully created framebuffers");

        return m_Framebuffers;
    }

    void Core::DestroyRenderPass(VkRenderPass& renderPass)
    {
        vkDestroyRenderPass(m_Device, renderPass, NULL);
        NUTTY_INFO("Successfully destroyed renderpass");
    }

    void Core::DestroyFramebuffers(uint32_t numOfFramebuffers, VkFramebuffer* framebuffers)
    {
        for (uint32_t i = 0; i < numOfFramebuffers; i++)
            vkDestroyFramebuffer(m_Device, *(framebuffers + i), NULL);
        NUTTY_INFO("Successfully destroyed framebuffers");
    }

    uint32_t Core::GetMemoryTypeIndex(const uint32_t memoryBitType, VkMemoryPropertyFlags requiredMemoryFlags)
    {
        const VkPhysicalDeviceMemoryProperties& memoryProps = m_PhysicalDevices.Selected().m_MemoryProperties;

        for (uint32_t i = 0; memoryProps.memoryTypeCount; i++)
        {
            const VkMemoryType& memType = memoryProps.memoryTypes[i];
            uint32_t currBitMask = ( 1 << i);
            bool isCurrentMemoryTypeSurpported = (memoryBitType & currBitMask);
            bool hasRequiredMemoryProperties = ((memType.propertyFlags & requiredMemoryFlags) == requiredMemoryFlags);

            if (isCurrentMemoryTypeSurpported && hasRequiredMemoryProperties)
                return i;
        }

        NUTTY_ASSERT(false, "Cannot find memory type for {} requested memory properties {}", memoryBitType, requiredMemoryFlags);
        return -1;
    }

    VkDevice& Core::GetDevice()
    {
        return m_Device;
    }
}

static VkSurfaceFormatKHR ChooseSurfaceFormatAndColorspace(const std::vector<VkSurfaceFormatKHR>& surfaceFormat)
{
    for (int i = 0; i < surfaceFormat.size(); i++)
    {
        if ((surfaceFormat[i].format == VK_FORMAT_B8G8R8A8_SRGB) &&
                (surfaceFormat[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)) {
            return surfaceFormat[i];
        }
    }

    return surfaceFormat[0];
}

static uint32_t ChooseNumberOfImages(const VkSurfaceCapabilitiesKHR& surfaceCapabilities)
{
    uint32_t requestedNumberOfImages = surfaceCapabilities.minImageCount + 1;
    int finalNumberOfImages = 0;

    if ((surfaceCapabilities.maxImageCount > 0) && (requestedNumberOfImages > surfaceCapabilities.maxImageCount))
        finalNumberOfImages = surfaceCapabilities.maxImageCount;
    else
        finalNumberOfImages = requestedNumberOfImages;
    return finalNumberOfImages;
}

static VkPresentModeKHR ChoosePresentMode(const std::vector<VkPresentModeKHR>& presentModes)
{
    for (int i = 0; i < presentModes.size(); i++)
        if (presentModes[i] == VK_PRESENT_MODE_MAILBOX_KHR)
            return presentModes[i];

    // FIFO always supported!!
    return VK_PRESENT_MODE_FIFO_KHR;
}

static VkImageView CreateImageView(VkDevice device, VkImage image, VkFormat format, VkImageAspectFlags aspectFlags, 
        VkImageViewType viewType, uint32_t layerCount, uint32_t mipLevels)
{
    VkImageViewCreateInfo viewInfo = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .pNext = NULL,
        .flags = 0,
        .image = image,
        .viewType = viewType,
        .format = format,
        .components = {
            .r = VK_COMPONENT_SWIZZLE_IDENTITY,
            .g = VK_COMPONENT_SWIZZLE_IDENTITY,
            .b = VK_COMPONENT_SWIZZLE_IDENTITY,
            .a = VK_COMPONENT_SWIZZLE_IDENTITY
        },
        .subresourceRange = {
            .aspectMask = aspectFlags,
            .baseMipLevel = 0,
            .levelCount = mipLevels,
            .baseArrayLayer = 0,
            .layerCount = layerCount
        }
    };

    VkImageView imageView;
    Nutty::chk(vkCreateImageView(device, &viewInfo, NULL, &imageView), "vkCreateImageView");
    return imageView;
}
