#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <fstream>

#include "config.h"
#include "utils.h"

#include "renderer.h"

//IM GUI
#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"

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
    
    //IMGUI SETUP
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    
    while(!glfwWindowShouldClose(window)){
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        
        mouse_pos = utils::get_cursor_pos(window);
        rend.update_mouse_pos_camera(mouse_pos);
        
        rend.update_view(camera);
        rend.grid_draw();
        rend.update_mouse_charge(mouse_pos, -1e-28);
        rend.recalculate_vector_field();
        rend.vector_field_draw();

        // ImGui::SetNextWindowPos(ImVec2(0, 0));
        // ImGui::SetNextWindowSize(ImVec2(ImGui::GetIO().DisplaySize.x, 30));
        // ImGui::Begin("Camera settings", nullptr, ImGuiWindowFlags_NoTitleBar |
        //                                     ImGuiWindowFlags_NoResize |
        //                                     ImGuiWindowFlags_NoMove |
        //                                     ImGuiWindowFlags_NoScrollbar |
        //                                     ImGuiWindowFlags_NoCollapse);
        // ImGui::SliderFloat2("X, Y", camera.translation, -800.0f, 800.0f);
        // ImGui::SliderFloat("Rotation", &camera.rotation, 0.0f, 360.0f);
        // ImGui::SliderFloat("Scale", &camera.scale, 0.1f, 10.0f);
        // ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);
        // ImGui::End();
        if (ImGui::BeginMainMenuBar())
        {
            if (ImGui::BeginMenu("Camera"))
            {
                ImGui::SliderFloat2("X, Y", camera.translation, -800.0f, 800.0f);
                ImGui::SliderFloat("Rotation", &camera.rotation, 0.0f, 360.0f);
                ImGui::SliderFloat("Scale", &camera.scale, 0.1f, 10.0f);
                ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }

            // KEYS
            if (ImGui::IsKeyDown(ImGuiKey_UpArrow))
                camera.translation[1] -= 10.0f;
            else if (ImGui::IsKeyDown(ImGuiKey_DownArrow))
                camera.translation[1] += 10.0f;
            if (ImGui::IsKeyDown(ImGuiKey_RightArrow))
                camera.translation[0] -= 10.0f;
            else if (ImGui::IsKeyDown(ImGuiKey_LeftArrow))
                camera.translation[0] += 10.0f;
            if (io.MouseWheel > 0)
                camera.scale += 0.1f;
            if (io.MouseWheel < 0)
                camera.scale -= 0.1f;

            ImGui::Render();
            ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

            glfwSwapBuffers(window);
            glfwPollEvents();
        }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}