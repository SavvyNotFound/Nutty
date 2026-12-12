#include "Application.h"

#include <GLFW/glfw3.h>

Application::Application()
{
}

Application::~Application()
{
}

void Application::Verbose(bool verbose)
{
    m_Core.Verbose(verbose);
}

void Application::Init(const char* pAppName, GLFWwindow* window)
{
    m_Core.Init(pAppName, window);
}

void Application::RenderScene()
{
}
