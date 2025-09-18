#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <fstream>

#include "config.h"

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

    //IMGUI SETUP
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    
    float translation[2] = {0.0f, 0.0f};
    float rotation = 0.0f;
    float scale = 1.0f;

    while(!glfwWindowShouldClose(window)){
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        rend.update_view(translation, rotation, scale);
        rend.grid_draw();

        ImGui::Begin("Camera settings");
        ImGui::SliderFloat2("X, Y", translation, -800.0f, 800.0f);
        ImGui::SliderFloat("Rotation", &rotation, 0.0f, 360.0f);
        ImGui::SliderFloat("Scale", &scale, 0.1f, 10.0f);
        ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);
        ImGui::End();

        //KEYS
        if (ImGui::IsKeyDown(ImGuiKey_UpArrow))         translation[1] -= 10.0f;
        else if (ImGui::IsKeyDown(ImGuiKey_DownArrow))  translation[1] += 10.0f;
        if (ImGui::IsKeyDown(ImGuiKey_RightArrow))      translation[0] -= 10.0f;
        else if (ImGui::IsKeyDown(ImGuiKey_LeftArrow))  translation[0] += 10.0f;
        if (io.MouseWheel > 0)                          scale += 0.1f;
        if (io.MouseWheel < 0)                          scale -= 0.1f;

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