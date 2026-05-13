#include "renderer/Renderer.h"
#include "renderer/Shader.h"
#include "ui/ImGuiBackend.h"
#include "ui/Sidebar.h"
#include "core/Logger.h"
#include "medical/MedicalScene.h"
#include <imgui.h>

void Render3DViewport(MedicalScene& scene, Shader& meshShader, Shader& markerShader, Camera* camera) {
    ImGui::Begin("3D 医学视图");
    
    ImVec2 viewportSize = ImGui::GetContentRegionAvail();
    
    if (viewportSize.x > 0 && viewportSize.y > 0) {
        glm::mat4 view = camera->GetViewMatrix();
        glm::mat4 projection = camera->GetProjectionMatrix();
        
        glViewport(0, 0, (int)viewportSize.x, (int)viewportSize.y);
        
        scene.Render(meshShader, markerShader, view, projection);
    }
    
    ImGui::Text("视角控制: 鼠标左键拖动旋转 | 滚轮缩放 | 右键平移");
    ImGui::Text("视口大小: %.0f x %.0f", viewportSize.x, viewportSize.y);
    
    if (ImGui::Button("重置相机")) {
        camera->SetPosition(glm::vec3(0.0f, 0.0f, 5.0f));
        LOG_INFO("相机位置已重置");
    }
    
    ImGui::SameLine();
    
    static bool showDemo = false;
    if (ImGui::Checkbox("显示ImGui Demo", &showDemo)) {
        if (showDemo) {
            ImGui::ShowDemoWindow();
        }
    }
    
    ImGui::End();
}

int main() {
    LOG_INFO("=== MedVision 3D 医疗影像三维重建系统 ===");
    LOG_INFO("系统启动中...");
    
    if (!Renderer::Instance().Initialize(1600, 900, "MedVision 3D - 医疗影像三维重建系统")) {
        LOG_ERROR("渲染器初始化失败，程序退出");
        return -1;
    }
    
    if (!ImGuiBackend::Initialize(Renderer::Instance().GetWindow())) {
        LOG_ERROR("ImGui后端初始化失败，程序退出");
        Renderer::Instance().Shutdown();
        return -1;
    }
    
    Shader meshShader;
    if (!meshShader.LoadFromSource(Shader::GetDefaultVertexShader(), Shader::GetMeshFragmentShader())) {
        LOG_ERROR("网格着色器加载失败");
        return -1;
    }
    LOG_INFO("网格着色器加载成功");
    
    Shader markerShader;
    if (!markerShader.LoadFromSource(Shader::GetDefaultVertexShader(), Shader::GetMarkerFragmentShader())) {
        LOG_ERROR("标记着色器加载失败");
        return -1;
    }
    LOG_INFO("标记着色器加载成功");
    
    MedicalScene scene;
    scene.Initialize();
    
    ToolState toolState;
    LOG_INFO("系统启动完成");
    
    float lastTime = 0.0f;
    
    while (!Renderer::Instance().ShouldClose()) {
        float currentTime = (float)glfwGetTime();
        float deltaTime = currentTime - lastTime;
        lastTime = currentTime;
        
        Renderer::Instance().BeginFrame();
        
        ImGuiBackend::NewFrame();
        
        ImGui::DockSpaceOverViewport(ImGui::GetMainViewport());
        
        Camera* camera = Renderer::Instance().GetCamera();
        Render3DViewport(scene, meshShader, markerShader, camera);
        
        Sidebar::Show(toolState, scene);
        
        ImGuiBackend::ShowLogWindow();
        ImGuiBackend::ShowDebugInfo();
        
        ImGuiBackend::Render();
        Renderer::Instance().EndFrame();
    }
    
    LOG_INFO("正在关闭系统...");
    
    ImGuiBackend::Shutdown();
    Renderer::Instance().Shutdown();
    
    LOG_INFO("程序正常退出");
    return 0;
}
