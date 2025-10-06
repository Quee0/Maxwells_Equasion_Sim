#pragma once

#include "renderer.h"
#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"
#include "glm/glm.hpp"

class imgui_api{
    private:
        ImGuiIO *m_io;

        float m_pos_handler[2];
        float m_q_handler = 0;
    public:
        float mouse_charge = 0;
        bool flag_draw_charges = true;
        bool flag_draw_mouse_charge = false;
        bool flag_draw_grid = true; 
        bool flag_draw_vector_field_e = true;
        bool flag_show_topbar = true;

        bool flag_ortho = false;
        
    public: 
        imgui_api(GLFWwindow* &window);
        ~imgui_api();

        void process_keys(camera_data &camera);
        void handle_topbar(renderer &rend, camera_data &camera);

        void start_frame();
        void end_frame();

};