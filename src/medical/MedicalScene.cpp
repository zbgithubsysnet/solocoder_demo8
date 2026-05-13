#include "MedicalScene.h"
#define _USE_MATH_DEFINES
#include <math.h>

MedicalScene::MedicalScene() {
}

MedicalScene::~MedicalScene() {
    Clear();
}

void MedicalScene::Initialize() {
    LOG_INFO("正在初始化医学三维场景...");
    
    sphereMesh_ = std::make_shared<Mesh>(Mesh::CreateSphere(1.0f, 32));
    sphereMesh_->Build();
    
    cubeMesh_ = std::make_shared<Mesh>(Mesh::CreateCube(1.0f));
    cubeMesh_->Build();
    
    AddOrgan("肝脏", "liver", glm::vec3(0.8f, 0.3f, 0.3f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.5f, 1.2f, 1.8f));
    AddOrgan("右肺", "lung", glm::vec3(0.3f, 0.6f, 0.8f), glm::vec3(1.2f, 0.5f, 0.0f), glm::vec3(0.8f, 1.5f, 1.0f));
    AddOrgan("左肺", "lung", glm::vec3(0.3f, 0.6f, 0.8f), glm::vec3(-1.2f, 0.5f, 0.0f), glm::vec3(0.8f, 1.5f, 1.0f));
    AddOrgan("心脏", "heart", glm::vec3(0.9f, 0.2f, 0.2f), glm::vec3(0.0f, 0.6f, 0.3f), glm::vec3(0.7f, 0.8f, 0.6f));
    AddOrgan("脊柱", "bone", glm::vec3(0.8f, 0.8f, 0.7f), glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.3f, 2.0f, 0.3f));
    
    AddLesionMarker(glm::vec3(0.3f, 0.2f, 0.5f), 0.2f, glm::vec3(1.0f, 0.0f, 0.0f), "肝部肿瘤 - 疑似恶性");
    AddLesionMarker(glm::vec3(1.0f, 0.8f, 0.2f), 0.15f, glm::vec3(1.0f, 0.5f, 0.0f), "肺部结节 - 建议随访");
    
    LOG_INFO("医学三维场景初始化完成，器官数: " + std::to_string(organs_.size()) + ", 病灶标记: " + std::to_string(lesions_.size()));
}

void MedicalScene::Render(Shader& meshShader, Shader& markerShader, const glm::mat4& view, const glm::mat4& projection) {
    meshShader.Use();
    meshShader.SetMat4("view", view);
    meshShader.SetMat4("projection", projection);
    meshShader.SetVec3("lightPos", glm::vec3(5.0f, 5.0f, 5.0f));
    meshShader.SetVec3("viewPos", glm::vec3(0.0f, 0.0f, 5.0f));
    meshShader.SetBool("useTexture", false);
    
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    for (auto& organ : organs_) {
        if (!organ.visible) continue;
        
        meshShader.SetVec3("organColor", organ.color);
        meshShader.SetFloat("opacity", organ.opacity);
        
        if (organ.mesh) {
            organ.mesh->SetPosition(organ.position);
            organ.mesh->SetScale(organ.scale);
            organ.mesh->Draw(meshShader);
        }
    }
    
    markerShader.Use();
    markerShader.SetMat4("view", view);
    markerShader.SetMat4("projection", projection);
    
    for (auto& lesion : lesions_) {
        if (!lesion.visible) continue;
        
        markerShader.SetVec3("markerColor", lesion.color);
        markerShader.SetFloat("opacity", 0.9f);
        
        if (sphereMesh_) {
            sphereMesh_->SetPosition(lesion.position);
            sphereMesh_->SetScale(glm::vec3(lesion.radius));
            sphereMesh_->Draw(markerShader);
        }
    }
    
    glDisable(GL_BLEND);
}

void MedicalScene::AddOrgan(const std::string& name, const std::string& organType, const glm::vec3& color, const glm::vec3& position, const glm::vec3& scale) {
    OrganModel organ;
    organ.name = name;
    organ.organType = organType;
    organ.color = color;
    organ.opacity = 0.8f;
    organ.position = position;
    organ.scale = scale;
    organ.visible = true;
    organ.mesh = cubeMesh_;
    organs_.push_back(organ);
    
    LOG_INFO("添加器官: " + name + " (" + organType + ")");
}

void MedicalScene::AddLesionMarker(const glm::vec3& position, float radius, const glm::vec3& color, const std::string& description) {
    LesionMarker marker;
    marker.position = position;
    marker.radius = radius;
    marker.color = color;
    marker.description = description;
    marker.visible = true;
    lesions_.push_back(marker);
    
    LOG_INFO("添加病灶标记: " + description);
}

void MedicalScene::RemoveOrgan(int index) {
    if (index >= 0 && index < organs_.size()) {
        LOG_INFO("移除器官: " + organs_[index].name);
        organs_.erase(organs_.begin() + index);
    }
}

void MedicalScene::RemoveLesionMarker(int index) {
    if (index >= 0 && index < lesions_.size()) {
        LOG_INFO("移除病灶标记: " + lesions_[index].description);
        lesions_.erase(lesions_.begin() + index);
    }
}

void MedicalScene::SetOrganVisibility(int index, bool visible) {
    if (index >= 0 && index < organs_.size()) {
        organs_[index].visible = visible;
    }
}

void MedicalScene::SetLesionVisibility(int index, bool visible) {
    if (index >= 0 && index < lesions_.size()) {
        lesions_[index].visible = visible;
    }
}

void MedicalScene::SetOrganOpacity(int index, float opacity) {
    if (index >= 0 && index < organs_.size()) {
        organs_[index].opacity = opacity;
    }
}

void MedicalScene::SetOrganColor(int index, const glm::vec3& color) {
    if (index >= 0 && index < organs_.size()) {
        organs_[index].color = color;
    }
}

OrganModel* MedicalScene::GetOrgan(int index) {
    if (index >= 0 && index < organs_.size()) {
        return &organs_[index];
    }
    return nullptr;
}

LesionMarker* MedicalScene::GetLesion(int index) {
    if (index >= 0 && index < lesions_.size()) {
        return &lesions_[index];
    }
    return nullptr;
}

float MedicalScene::CalculateTumorVolume(int lesionIndex) const {
    if (lesionIndex < 0 || lesionIndex >= lesions_.size()) {
        return 0.0f;
    }
    
    float radius = lesions_[lesionIndex].radius;
    float volume = (4.0f / 3.0f) * M_PI * radius * radius * radius;
    return volume * 1000.0f;
}

void MedicalScene::Clear() {
    organs_.clear();
    lesions_.clear();
    sphereMesh_.reset();
    cubeMesh_.reset();
}
