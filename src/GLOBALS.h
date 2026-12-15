#pragma once

#include <cstdint>
#include <string>
#include <GLFW/glfw3.h>

const uint32_t WINDOW_WIDTH  = 1080;
const uint32_t WINDOW_HEIGHT = 720;
const std::string WINDOW_NAME = "Nutty";

inline GLFWwindow* window = nullptr;
