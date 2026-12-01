#include "Core.h"

#include <GLFW/glfw3.h>

#include <vector>

namespace Nutty {

    Core::Core()
    {
        NUTTY_INFO("Initiating Startup");
    }

    Core::~Core()
    {
        vkDestroyInstance(m_Instance, nullptr);
        NUTTY_INFO("Destroyed Vulkan Instance");
    }

    void Core::Init(const char* pAppName)
    {
        CreateInstance(pAppName);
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
        extensions.push_back(VK_EXT_DEBUG_REPORT_EXTENSION_NAME);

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

}
