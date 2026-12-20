#include "Window.h"

namespace Nutty {

    bool InitWindowSystem()
    {
        bool ret = false;

        NUTTY_ASSERT(glfwInit(), "Failed to create window!");
        NUTTY_ASSERT(glfwVulkanSupported(), "Device doesn't support Vulkan!");

        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

        ret = true;
        return ret;
    }

    bool DestroyWindowSystem()
    {
        bool ret = false;
        glfwTerminate();

        ret = true;
        return ret;
    }

    Window::Window(const std::string& name, glm::vec2 size)
        : m_WindowSize(size), m_WindowName(name)
    {
        InitWindow();
    }

    Window::Window(const std::string& name, uint32_t width, uint32_t height)
        : m_WindowName(name), m_WindowSize({width, height})
    {
        InitWindow();
    }

    Window::~Window()
    {
        glfwSetWindowShouldClose(m_Window, true);
    }

    void Window::InitWindow()
    {
        m_Window = glfwCreateWindow(m_WindowSize.x, m_WindowSize.y, m_WindowName.c_str(), NULL, NULL);
        if (!m_Window)
            DestroyWindowSystem();
        NUTTY_ASSERT(m_Window, "Failed to create window!!");
    }

    void Window::PollEvents()
    {
        glfwPollEvents();
    }

    bool Window::Running()
    {
        m_Running =! glfwWindowShouldClose(m_Window);
        return m_Running;
    }

    std::vector<const char*> Window::GetRequiredVulkanExtensions()
    {
        uint32_t count = 0;
        const char** windowExtensions = glfwGetRequiredInstanceExtensions(&count);
        std::vector<const char*> WindowExtensions(windowExtensions, windowExtensions + count);
        return WindowExtensions;
    }
}
