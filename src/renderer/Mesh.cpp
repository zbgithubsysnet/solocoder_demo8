#include "Mesh.h"
#include <cmath>
#define _USE_MATH_DEFINES
#include <math.h>

Mesh::Mesh() {
}

Mesh::~Mesh() {
    if (VAO_ != 0) {
        glDeleteVertexArrays(1, &VAO_);
        glDeleteBuffers(1, &VBO_);
        if (EBO_ != 0) {
            glDeleteBuffers(1, &EBO_);
        }
    }
}

void Mesh::SetVertices(const std::vector<Vertex>& vertices) {
    vertices_ = vertices;
}

void Mesh::SetIndices(const std::vector<unsigned int>& indices) {
    indices_ = indices;
}

void Mesh::Build() {
    glGenVertexArrays(1, &VAO_);
    glGenBuffers(1, &VBO_);
    if (!indices_.empty()) {
        glGenBuffers(1, &EBO_);
    }
    
    glBindVertexArray(VAO_);
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO_);
    glBufferData(GL_ARRAY_BUFFER, vertices_.size() * sizeof(Vertex), &vertices_[0], GL_STATIC_DRAW);
    
    if (!indices_.empty()) {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO_);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices_.size() * sizeof(unsigned int), &indices_[0], GL_STATIC_DRAW);
    }
    
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Normal));
    
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, TexCoords));
    
    glBindVertexArray(0);
    
    built_ = true;
    LOG_INFO("网格构建完成，顶点数: " + std::to_string(vertices_.size()) + ", 索引数: " + std::to_string(indices_.size()));
}

void Mesh::Draw(Shader& shader) const {
    if (!built_) return;
    
    shader.SetMat4("model", GetModelMatrix());
    
    glBindVertexArray(VAO_);
    if (!indices_.empty()) {
        glDrawElements(GL_TRIANGLES, indices_.size(), GL_UNSIGNED_INT, 0);
    } else {
        glDrawArrays(GL_TRIANGLES, 0, vertices_.size());
    }
    glBindVertexArray(0);
}

glm::mat4 Mesh::GetModelMatrix() const {
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position_);
    model = glm::rotate(model, glm::radians(rotation_.x), glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, glm::radians(rotation_.y), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(rotation_.z), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::scale(model, scale_);
    return model;
}

Mesh Mesh::CreateSphere(float radius, int segments) {
    Mesh mesh;
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    
    for (int lat = 0; lat <= segments; ++lat) {
        float theta = lat * M_PI / segments;
        float sinTheta = sin(theta);
        float cosTheta = cos(theta);
        
        for (int lon = 0; lon <= segments; ++lon) {
            float phi = lon * 2 * M_PI / segments;
            float sinPhi = sin(phi);
            float cosPhi = cos(phi);
            
            float x = cosPhi * sinTheta;
            float y = cosTheta;
            float z = sinPhi * sinTheta;
            
            Vertex v;
            v.Position = glm::vec3(x, y, z) * radius;
            v.Normal = glm::vec3(x, y, z);
            v.TexCoords = glm::vec2((float)lon / segments, (float)lat / segments);
            vertices.push_back(v);
        }
    }
    
    for (int lat = 0; lat < segments; ++lat) {
        for (int lon = 0; lon < segments; ++lon) {
            int first = lat * (segments + 1) + lon;
            int second = first + segments + 1;
            
            indices.push_back(first);
            indices.push_back(second);
            indices.push_back(first + 1);
            
            indices.push_back(second);
            indices.push_back(second + 1);
            indices.push_back(first + 1);
        }
    }
    
    mesh.SetVertices(vertices);
    mesh.SetIndices(indices);
    return mesh;
}

Mesh Mesh::CreateCube(float size) {
    Mesh mesh;
    std::vector<Vertex> vertices;
    
    float s = size * 0.5f;
    
    std::vector<glm::vec3> positions = {
        glm::vec3(-s, -s,  s), glm::vec3( s, -s,  s), glm::vec3( s,  s,  s), glm::vec3(-s,  s,  s),
        glm::vec3(-s, -s, -s), glm::vec3( s, -s, -s), glm::vec3( s,  s, -s), glm::vec3(-s,  s, -s)
    };
    
    std::vector<glm::vec3> normals = {
        glm::vec3(0, 0, 1), glm::vec3(0, 0, -1),
        glm::vec3(1, 0, 0), glm::vec3(-1, 0, 0),
        glm::vec3(0, 1, 0), glm::vec3(0, -1, 0)
    };
    
    std::vector<glm::vec2> texCoords = {
        glm::vec2(0, 0), glm::vec2(1, 0), glm::vec2(1, 1), glm::vec2(0, 1)
    };
    
    std::vector<std::vector<int>> faces = {
        {0, 1, 2, 3}, {5, 4, 7, 6}, {1, 5, 6, 2},
        {4, 0, 3, 7}, {3, 2, 6, 7}, {4, 5, 1, 0}
    };
    
    for (int i = 0; i < 6; ++i) {
        for (int j = 0; j < 4; ++j) {
            Vertex v;
            v.Position = positions[faces[i][j]];
            v.Normal = normals[i];
            v.TexCoords = texCoords[j];
            vertices.push_back(v);
        }
    }
    
    std::vector<unsigned int> indices;
    for (unsigned int i = 0; i < vertices.size(); i += 4) {
        indices.push_back(i);
        indices.push_back(i + 1);
        indices.push_back(i + 2);
        indices.push_back(i);
        indices.push_back(i + 2);
        indices.push_back(i + 3);
    }
    
    mesh.SetVertices(vertices);
    mesh.SetIndices(indices);
    return mesh;
}

Mesh Mesh::CreateOrganBox(const glm::vec3& size) {
    Mesh mesh = CreateCube(1.0f);
    mesh.SetScale(size);
    return mesh;
}
