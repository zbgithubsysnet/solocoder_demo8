#pragma once

#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include "../core/Logger.h"

class ImGuiBackend {
public:
    static bool Initialize(GLFWwindow* window);
    static void Shutdown();
    static void NewFrame();
    static void Render();
    
    static void ShowLogWindow();
    static void ShowDebugInfo();

private:
    static bool initialized_;
};
