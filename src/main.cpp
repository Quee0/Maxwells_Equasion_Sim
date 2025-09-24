#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <fstream>

#include "config.h"
#include "utils.h"

#include "renderer.h"

#include "imgui_api.h"

int main()
{
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    

    GLFWwindow *window = glfwCreateWindow(conf::WIN_WIDTH, conf::WIN_HEIGHT, conf::WIN_NAME, NULL, NULL);
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    gladLoadGL();
    glViewport(0, 0, conf::WIN_WIDTH, conf::WIN_HEIGHT);

    renderer rend(conf::VERTEX_GRID_SHADER_PATH, conf::FRAGMENT_GRID_SHADER_PATH, conf::VERTEX_FIELD_SHADER_PATH, conf::FRAGMENT_FIELD_SHADER_PATH);
    rend.grid_init(conf::WIN_WIDTH, conf::WIN_HEIGHT, 50, 50);
    rend.vector_field_init(conf::WIN_WIDTH, conf::WIN_HEIGHT, 50, 50);
    rend.add_charge(glm::vec2(100.0f, 200.0f), 1e-28);
    rend.recalculate_vector_field();
    
    camera_data camera;
    glm::vec2 mouse_pos;
    
    imgui_api api(window);
    
    while(!glfwWindowShouldClose(window)){
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        
        api.start_frame();
        
        mouse_pos = utils::get_cursor_pos(window);
        rend.update_mouse_pos_camera(mouse_pos);
        
        rend.update_view(camera);
        rend.grid_draw();
        rend.update_mouse_charge(mouse_pos, -1e-28);
        rend.recalculate_vector_field();
        rend.vector_field_draw();

        api.handle_topbar(rend, camera);

        api.process_keys(camera);

        api.end_frame();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}