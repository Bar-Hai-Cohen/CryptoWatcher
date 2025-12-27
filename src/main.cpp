#include "App.h"

#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>

#include <GLFW/glfw3.h>
#include <stdexcept>

static void ApplyModernDarkTheme() {
    ImGui::StyleColorsDark();

    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding = 12.0f;
    s.ChildRounding  = 12.0f;
    s.FrameRounding  = 10.0f;
    s.PopupRounding  = 10.0f;
    s.ScrollbarRounding = 12.0f;
    s.GrabRounding   = 10.0f;

    s.WindowPadding = ImVec2(14, 14);
    s.FramePadding  = ImVec2(10, 7);
    s.ItemSpacing   = ImVec2(10, 10);
    s.ItemInnerSpacing = ImVec2(8, 6);

    ImVec4* c = s.Colors;
    c[ImGuiCol_WindowBg]        = ImVec4(0.07f, 0.08f, 0.10f, 1.00f);
    c[ImGuiCol_ChildBg]         = ImVec4(0.09f, 0.10f, 0.12f, 1.00f);
    c[ImGuiCol_PopupBg]         = ImVec4(0.09f, 0.10f, 0.12f, 1.00f);

    c[ImGuiCol_FrameBg]         = ImVec4(0.13f, 0.14f, 0.17f, 1.00f);
    c[ImGuiCol_FrameBgHovered]  = ImVec4(0.16f, 0.18f, 0.22f, 1.00f);
    c[ImGuiCol_FrameBgActive]   = ImVec4(0.18f, 0.20f, 0.25f, 1.00f);

    c[ImGuiCol_TitleBg]         = ImVec4(0.07f, 0.08f, 0.10f, 1.00f);
    c[ImGuiCol_TitleBgActive]   = ImVec4(0.07f, 0.08f, 0.10f, 1.00f);

    c[ImGuiCol_Button]          = ImVec4(0.16f, 0.35f, 0.55f, 0.85f);
    c[ImGuiCol_ButtonHovered]   = ImVec4(0.20f, 0.45f, 0.70f, 0.92f);
    c[ImGuiCol_ButtonActive]    = ImVec4(0.20f, 0.45f, 0.70f, 1.00f);

    c[ImGuiCol_Header]          = ImVec4(0.16f, 0.35f, 0.55f, 0.65f);
    c[ImGuiCol_HeaderHovered]   = ImVec4(0.20f, 0.45f, 0.70f, 0.80f);
    c[ImGuiCol_HeaderActive]    = ImVec4(0.20f, 0.45f, 0.70f, 1.00f);

    c[ImGuiCol_Tab]             = ImVec4(0.13f, 0.14f, 0.17f, 1.00f);
    c[ImGuiCol_TabHovered]      = ImVec4(0.20f, 0.45f, 0.70f, 0.80f);
    c[ImGuiCol_TabActive]       = ImVec4(0.16f, 0.35f, 0.55f, 1.00f);

    c[ImGuiCol_CheckMark]       = ImVec4(0.35f, 0.75f, 0.35f, 1.00f);
}

int main() {
    if (!glfwInit()) throw std::runtime_error("glfwInit failed");

    const char* glsl_version = "#version 150"; // friendly for macOS
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWwindow* window = glfwCreateWindow(1200, 720, "CryptoWatcher", nullptr, nullptr);
    if (!window) throw std::runtime_error("glfwCreateWindow failed");
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ApplyModernDarkTheme();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    App app;
    app.start();

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        app.uiDraw();

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    app.stop();

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
