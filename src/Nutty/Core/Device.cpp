#include "Device.h"

static void LogImageUsageFlags(const VkImageUsageFlags& flags);
static void LogMemoryProperty(VkMemoryPropertyFlags PropertyFlags);

namespace Nutty {

    bool VulkanPhysicalDevices::s_Verbose = false;

    VulkanPhysicalDevices::VulkanPhysicalDevices()
    {
    }

    VulkanPhysicalDevices::~VulkanPhysicalDevices()
    {
    }

    void VulkanPhysicalDevices::Init(const VkInstance& instance, const VkSurfaceKHR& surface)
    {
        uint32_t numberOfDevices = 0;
        // You may see that enumerate device is called twice, once with NULL at end
        // the other with not null,
        // first we get number of devices, resize our vector, then we call it again with vector as 3rd arg to store it
        chk(vkEnumeratePhysicalDevices(instance, &numberOfDevices, NULL), "vkEnumeratePhysicalDevices error (1)");

        NUTTY_INFO("Found {} physical devices", numberOfDevices);
        m_Devices.resize(numberOfDevices);

        std::vector<VkPhysicalDevice> devices; // actual vulkan device handle
        devices.resize(numberOfDevices);
        chk(vkEnumeratePhysicalDevices(instance, &numberOfDevices, devices.data()), "vkEnumeratePhysicalDevices error (2)");

        for (uint32_t i = 0; i < numberOfDevices; i++)
        {
            VkPhysicalDevice physicalDevice = devices[i];
            m_Devices[i].m_PhysicalDevice = physicalDevice;

            vkGetPhysicalDeviceProperties(physicalDevice, &m_Devices[i].m_DeviceProperties);

            NUTTY_INFO("Device Name: {}", m_Devices[i].m_DeviceProperties.deviceName);
            uint32_t apiVer = m_Devices[i].m_DeviceProperties.apiVersion;
            NUTTY_INFO("\tAPI Version: {}.{}.{}.{}",
                        VK_API_VERSION_VARIANT(apiVer),
                        VK_API_VERSION_MAJOR(apiVer),
                        VK_API_VERSION_MINOR(apiVer),
                        VK_API_VERSION_PATCH(apiVer)
                    );

            uint32_t numberOfFamilies = 0;
            vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &numberOfFamilies, NULL);
            NUTTY_INFO("\tNumber of Queue families: {}", numberOfFamilies);

            m_Devices[i].m_QueueFamilyProperties.resize(numberOfFamilies);
            m_Devices[i].m_QueueSupportsPresent.resize(numberOfFamilies);

            vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &numberOfFamilies, m_Devices[i].m_QueueFamilyProperties.data());

            for (uint32_t queue = 0; queue < numberOfFamilies; queue++)
            {
                const VkQueueFamilyProperties& queueFamilyProperties = m_Devices[i].m_QueueFamilyProperties[queue];

                NUTTY_INFO("\tFamily: {}, Number queue: {}", queue, queueFamilyProperties.queueCount);
                VkQueueFlags Flags = queueFamilyProperties.queueFlags;
                NUTTY_INFO("\tGFX: {}, Compute: {}, Transfer: {}, Sparse binding: {}",
                            (Flags & VK_QUEUE_GRAPHICS_BIT) ? "Yes" : "No",
                            (Flags & VK_QUEUE_COMPUTE_BIT) ? "Yes" : "No",
                            (Flags & VK_QUEUE_TRANSFER_BIT) ? "Yes" : "No",
                            (Flags & VK_QUEUE_SPARSE_BINDING_BIT) ? "Yes" : "No"
                        );
                chk(vkGetPhysicalDeviceSurfaceSupportKHR(physicalDevice, queue, surface, &(m_Devices[i].m_QueueSupportsPresent[queue])),
                        "vkGetPhysicalDeviceSurfaceSupportKHR error");
            }

