#include "Application.h"

#include <GLFW/glfw3.h>

Application::Application()
{
}

Application::~Application()
{
    m_Core.FreeCommandBuffers(m_NumberOfImages, &m_CommandBuffers[0]);
}

void Application::Verbose(bool verbose)
{
    m_Core.Verbose(verbose);
}

void Application::Init(const char* pAppName, GLFWwindow* window)
{
    m_Core.Init(pAppName, window);
    m_NumberOfImages = m_Core.GetNumberOfImages();
    CreateCommandBuffers();
}

void Application::RenderScene()
{
}


void Application::CreateCommandBuffers()
{
    m_CommandBuffers.resize(m_NumberOfImages);
    m_Core.CreateCommandBuffers(m_NumberOfImages, &m_CommandBuffers[0]);
}
