#include "Nutty/Application.h"

#include <GLFW/glfw3.h>

#include <cstdint>

// TODO: PROPER EVENTS
void GLFW_KeyCallback(GLFWwindow* window, int key, int scanCode, int action, int mods);

int main(int argc, char** argv)
{
    glm::vec2 windowSize = { 1080, 720 };
    const char* windowName = "Nutty";

    bool verbose = false;
    if (argc > 1)
        for (int i = 1; i < argc; i++)
            if (std::string(argv[i]) == "--verbose" || std::string(argv[i]) == "-v") verbose = true;

    Nutty::InitWindowSystem();
    Nutty::Ref<Nutty::Window> window = Nutty::CreateRef<Nutty::Window>(windowName, windowSize);

    {
        // scoped so app destroys, vulkan destroys, then only window destroy, otherwise segfault
        Application app;
        app.Verbose(verbose);
        app.Init(window->Name().c_str(), window);

        // TODO: Make proper events?
        glfwSetKeyCallback(window->GetNativeWindow(), GLFW_KeyCallback);

        while (window->Running())
        {
            app.RenderScene();
            window->PollEvents();
        }
    }

    Nutty::DestroyWindowSystem();
}

void GLFW_KeyCallback(GLFWwindow* window, int key, int scanCode, int action, int mods)
{
    if ((key == GLFW_KEY_ESCAPE) && (action == GLFW_PRESS)) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}
