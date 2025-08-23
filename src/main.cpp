#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <fstream>

#include "config.h"

#include "shader.h"
#include "vertex_buffer.h"
#include "index_buffer.h"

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

    Shader shader(conf::VERTEX_SHADER_PATH, conf::FRAGMENT_SHADER_PATH);
    shader.unbind();

    GLfloat vertecies[] = 
    {
        -0.5f, -0.5f * float(sqrt(3)) / 3,
		0.5f, -0.5f * float(sqrt(3)) / 3,
		0.0f, 0.5f * float(sqrt(3)) * 2 / 3,
        -0.5f, 0.7f
    };

    unsigned int indexes[] = 
    {
        0, 1, 2, 3, 2, 1
    };
    
    
    float center_x = conf::WIN_WIDTH/2;
    float center_y = conf::WIN_HEIGHT/2;

    
    GLuint VAO;
    glGenVertexArrays(1,&VAO);
    glBindVertexArray(VAO);
    
    vertex_buffer vbo;
    vbo.load_data(&vertecies, sizeof(vertecies), GL_STATIC_DRAW);
    vbo.bind();

    index_buffer ibo;
    ibo.load_data(&indexes, (sizeof(indexes) / sizeof(indexes[0])) );
    ibo.bind();

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 2, 0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(VAO);
    
    while(!glfwWindowShouldClose(window)){
        
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glBindVertexArray(VAO);
        vbo.bind();
        ibo.bind();
        shader.bind();

        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);


        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}