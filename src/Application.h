#pragma once

#include "Nutty/Nutty.h"

struct GLFWwindow;

class Application
{
    public:
        Application();
        ~Application();

        void Init(const char* pAppName, GLFWwindow* window);
        void Verbose(bool verbose);
        void RenderScene();
    private:
        Nutty::Core m_Core;
};
