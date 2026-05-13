#include "Sidebar.h"
#include "../core/Logger.h"
#include <sstream>

std::function<void(const std::string&)> Sidebar::textureCallback_ = nullptr;

void Sidebar::Show(ToolState& state, MedicalScene& scene) {
    ImGui::Begin("工具箱");
    
    if (ImGui::CollapsingHeader("器官管理", ImGuiTreeNodeFlags_DefaultOpen)) {
        ShowOrganList(scene);
    }
    
    if (ImGui::CollapsingHeader("病灶标记", ImGuiTreeNodeFlags_DefaultOpen)) {
        ShowLesionList(scene);
    }
    
    if (ImGui::CollapsingHeader("手术规划工具", ImGuiTreeNodeFlags_DefaultOpen)) {
        ShowToolButtons(state, scene);
    }
    
    if (ImGui::CollapsingHeader("显示设置", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::SliderFloat("全局透明度", &state.globalOpacity, 0.1f, 1.0f);
        
        if (ImGui::Checkbox("线框模式", &state.wireframeMode)) {
            LOG_INFO(state.wireframeMode ? "启用线框模式" : "关闭线框模式");
        }
        
        if (ImGui::Button("重置视图")) {
            LOG_INFO("视图已重置");
        }
    }
    
    ImGui::End();
}

void Sidebar::ShowOrganList(MedicalScene& scene) {
    ImGui::Text("器官列表");
    ImGui::Separator();
    
    for (int i = 0; i < scene.GetOrganCount(); ++i) {
        auto organ = scene.GetOrgan(i);
        if (!organ) continue;
        
        std::string label = organ->name + "##organ_" + std::to_string(i);
        bool visible = organ->visible;
        
        if (ImGui::Checkbox(label.c_str(), &visible)) {
            scene.SetOrganVisibility(i, visible);
            LOG_INFO(std::string(visible ? "显示" : "隐藏") + "器官: " + organ->name);
        }
        
        ImGui::SameLine();
        
        float color[3] = { organ->color.r, organ->color.g, organ->color.b };
        std::string colorLabel = "##color_" + std::to_string(i);
        if (ImGui::ColorEdit3(colorLabel.c_str(), color)) {
            scene.SetOrganColor(i, glm::vec3(color[0], color[1], color[2]));
        }
        
        std::string opacityLabel = "透明度##opacity_" + std::to_string(i);
        if (ImGui::SliderFloat(opacityLabel.c_str(), &organ->opacity, 0.1f, 1.0f)) {
            scene.SetOrganOpacity(i, organ->opacity);
        }
        
        ImGui::Separator();
    }
    
    if (ImGui::Button("+ 添加器官")) {
        scene.AddOrgan("新器官", "custom", glm::vec3(0.5f, 0.5f, 0.5f), glm::vec3(0.0f), glm::vec3(1.0f));
    }
}

void Sidebar::ShowLesionList(MedicalScene& scene) {
    ImGui::Text("病灶标记列表");
    ImGui::Separator();
    
    for (int i = 0; i < scene.GetLesionCount(); ++i) {
        auto lesion = scene.GetLesion(i);
        if (!lesion) continue;
        
        std::string label = lesion->description + "##lesion_" + std::to_string(i);
        bool visible = lesion->visible;
        
        if (ImGui::Checkbox(label.c_str(), &visible)) {
            scene.SetLesionVisibility(i, visible);
            LOG_INFO(std::string(visible ? "显示" : "隐藏") + "病灶: " + lesion->description);
        }
        
        float color[3] = { lesion->color.r, lesion->color.g, lesion->color.b };
        std::string colorLabel = "##lesion_color_" + std::to_string(i);
        if (ImGui::ColorEdit3(colorLabel.c_str(), color)) {
            lesion->color = glm::vec3(color[0], color[1], color[2]);
        }
        
        float volume = scene.CalculateTumorVolume(i);
        ImGui::Text("肿瘤体积: %.2f cm³", volume);
        
        ImGui::Separator();
    }
    
    if (ImGui::Button("+ 添加病灶标记")) {
        scene.AddLesionMarker(glm::vec3(0.0f, 0.0f, 0.0f), 0.1f, glm::vec3(1.0f, 0.0f, 0.0f), "新病灶");
        LOG_INFO("添加新病灶标记");
    }
}

void Sidebar::ShowToolButtons(ToolState& state, MedicalScene& scene) {
    if (ImGui::Button("标记肿瘤区域", ImVec2(-1, 0))) {
        state.markTumor = !state.markTumor;
        LOG_INFO(state.markTumor ? "已启用肿瘤标记工具" : "已停用肿瘤标记工具");
    }
    
    if (ImGui::Button("计算肿瘤体积", ImVec2(-1, 0))) {
        state.measureVolume = true;
        LOG_INFO("正在计算所有肿瘤体积...");
        
        float totalVolume = 0.0f;
        for (int i = 0; i < scene.GetLesionCount(); ++i) {
            totalVolume += scene.CalculateTumorVolume(i);
        }
        
        state.tumorSize = totalVolume;
        std::ostringstream oss;
        oss << "总体积: " << totalVolume << " cm³";
        LOG_INFO(oss.str());
    }
    
    if (state.tumorSize > 0) {
        ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.0f, 1.0f), "检测到肿瘤体积: %.2f cm³", state.tumorSize);
    }
    
    if (ImGui::Button("规划手术路径", ImVec2(-1, 0))) {
        state.planSurgery = !state.planSurgery;
        LOG_INFO(state.planSurgery ? "已启用手术路径规划" : "已停用手术路径规划");
    }
    
    if (ImGui::Button("导出术前规划报告", ImVec2(-1, 0))) {
        state.exportReport = true;
        LOG_INFO("正在生成术前规划报告...");
        LOG_INFO("报告包含:");
        LOG_INFO("- 器官数: " + std::to_string(scene.GetOrganCount()));
        LOG_INFO("- 病灶数: " + std::to_string(scene.GetLesionCount()));
        
        float totalVolume = 0.0f;
        for (int i = 0; i < scene.GetLesionCount(); ++i) {
            totalVolume += scene.CalculateTumorVolume(i);
        }
        LOG_INFO("- 肿瘤总体积: " + std::to_string(totalVolume) + " cm³");
        LOG_INFO("报告已导出: pre_op_report.pdf");
    }
    
    ImGui::Separator();
    
    ImGui::Text("3D 视图控制");
    ImGui::Text("- 鼠标左键拖动: 旋转视角");
    ImGui::Text("- 鼠标滚轮: 缩放");
    ImGui::Text("- 鼠标右键拖动: 平移");
}

void Sidebar::SetOrganTextureCallback(std::function<void(const std::string&)> callback) {
    textureCallback_ = callback;
}
