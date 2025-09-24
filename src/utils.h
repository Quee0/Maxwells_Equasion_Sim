#pragma once

#include <GLFW/glfw3.h>
#include "glm/glm.hpp"
#include "config.h"
#include "imgui/imgui.h"

namespace utils{
    glm::vec2 get_cursor_pos(GLFWwindow* &window)
    {
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);
        return glm::vec2((float)xpos, conf::WIN_HEIGHT - (float) ypos);
    }
}