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

    renderer rend(conf::VERTEX_BASE_SHADER_PATH, conf::FRAGMENT_BASE_SHADER_PATH, conf::VERTEX_GRID_SHADER_PATH, conf::FRAGMENT_GRID_SHADER_PATH, conf::VERTEX_FIELD_SHADER_PATH, conf::FRAGMENT_FIELD_SHADER_PATH);
    rend.grid_init(conf::WIN_WIDTH, conf::WIN_HEIGHT, 50, 50);
    rend.vector_field_init(conf::WIN_WIDTH, conf::WIN_HEIGHT, 50, 50);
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
        rend.update_mouse_charge(mouse_pos, api.mouse_charge);
        rend.recalculate_vector_field();
        
        if(api.flag_draw_grid) rend.grid_draw();
        if(api.flag_draw_vector_field_e)rend.vector_field_draw();
        if(api.flag_draw_charges) rend.charges_draw(api.flag_draw_mouse_charge);

        if(api.flag_show_topbar) api.handle_topbar(rend, camera);

        api.process_keys(camera);

        api.end_frame();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}