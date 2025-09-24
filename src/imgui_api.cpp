#include "imgui_api.h"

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
    if (ImGui::IsKeyDown(ImGuiKey_UpArrow))
        camera.translation[1] -= 10.0f;
    else if (ImGui::IsKeyDown(ImGuiKey_DownArrow))
        camera.translation[1] += 10.0f;
    if (ImGui::IsKeyDown(ImGuiKey_RightArrow))
        camera.translation[0] -= 10.0f;
    else if (ImGui::IsKeyDown(ImGuiKey_LeftArrow))
        camera.translation[0] += 10.0f;
    if (m_io->MouseWheel > 0)
        camera.scale += 0.1f;
    if (m_io->MouseWheel < 0)
        camera.scale -= 0.1f;
}

void imgui_api::handle_topbar(renderer &rend, camera_data &camera)
{
    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("Camera"))
        {
            ImGui::SliderFloat2("X, Y", camera.translation, -800.0f, 800.0f);
            ImGui::SliderFloat("Rotation", &camera.rotation, 0.0f, 360.0f);
            ImGui::SliderFloat("Scale", &camera.scale, 0.1f, 10.0f);
            ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / m_io->Framerate, m_io->Framerate);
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
