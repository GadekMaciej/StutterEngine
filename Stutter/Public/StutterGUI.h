#pragma once
// Dear imgui includes
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
struct GLFWwindow;
namespace StutterGUI
{
    inline auto DearIMGUIInitFunc = [](GLFWwindow* InWindow)
        {
            // init imgui.
            IMGUI_CHECKVERSION();
            ImGui::CreateContext();
            ImGuiIO& IO = ImGui::GetIO();
            ImGui::StyleColorsDark();
            ImGui_ImplGlfw_InitForOpenGL(InWindow, true);
            ImGui_ImplOpenGL3_Init("#version 330");
            return;
        };

    inline auto DearIMGUINewFrameFunc = []()
        {
            // let Dear imgui know that we are about to render a new frame.
            ImGui_ImplOpenGL3_NewFrame();
            ImGui_ImplGlfw_NewFrame();
            ImGui::NewFrame();
        };

    inline auto DearIMGUIRenderUIFunc = []()
        {
            //ImGui::Begin("New IMGUI window");
            //ImGui::Text("Some Text field");
            //ImGui::End();
            ImGui::Render();
            ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        };
    inline auto DearIMGUIShutdown = []()
        {
            ImGui_ImplOpenGL3_Shutdown();
            ImGui_ImplGlfw_Shutdown();
            ImGui::DestroyContext();
        };
}

