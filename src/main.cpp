#include "Application.h"

#include <GLFW/glfw3.h>

#include <cstdint>

uint32_t WINDOW_WIDTH  = 1080;
uint32_t WINDOW_HEIGHT = 720;
std::string WINDOW_NAME = "Nutty";

GLFWwindow* window = nullptr;

void GLFW_KeyCallback(GLFWwindow* window, int key, int scanCode, int action, int mods);

int main(int argc, char** argv)
{
    NUTTY_ASSERT(glfwInit(), "Failed to create window!");
    NUTTY_ASSERT(glfwVulkanSupported(), "Device doesn't support Vulkan!");

    bool verbose = false;
    if (argc > 1)
    {
        for (int i = 1; i < argc; i++)
        {
            if (std::string(argv[i]) == "--verbose" || std::string(argv[i]) == "-v")
                verbose = true;
        }
    }

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_WIDTH, WINDOW_NAME.c_str(), NULL, NULL);

    {
        // TODO: Make a proper window class and proper application workflow
        // scoped so app destroys, vulkan destroys, then only window destroy, otherwise segfault
        Application app;
        app.Verbose(verbose);
        app.Init(WINDOW_NAME.c_str(), window);

        if (!window)
        {
            glfwTerminate();
            NUTTY_ASSERT(false, "Failed to create valid window!");
        }

        glfwSetKeyCallback(window, GLFW_KeyCallback);

        while (!glfwWindowShouldClose(window))
        {
            app.RenderScene();
            glfwPollEvents();
            // Used in event where I have to emulate window closing, 
            // Wayland don't give me window till I have a proper valid working swapchain capable of doing certain work
            // glfwSetWindowShouldClose(window, true);
        }
    }

    glfwTerminate();
}

void GLFW_KeyCallback(GLFWwindow* window, int key, int scanCode, int action, int mods)
{
    if ((key == GLFW_KEY_ESCAPE) && (action == GLFW_PRESS)) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}
