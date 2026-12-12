#include "Core.h"

#include "Log.h"
#include "Device.h"

#include <GLFW/glfw3.h>

#include <vector>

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
    }

    Core::~Core()
    {
        NUTTY_INFO("Initiating Destruction...");

        vkDestroyDevice(m_Device, NULL);

        PFN_vkDestroySurfaceKHR vkDestroySurface = VK_NULL_HANDLE;
        vkDestroySurface = (PFN_vkDestroySurfaceKHR)vkGetInstanceProcAddr(m_Instance, "vkDestroySurfaceKHR");
        NUTTY_ASSERT(vkDestroySurface, "Cannot find address of vkDestroySurface");
        vkDestroySurfaceKHR(m_Instance, m_Surface, NULL);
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

    void Core::Init(const char* pAppName, GLFWwindow* pWindow)
    {
        CreateInstance(pAppName);
        CreateDebugCallback();
        CreateSurface(pWindow);
        m_PhysicalDevices.Init(m_Instance, m_Surface);
        m_QueueFamily = m_PhysicalDevices.SelectDevice(VK_QUEUE_GRAPHICS_BIT, true);
        CreateDevice();
    }

    void Core::CreateInstance(const char* pAppName)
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
            .pApplicationName = pAppName,
            .applicationVersion = VK_MAKE_API_VERSION(0, 1, 0, 0),
            .pEngineName = pAppName,
            .engineVersion = VK_MAKE_API_VERSION(0, 1, 0, 0),
            .apiVersion = VK_API_VERSION_1_0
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

    void Core::CreateSurface(GLFWwindow* pWindow)
    {
        chk(glfwCreateWindowSurface(m_Instance, pWindow, NULL, &m_Surface), "Failed to create window surface");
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
}
