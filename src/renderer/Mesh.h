#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>
#include <string>
#include "Shader.h"
#include "../core/Logger.h"

struct Vertex {
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
};

class Mesh {
public:
    Mesh();
    ~Mesh();
    
    void SetVertices(const std::vector<Vertex>& vertices);
    void SetIndices(const std::vector<unsigned int>& indices);
    void Build();
    
    void Draw(Shader& shader) const;
    
    void SetPosition(const glm::vec3& pos) { position_ = pos; }
    void SetRotation(const glm::vec3& rot) { rotation_ = rot; }
    void SetScale(const glm::vec3& scale) { scale_ = scale; }
    
    glm::vec3 GetPosition() const { return position_; }
    glm::vec3 GetRotation() const { return rotation_; }
    glm::vec3 GetScale() const { return scale_; }
    
    glm::mat4 GetModelMatrix() const;
    
    static Mesh CreateSphere(float radius, int segments);
    static Mesh CreateCube(float size);
    static Mesh CreateOrganBox(const glm::vec3& size);

private:
    std::vector<Vertex> vertices_;
    std::vector<unsigned int> indices_;
    
    GLuint VAO_ = 0;
    GLuint VBO_ = 0;
    GLuint EBO_ = 0;
    
    glm::vec3 position_ = glm::vec3(0.0f);
    glm::vec3 rotation_ = glm::vec3(0.0f);
    glm::vec3 scale_ = glm::vec3(1.0f);
    
    bool built_ = false;
};
