#pragma once

#include "Util.h"

#include <vector>

namespace Nutty {

    struct PhysicalDevice
    {
        VkPhysicalDevice m_PhysicalDevice;
        VkPhysicalDeviceProperties m_DeviceProperties;
        std::vector<VkQueueFamilyProperties> m_QueueFamilyProperties;
        std::vector<VkBool32> m_QueueSupportsPresent;
        std::vector<VkSurfaceFormatKHR> m_SurfaceFormats;
        VkSurfaceCapabilitiesKHR m_SurfaceCapabilities;
        VkPhysicalDeviceMemoryProperties m_MemoryProperties;
        std::vector<VkPresentModeKHR> m_PresentModes;
        VkPhysicalDeviceFeatures m_Features;
    };

    class VulkanPhysicalDevices
    {
        public:
            VulkanPhysicalDevices();
            ~VulkanPhysicalDevices();

            void Init(const VkInstance& instance, const VkSurfaceKHR& surface);

            uint32_t SelectDevice(VkQueueFlags requiredQueueType, bool supportsPresent);

            // Required valid device, must be called after SelectDevice
            const PhysicalDevice& Selected() const;

            void SetVerbose(bool verbose);
        public:
            static bool s_Verbose;
        private:
            std::vector<PhysicalDevice> m_Devices;
            int m_DeviceIndex = -1;
    };

}
