#pragma once

#include <memory>
#include <vector>
#include <glm/glm.hpp>
#include "../renderer/Mesh.h"
#include "../renderer/Shader.h"
#include "../core/Logger.h"

struct LesionMarker {
    glm::vec3 position;
    float radius;
    glm::vec3 color;
    std::string description;
    bool visible;
};

struct OrganModel {
    std::string name;
    std::string organType;
    glm::vec3 color;
    float opacity;
    glm::vec3 position;
    glm::vec3 scale;
    bool visible;
    std::shared_ptr<Mesh> mesh;
};

class MedicalScene {
public:
    MedicalScene();
    ~MedicalScene();
    
    void Initialize();
    void Render(Shader& meshShader, Shader& markerShader, const glm::mat4& view, const glm::mat4& projection);
    
    void AddOrgan(const std::string& name, const std::string& organType, const glm::vec3& color, const glm::vec3& position, const glm::vec3& scale);
    void AddLesionMarker(const glm::vec3& position, float radius, const glm::vec3& color, const std::string& description);
    
    void RemoveOrgan(int index);
    void RemoveLesionMarker(int index);
    
    void SetOrganVisibility(int index, bool visible);
    void SetLesionVisibility(int index, bool visible);
    
    void SetOrganOpacity(int index, float opacity);
    void SetOrganColor(int index, const glm::vec3& color);
    
    int GetOrganCount() const { return organs_.size(); }
    int GetLesionCount() const { return lesions_.size(); }
    
    OrganModel* GetOrgan(int index);
    LesionMarker* GetLesion(int index);
    
    float CalculateTumorVolume(int lesionIndex) const;
    
    void Clear();
    
private:
    std::vector<OrganModel> organs_;
    std::vector<LesionMarker> lesions_;
    std::shared_ptr<Mesh> sphereMesh_;
    std::shared_ptr<Mesh> cubeMesh_;
};
