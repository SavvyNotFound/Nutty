#pragma once

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <vector>
#include <string>

#include "Nutty/Core/Util.h"

namespace Nutty {

    bool InitWindowSystem();
    bool DestroyWindowSystem();

    class Window
    {
        public:
            Window(const std::string& name, glm::vec2 size);
            Window(const std::string& name, uint32_t width, uint32_t height);
            ~Window();

            void PollEvents();
            bool Running();

            std::vector<const char*> GetRequiredVulkanExtensions();
            GLFWwindow* GetNativeWindow() { return m_Window; }

            const std::string& Name() const { return m_WindowName; }
            const glm::vec2& Size() const { return m_WindowSize; }
        private:
            void InitWindow();
        private:
            GLFWwindow* m_Window = nullptr;
            bool m_Running = false;
            glm::vec2 m_WindowSize = { 0, 0 };
            std::string m_WindowName = "Nutty Window";
    };

}
