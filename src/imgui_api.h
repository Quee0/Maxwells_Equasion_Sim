#pragma once
#include "imgui/imgui.h"
#include "renderer.h"
#include <GLFW/glfw3.h>
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"

class imgui_api{
    private:
        ImGuiIO *m_io;
    public: 
        imgui_api(GLFWwindow* &window);
        ~imgui_api();

        void process_keys(camera_data &camera);
        void handle_topbar(renderer &rend, camera_data &camera);

        void start_frame();
        void end_frame();

};