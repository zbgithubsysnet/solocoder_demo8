#pragma once

#include <imgui.h>
#include <string>
#include <functional>
#include "../medical/MedicalScene.h"

struct ToolState {
    bool markTumor = false;
    bool measureVolume = false;
    bool planSurgery = false;
    bool exportReport = false;
    
    float tumorSize = 0.0f;
    std::string organType = "肝脏";
    
    float globalOpacity = 0.8f;
    bool wireframeMode = false;
};

class Sidebar {
public:
    static void Show(ToolState& state, MedicalScene& scene);
    static void SetOrganTextureCallback(std::function<void(const std::string&)> callback);
    
private:
    static std::function<void(const std::string&)> textureCallback_;
    static void ShowOrganList(MedicalScene& scene);
    static void ShowLesionList(MedicalScene& scene);
    static void ShowToolButtons(ToolState& state, MedicalScene& scene);
};
