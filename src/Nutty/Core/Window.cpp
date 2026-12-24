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

    Window::Window(WindowSpecification spec)
    {
        m_Specification = spec;
        InitWindow();
    }

    Window::Window(const std::string& name, glm::vec2 size)
    {
        WindowSpecification tSpec = {
            .Name = name,
            .Size = size
        };
        m_Specification = tSpec;
        InitWindow();
    }

    Window::Window(const std::string& name, uint32_t width, uint32_t height)
    {
        WindowSpecification tSpec = {
            .Name = name,
            .Size = {width, height}
        };
        m_Specification = tSpec;
        InitWindow();
    }

    Window::~Window()
    {
        glfwSetWindowShouldClose(m_Window, true);
        glfwDestroyWindow(m_Window);
    }

    void Window::InitWindow()
    {
        m_Window = glfwCreateWindow(m_Specification.Size.x, m_Specification.Size.y, m_Specification.Name.c_str(), NULL, NULL);
        if (!m_Window)
            DestroyWindowSystem();
        NUTTY_ASSERT(m_Window, "Failed to create window!!");
    }

    bool Window::CreateVulkanSurface(VkInstance instance, VkSurfaceKHR& surface)
    {
        NUTTY_ASSERT(m_Window, "Creating a vulkan surface requires a valid glfw window");
        chk(glfwCreateWindowSurface(instance, m_Window, NULL, &surface), "Failed to create window surface");
        return true;
    }

    void Window::SetTitle(std::string title)
    {
        m_Specification.Name = title;
        glfwSetWindowTitle(m_Window, title.c_str());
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