            uint32_t numberOfFormats = 0;
            chk(vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, surface, &numberOfFormats, NULL), "vkGetPhysicalDeviceSurfaceFormatsKHR error (1)");
            NUTTY_ASSERT(numberOfFormats > 0, "No Available Formats!!");

            m_Devices[i].m_SurfaceFormats.resize(numberOfFormats);
            chk(vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, surface, &numberOfFormats, m_Devices[i].m_SurfaceFormats.data()),
                    "vkGetPhysicalDeviceSurfaceFormatsKHR error (2)");

            if (s_Verbose)
                for (uint32_t j = 0; j < numberOfFormats; j++)
                {
                    const VkSurfaceFormatKHR& surfaceFormat = m_Devices[i].m_SurfaceFormats[j];
                    // TODO: Implement get GetVkFormatStr and VkGetColorSpaceStr
                    NUTTY_INFO("\tFormat: {}, Color space: {}", (int)surfaceFormat.format, (int)surfaceFormat.colorSpace);
                }

            vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physicalDevice, surface, &(m_Devices[i].m_SurfaceCapabilities));
            LogImageUsageFlags(m_Devices[i].m_SurfaceCapabilities.supportedUsageFlags);

            uint32_t numberOfPresentModes = 0;
            chk(vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, surface, &numberOfPresentModes, NULL), "vkGetPhysicalDeviceSurfacePresentModesKHR error (1)");
            NUTTY_ASSERT(numberOfPresentModes != 0, "Sadly got no present modes!? (no clue how we even got here)");
            m_Devices[i].m_PresentModes.resize(numberOfPresentModes);
            chk(vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, surface, &numberOfPresentModes, m_Devices[i].m_PresentModes.data()), 
                    "vkGetPhysicalDeviceSurfacePresentModesKHR error (2)");
            NUTTY_INFO("\tNumber of present modes: {}", numberOfPresentModes);

            vkGetPhysicalDeviceMemoryProperties(physicalDevice, &(m_Devices[i].m_MemoryProperties));
            NUTTY_INFO("\tNumber of memory types: {}", m_Devices[i].m_MemoryProperties.memoryTypeCount);

            if (s_Verbose)
                for (uint32_t j = 0; j < m_Devices[i].m_MemoryProperties.memoryTypeCount; j++)
                {
                    NUTTY_INFO("{}. Flags: {}, Heap: {}",
                                j,
                                m_Devices[i].m_MemoryProperties.memoryTypes[j].propertyFlags,
                                m_Devices[i].m_MemoryProperties.memoryTypes[j].heapIndex
                            );
                    LogMemoryProperty(m_Devices[i].m_MemoryProperties.memoryTypes[j].propertyFlags);
                }

            vkGetPhysicalDeviceFeatures(m_Devices[i].m_PhysicalDevice, &m_Devices[i].m_Features);
        }
    }

    uint32_t VulkanPhysicalDevices::SelectDevice(VkQueueFlags requiredQueueType, bool supportsPresent)
    {
        for (uint32_t i = 0; i < m_Devices.size(); i++)
        {
            for (uint32_t j = 0; j < m_Devices[i].m_QueueFamilyProperties.size(); j++)
            {
                const VkQueueFamilyProperties& queueFamilyProperties = m_Devices[i].m_QueueFamilyProperties[j];

                if ((queueFamilyProperties.queueFlags & requiredQueueType) && ((bool)m_Devices[i].m_QueueSupportsPresent[j] == supportsPresent))
                {
                    m_DeviceIndex = i;
                    int queueFamily = j;
                    NUTTY_INFO("Using GFX device {} and queue family {}", m_DeviceIndex, queueFamily);
                    return queueFamily;
                }
            }
        }

        NUTTY_ASSERT(false, "Required queue type {} and supports present {} not found", requiredQueueType, supportsPresent);
        return 0;
    }

    const PhysicalDevice& VulkanPhysicalDevices::Selected() const
    {
        if (m_DeviceIndex < 0)
            NUTTY_ASSERT(false, "Incorrect Usage of API: A physical device hasn't yet been selected!");

        return m_Devices[m_DeviceIndex];
    }

    void VulkanPhysicalDevices::SetVerbose(bool verbose)
    {
        s_Verbose = verbose;
    }
}

static void LogImageUsageFlags(const VkImageUsageFlags& flags)
{
    if (flags & VK_IMAGE_USAGE_TRANSFER_SRC_BIT)
        NUTTY_INFO("\tImage usage transfer src is supported");

    if (flags & VK_IMAGE_USAGE_TRANSFER_DST_BIT)
        NUTTY_INFO("\tImage usage transfer dest is supported");

    if (flags & VK_IMAGE_USAGE_SAMPLED_BIT)
        NUTTY_INFO("\tImage usage sampled is supported");

    if (flags & VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT)
        NUTTY_INFO("\tImage usage color attachment is supported");

    if (flags & VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT)
        NUTTY_INFO("\tImage usage depth stencil attachment is supported");

    if (flags & VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT)
        NUTTY_INFO("\tImage usage transient attachment is supported");

    if (flags & VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT)
        NUTTY_INFO("\tImage usage input attachment is supported");
}

static void LogMemoryProperty(VkMemoryPropertyFlags PropertyFlags)
{
    if (PropertyFlags & VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT)
        NUTTY_INFO("\tDEVICE LOCAL");

    if (PropertyFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT)
        NUTTY_INFO("\tHOST VISIBLE");

    if (PropertyFlags & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)
        NUTTY_INFO("\tHOST COHERENT");

    if (PropertyFlags & VK_MEMORY_PROPERTY_HOST_CACHED_BIT)
        NUTTY_INFO("\tHOST CACHED");

    if (PropertyFlags & VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT)
        NUTTY_INFO("\tLAZILY ALLOCATED");

    if (PropertyFlags & VK_MEMORY_PROPERTY_PROTECTED_BIT)
        NUTTY_INFO("\tPROTECTED");
}

