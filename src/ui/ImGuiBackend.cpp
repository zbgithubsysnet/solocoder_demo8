#include "ImGuiBackend.h"
#include <vector>

bool ImGuiBackend::initialized_ = false;

bool ImGuiBackend::Initialize(GLFWwindow* window) {
    LOG_INFO("正在初始化ImGui后端...");
    
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
    
    ImGui::StyleColorsDark();
    
    ImGuiStyle& style = ImGui::GetStyle();
    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
        style.WindowRounding = 0.0f;
        style.Colors[ImGuiCol_WindowBg].w = 1.0f;
    }
    
    if (!ImGui_ImplGlfw_InitForOpenGL(window, true)) {
        LOG_ERROR("ImGui GLFW后端初始化失败");
        return false;
    }
    
    const char* glsl_version = "#version 330 core";
    if (!ImGui_ImplOpenGL3_Init(glsl_version)) {
        LOG_ERROR("ImGui OpenGL3后端初始化失败");
        return false;
    }
    
    initialized_ = true;
    LOG_INFO("ImGui后端初始化成功");
    return true;
}

void ImGuiBackend::Shutdown() {
    if (initialized_) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        initialized_ = false;
        LOG_INFO("ImGui后端已关闭");
    }
}

void ImGuiBackend::NewFrame() {
    if (!initialized_) return;
    
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void ImGuiBackend::Render() {
    if (!initialized_) return;
    
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    
    ImGuiIO& io = ImGui::GetIO();
    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
        GLFWwindow* backup_current_context = glfwGetCurrentContext();
        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
        glfwMakeContextCurrent(backup_current_context);
    }
}

void ImGuiBackend::ShowLogWindow() {
    ImGui::Begin("系统日志");
    
    if (ImGui::Button("清空日志")) {
        Logger::Instance().Clear();
    }
    
    ImGui::Separator();
    
    ImGui::BeginChild("LogScroll", ImVec2(0, 0), false, ImGuiWindowFlags_HorizontalScrollbar);
    
    const auto& entries = Logger::Instance().GetEntries();
    for (const auto& entry : entries) {
        ImVec4 color;
        switch (entry.level) {
            case LogLevel::Debug:   color = ImVec4(0.5f, 0.5f, 0.5f, 1.0f); break;
            case LogLevel::Info:    color = ImVec4(0.0f, 1.0f, 0.0f, 1.0f); break;
            case LogLevel::Warning: color = ImVec4(1.0f, 1.0f, 0.0f, 1.0f); break;
            case LogLevel::Error:   color = ImVec4(1.0f, 0.0f, 0.0f, 1.0f); break;
            default:                color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f); break;
        }
        
        ImGui::TextColored(color, "[%s] [%s] %s", 
            entry.timestamp.c_str(),
            Logger::Instance().GetLevelString(entry.level).c_str(),
            entry.message.c_str());
    }
    
    ImGui::EndChild();
    ImGui::End();
}

void ImGuiBackend::ShowDebugInfo() {
    ImGui::Begin("调试信息");
    
    ImGuiIO& io = ImGui::GetIO();
    ImGui::Text("帧率: %.1f FPS", io.Framerate);
    ImGui::Text("窗口尺寸: %.0f x %.0f", io.DisplaySize.x, io.DisplaySize.y);
    
    ImGui::Separator();
    
    ImGui::Text("OpenGL 调试输出已启用");
    ImGui::Text("请查看'系统日志'窗口获取详细错误信息");
    
    ImGui::End();
}
