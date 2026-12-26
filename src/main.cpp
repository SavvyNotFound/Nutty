#include "Nutty/Application.h"

// TODO: EVENT CALLBACKS!!!!!!!
void GLFW_KeyCallback(GLFWwindow* window, int key, int scanCode, int action, int mods);

int main(int argc, char** argv)
{
    glm::vec2 windowSize = { 1080, 720 };
    const char* windowName = "Nutty";

    bool verbose = false;
    if (argc > 1)
        for (int i = 1; i < argc; i++)
            if (std::string(argv[i]) == "--verbose" || std::string(argv[i]) == "-v") verbose = true;


    Nutty::ApplicationSpecification appSpec;
    appSpec.Verbose = verbose;
    Nutty::Application app(appSpec);

    glfwSetKeyCallback(app.GetWindow()->GetNativeWindow(), GLFW_KeyCallback);

    app.Run();
}

void GLFW_KeyCallback(GLFWwindow* window, int key, int scanCode, int action, int mods)
{
    if ((key == GLFW_KEY_ESCAPE) && (action == GLFW_PRESS)) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}
