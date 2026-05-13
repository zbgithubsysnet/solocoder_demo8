#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>
#include "../core/Logger.h"

class Shader {
public:
    Shader();
    ~Shader();
    
    bool LoadFromFile(const std::string& vertexPath, const std::string& fragmentPath);
    bool LoadFromSource(const std::string& vertexSource, const std::string& fragmentSource);
    
    void Use() const;
    void Unuse() const;
    
    GLuint GetID() const { return programID_; }
    
    void SetBool(const std::string& name, bool value) const;
    void SetInt(const std::string& name, int value) const;
    void SetFloat(const std::string& name, float value) const;
    void SetVec2(const std::string& name, const glm::vec2& value) const;
    void SetVec3(const std::string& name, const glm::vec3& value) const;
    void SetVec4(const std::string& name, const glm::vec4& value) const;
    void SetMat4(const std::string& name, const glm::mat4& value) const;
    
    static std::string GetDefaultVertexShader();
    static std::string GetVolumeFragmentShader();
    static std::string GetMeshFragmentShader();
    static std::string GetMarkerFragmentShader();

private:
    GLuint programID_ = 0;
    
    GLuint CompileShader(GLenum type, const std::string& source);
    bool LinkProgram(GLuint vertexID, GLuint fragmentID);
    void CheckCompileErrors(GLuint shader, const std::string& type);
};
