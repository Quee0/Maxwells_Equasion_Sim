#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <fstream>

#include "config.h"

#include "renderer.h"

int main()
{
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    

    GLFWwindow *window = glfwCreateWindow(conf::WIN_WIDTH, conf::WIN_HEIGHT, conf::WIN_NAME, NULL, NULL);
    glfwMakeContextCurrent(window);

    gladLoadGL();
    glViewport(0, 0, conf::WIN_WIDTH, conf::WIN_HEIGHT);

    renderer rend(conf::VERTEX_SHADER_PATH, conf::FRAGMENT_SHADER_PATH);
    
    rend.grid_init(conf::WIN_WIDTH, conf::WIN_HEIGHT, 50, 50);

    while(!glfwWindowShouldClose(window)){
        
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        rend.grid_draw();
        rend.draw();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}