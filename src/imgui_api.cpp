#include "imgui_api.h"
#include <string>

imgui_api::imgui_api(GLFWwindow* &window)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    m_io = &ImGui::GetIO(); (void)m_io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
}

imgui_api::~imgui_api()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void imgui_api::process_keys(camera_data &camera)
{
    if (ImGui::IsKeyDown(ImGuiKey_W))
        camera.translation[1] -= 10.0f;
    else if (ImGui::IsKeyDown(ImGuiKey_S))
        camera.translation[1] += 10.0f;
    if (ImGui::IsKeyDown(ImGuiKey_D))
        camera.translation[0] -= 10.0f;
    else if (ImGui::IsKeyDown(ImGuiKey_A))
        camera.translation[0] += 10.0f;
    
    if (m_io->MouseWheel > 0)
        camera.scale += 0.1f;
    else if (m_io->MouseWheel < 0)
        camera.scale -= 0.1f;

    if (ImGui::IsKeyReleased(ImGuiKey_H)) flag_show_topbar = !flag_show_topbar;
}

void imgui_api::handle_topbar(renderer &rend, camera_data &camera)
{
    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("Charges"))
        {
            ImGui::SeparatorText("Add charge");
            ImGui::InputFloat2("x, y", m_pos_handler, "%.1f");
            ImGui::InputFloat("q", &m_q_handler, 1e-19, 1e-18, "%.3g");

            ImGui::SameLine(); if (ImGui::Button("set e")){m_q_handler = phys::electron_value;}
            ImGui::SameLine(); if (ImGui::Button("set p")){m_q_handler = -phys::electron_value;}

            if (ImGui::Button("Add", ImVec2(ImGui::GetContentRegionAvail().x/3.0f, 0.0f)))
            {
                rend.add_charge(glm::vec2(m_pos_handler[0], m_pos_handler[1]), m_q_handler);
            }

            ImGui::SeparatorText("Active charges");
            std::vector<charge> charges = rend.get_charges();
            std::vector<unsigned int> to_delete;

            ImGui::Text("x %10.1f, y %10.1f, q %10.3g", charges.at(0).pos[0], charges.at(0).pos[1], charges.at(0).q);
            ImGui::SameLine();
            ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f),"For 1st check \"Mouse\" tab");
            for(int i=1;i<charges.size();i++)
            {
                ImGui::Text("x %10.1f, y %10.1f, q %10.3g", charges.at(i).pos[0], charges.at(i).pos[1], charges.at(i).q);
                ImGui::SameLine();
                if (ImGui::Button(("Delete##" + std::to_string(i)).c_str(), ImVec2(ImGui::GetContentRegionAvail().x, 0.0f)))
                {
                    to_delete.push_back(i);
                }
            }

            for(int i=0;i<to_delete.size();i++){rend.delete_charge(to_delete.at(i));}

            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Camera"))
        {
            ImGui::SeparatorText("Settings");
            ImGui::SliderFloat3("translation", camera.translation, -1800.0f,  1800.0f, "%.1f");
            ImGui::SliderFloat3("Rotation", camera.rotation, -360.0f, 360.0f, "%.1f");
            ImGui::SliderFloat("Scale", &camera.scale, 0.1f, 10.0f);
            if(ImGui::Button("Reset camera", ImVec2(ImGui::GetContentRegionAvail().x, 0.0f)))
            {
                camera.translation[0] = 0.0f; camera.translation[1] = 0.0f; camera.translation[2] = 0.0f;
                camera.rotation[0] = 0.0f;    camera.rotation[1] = 0.0f;    camera.rotation[2] = 0.0f;
                camera.scale = 1.0f;
            }
            if (ImGui::Button("Topdown camera", ImVec2(ImGui::GetContentRegionAvail().x, 0.0f)))
            {
                camera.translation[0] = -conf::WIN_WIDTH/2; camera.translation[1] = -conf::WIN_HEIGHT/2; camera.translation[2] = -1060.0f;
                camera.rotation[0] = 0.0f;                  camera.rotation[1] = 0.0f;                   camera.rotation[2] = 0.0f;
                camera.scale = 1.0f;
            }
            ImGui::SeparatorText("Framerate");
            ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / m_io->Framerate, m_io->Framerate);
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("View"))
        {
            ImGui::SeparatorText("General");
            ImGui::SliderFloat("Radius", rend.get_radius_mod(), 0.001, 1000, "%.3f");
            ImGui::SliderFloat("Intensity", rend.get_intensity(), 0e1, 1e35, "%.3e", ImGuiSliderFlags_Logarithmic);
            ImGui::SliderFloat("Charge smoothness", rend.get_circle_step(), 0.1, 15, "%.1f");
            if( ImGui::Checkbox("Use ortho proj", &flag_ortho) ) rend.update_proj(flag_ortho);
            ImGui::SeparatorText("Visibility");
            ImGui::Checkbox("Hide topbar", &flag_show_topbar); ImGui::SameLine(); ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "\"H\" to hide");
            ImGui::Checkbox("Draw charges", &flag_draw_charges);
            ImGui::Checkbox("Draw grid", &flag_draw_grid);
            ImGui::Checkbox("Draw electric vector field", &flag_draw_vector_field_e);
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Mouse"))
        {
            ImGui::InputFloat("Mouse charge", &mouse_charge, 10, 100, "%.3g");
            ImGui::Checkbox("Draw mouse charge", &flag_draw_mouse_charge);
            if (ImGui::Button("Set 0")){mouse_charge = 0;}
            ImGui::SameLine();
            if (ImGui::Button("Set electron value")){mouse_charge = phys::electron_value;}
            ImGui::SameLine();
            if (ImGui::Button("Set positron value")){mouse_charge = -phys::electron_value;}

            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }
}

void imgui_api::start_frame()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void imgui_api::end_frame()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
