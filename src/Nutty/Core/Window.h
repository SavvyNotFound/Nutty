#pragma once

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <vector>
#include <string>

#include "Nutty/Core/Util.h"

namespace Nutty {

    bool InitWindowSystem();
    bool DestroyWindowSystem();

    struct WindowSpecification
    {
        std::string Name = "Nutty Application";
        glm::vec2 Size = glm::vec2(1080, 720);
    };

    class Window
    {
        public:
            Window(WindowSpecification spec);
            Window(const std::string& name, glm::vec2 size);
            Window(const std::string& name, uint32_t width, uint32_t height);
            ~Window();

            void PollEvents();
            bool Running();

            std::vector<const char*> GetRequiredVulkanExtensions();
            GLFWwindow* GetNativeWindow() { return m_Window; }
            bool CreateVulkanSurface(VkInstance instance, VkSurfaceKHR& surface);

            const std::string& Name() const { return m_Specification.Name; }
            void SetTitle(std::string title);

            const glm::vec2& Size() const { return m_Specification.Size; }
        private:
            void InitWindow();
        private:
            GLFWwindow* m_Window = nullptr;
            bool m_Running = false;
            WindowSpecification m_Specification;
    };

}
