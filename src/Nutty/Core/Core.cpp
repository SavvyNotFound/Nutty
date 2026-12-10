#include "Core.h"

#include <GLFW/glfw3.h>

#include <vector>

static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(
            VkDebugUtilsMessageSeverityFlagBitsEXT severity,
            VkDebugUtilsMessageTypeFlagsEXT type,
            const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
            void* pUserData
        )
{
    NUTTY_WARN("Debug Callback: {}", pCallbackData->pMessage);
    NUTTY_WARN("    Severity    : {}", Nutty::GetDebugSeverityStr(severity));
    NUTTY_WARN("    Type        : {}", Nutty::GetDebugType(type));
    NUTTY_WARN("    Object      :\n");

    for (uint32_t i = 0; i < pCallbackData->objectCount; i++)
        NUTTY_WARN("\t\t\t{}\n", pCallbackData->pObjects[i].objectHandle);

    return VK_FALSE; // calling func shouldn't be aborted
}

namespace Nutty {

    Core::Core()
    {
        NUTTY_INFO("Initiating Startup...");
    }

    Core::~Core()
    {
        NUTTY_INFO("Initiating Destruction...");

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

    void Core::Init(const char* pAppName, GLFWwindow* pWindow)
    {
        CreateInstance(pAppName);
        CreateDebugCallback();
        CreateSurface(pWindow);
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
}
