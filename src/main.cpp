#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include <cstdio>

#include "input_sender.hpp"

// Key state — updated every frame from ImGui's input queue
static bool keyW = false, keyA = false, keyS = false, keyD = false;
static bool keyDot = false, keyDash = false;

static void DrawKeyButton(const char* label, bool& state, ImVec2 size)
{
    // Orange when pressed, dark grey otherwise
    ImVec4 col = state ? ImVec4(1.0f, 0.55f, 0.0f, 1.0f)   // orange
                       : ImVec4(0.25f, 0.25f, 0.25f, 1.0f); // dark grey
    ImVec4 colHovered = state ? ImVec4(1.0f, 0.60f, 0.1f, 1.0f)
                              : ImVec4(0.30f, 0.30f, 0.30f, 1.0f);
    ImVec4 colActive = ImVec4(1.0f, 0.50f, 0.0f, 1.0f);

    ImGui::PushStyleColor(ImGuiCol_Button, col);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, colHovered);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, colActive);
    ImGui::Button(label, size);
    ImGui::PopStyleColor(3);
}

int main()
{
    if (!glfwInit()) { std::fprintf(stderr, "glfwInit failed\n"); return 1; }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWwindow* window = glfwCreateWindow(420, 260, "Controller Input", nullptr, nullptr);
    if (!window) { glfwTerminate(); return 1; }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;          // don't write imgui.ini
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 150");

    InputSender sender("127.0.0.1", 9999);   // destination configurable later

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        // ESC closes the window
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, GLFW_TRUE);

        // Poll key state — ImGui updates io.KeysDown internally each frame
        keyW    = ImGui::IsKeyDown(ImGuiKey_W);
        keyA    = ImGui::IsKeyDown(ImGuiKey_A);
        keyS    = ImGui::IsKeyDown(ImGuiKey_S);
        keyD    = ImGui::IsKeyDown(ImGuiKey_D);
        keyDot  = ImGui::IsKeyDown(ImGuiKey_Period);   // '.' key
        keyDash = ImGui::IsKeyDown(ImGuiKey_Minus);    // '-' key

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Sends input
        uint32_t buttons = 0;
        if (keyW)    buttons |= 1u << 0;
        if (keyA)    buttons |= 1u << 1;
        if (keyS)    buttons |= 1u << 2;
        if (keyD)    buttons |= 1u << 3;
        if (keyDot)  buttons |= 1u << 4;
        if (keyDash) buttons |= 1u << 5;
        sender.send(buttons);

        // Full-window dark grey background
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(io.DisplaySize);
        ImGui::Begin("##root", nullptr,
            ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
            ImGuiWindowFlags_NoSavedSettings);
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.18f, 0.18f, 0.18f, 1.0f));

        // Left: W centered above S, A-S-D in a row
        ImVec2 keySize(64, 64);
        ImVec2 spacing = ImGui::GetStyle().ItemSpacing;

        // S column x = 24 + (keySize.x + spacing.x)  → center it for W
        float wX = 24 + (keySize.x + spacing.x);          // left edge of S
        // W is same width as S, so left edge aligns with S's left edge

        ImGui::SetCursorPos(ImVec2(wX, 24));
        DrawKeyButton("W", keyW, keySize);

        ImGui::SetCursorPos(ImVec2(24, 24 + keySize.y + spacing.y));
        ImGui::BeginGroup();
        DrawKeyButton("A", keyA, keySize); ImGui::SameLine();
        DrawKeyButton("S", keyS, keySize); ImGui::SameLine();
        DrawKeyButton("D", keyD, keySize);
        ImGui::EndGroup();

        // Right: . and - side by side
        ImGui::SetCursorPos(ImVec2(280, 24 + keySize.y + spacing.y));
        DrawKeyButton(".", keyDot, keySize); ImGui::SameLine();
        DrawKeyButton("-", keyDash, keySize);

        // Footer text
        ImGui::SetCursorPos(ImVec2(24, 220));
        ImGui::TextUnformatted("Press ESC to quit");

        ImGui::PopStyleColor();
        ImGui::End();

        ImGui::Render();
        int w, h;
        glfwGetFramebufferSize(window, &w, &h);
        glViewport(0, 0, w, h);
        glClearColor(0.18f, 0.18f, 0.18f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
