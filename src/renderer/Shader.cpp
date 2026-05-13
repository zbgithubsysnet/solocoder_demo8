#include "Shader.h"
#include <fstream>
#include <sstream>
#include <iostream>

Shader::Shader() {
}

Shader::~Shader() {
    if (programID_ != 0) {
        glDeleteProgram(programID_);
    }
}

bool Shader::LoadFromFile(const std::string& vertexPath, const std::string& fragmentPath) {
    std::string vertexCode;
    std::string fragmentCode;
    std::ifstream vShaderFile;
    std::ifstream fShaderFile;
    
    vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    
    try {
        vShaderFile.open(vertexPath);
        fShaderFile.open(fragmentPath);
        std::stringstream vShaderStream, fShaderStream;
        vShaderStream << vShaderFile.rdbuf();
        fShaderStream << fShaderFile.rdbuf();
        vShaderFile.close();
        fShaderFile.close();
        vertexCode = vShaderStream.str();
        fragmentCode = fShaderStream.str();
    } catch (std::ifstream::failure& e) {
        LOG_ERROR("着色器文件读取失败: " + std::string(e.what()));
        return false;
    }
    
    return LoadFromSource(vertexCode, fragmentCode);
}

bool Shader::LoadFromSource(const std::string& vertexSource, const std::string& fragmentSource) {
    GLuint vertexID = CompileShader(GL_VERTEX_SHADER, vertexSource);
    if (vertexID == 0) return false;
    
    GLuint fragmentID = CompileShader(GL_FRAGMENT_SHADER, fragmentSource);
    if (fragmentID == 0) {
        glDeleteShader(vertexID);
        return false;
    }
    
    bool success = LinkProgram(vertexID, fragmentID);
    
    glDeleteShader(vertexID);
    glDeleteShader(fragmentID);
    
    return success;
}

GLuint Shader::CompileShader(GLenum type, const std::string& source) {
    GLuint shader = glCreateShader(type);
    const char* sourceCStr = source.c_str();
    glShaderSource(shader, 1, &sourceCStr, NULL);
    glCompileShader(shader);
    
    CheckCompileErrors(shader, (type == GL_VERTEX_SHADER) ? "VERTEX" : "FRAGMENT");
    
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        return 0;
    }
    
    return shader;
}

bool Shader::LinkProgram(GLuint vertexID, GLuint fragmentID) {
    programID_ = glCreateProgram();
    glAttachShader(programID_, vertexID);
    glAttachShader(programID_, fragmentID);
    glLinkProgram(programID_);
    
    CheckCompileErrors(programID_, "PROGRAM");
    
    GLint success;
    glGetProgramiv(programID_, GL_LINK_STATUS, &success);
    if (!success) {
        programID_ = 0;
        return false;
    }
    
    return true;
}

void Shader::Use() const {
    glUseProgram(programID_);
}

void Shader::Unuse() const {
    glUseProgram(0);
}

void Shader::SetBool(const std::string& name, bool value) const {
    glUniform1i(glGetUniformLocation(programID_, name.c_str()), (int)value);
}

void Shader::SetInt(const std::string& name, int value) const {
    glUniform1i(glGetUniformLocation(programID_, name.c_str()), value);
}

void Shader::SetFloat(const std::string& name, float value) const {
    glUniform1f(glGetUniformLocation(programID_, name.c_str()), value);
}

void Shader::SetVec2(const std::string& name, const glm::vec2& value) const {
    glUniform2fv(glGetUniformLocation(programID_, name.c_str()), 1, &value[0]);
}

void Shader::SetVec3(const std::string& name, const glm::vec3& value) const {
    glUniform3fv(glGetUniformLocation(programID_, name.c_str()), 1, &value[0]);
}

void Shader::SetVec4(const std::string& name, const glm::vec4& value) const {
    glUniform4fv(glGetUniformLocation(programID_, name.c_str()), 1, &value[0]);
}

void Shader::SetMat4(const std::string& name, const glm::mat4& value) const {
    glUniformMatrix4fv(glGetUniformLocation(programID_, name.c_str()), 1, GL_FALSE, &value[0][0]);
}

void Shader::CheckCompileErrors(GLuint shader, const std::string& type) {
    GLint success;
    GLchar infoLog[1024];
    
    if (type != "PROGRAM") {
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(shader, 1024, NULL, infoLog);
            LOG_ERROR("着色器编译错误 (" + type + "): " + infoLog);
        }
    } else {
        glGetProgramiv(shader, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(shader, 1024, NULL, infoLog);
            LOG_ERROR("着色器链接错误: " + std::string(infoLog));
        }
    }
}

std::string Shader::GetDefaultVertexShader() {
    return R"(
        #version 330 core
        layout (location = 0) in vec3 aPos;
        layout (location = 1) in vec3 aNormal;
        layout (location = 2) in vec2 aTexCoords;
        
        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;
        
        out vec3 FragPos;
        out vec3 Normal;
        out vec2 TexCoords;
        
        void main() {
            FragPos = vec3(model * vec4(aPos, 1.0));
            Normal = mat3(transpose(inverse(model))) * aNormal;
            TexCoords = aTexCoords;
            gl_Position = projection * view * model * vec4(aPos, 1.0);
        }
    )";
}

std::string Shader::GetVolumeFragmentShader() {
    return R"(
        #version 330 core
        in vec3 TexCoords;
        out vec4 FragColor;
        
        uniform sampler3D volumeTexture;
        uniform sampler1D transferFunction;
        uniform float threshold;
        uniform float opacity;
        uniform vec3 lightDir;
        
        void main() {
            float intensity = texture(volumeTexture, TexCoords).r;
            
            if (intensity < threshold) {
                discard;
            }
            
            vec4 color = texture(transferFunction, intensity);
            color.a *= opacity;
            
            vec3 normal = normalize(TexCoords - 0.5);
            float diff = max(dot(normal, lightDir), 0.0);
            vec3 diffuse = diff * color.rgb;
            vec3 ambient = 0.3 * color.rgb;
            
            FragColor = vec4(ambient + diffuse, color.a);
        }
    )";
}

std::string Shader::GetMeshFragmentShader() {
    return R"(
        #version 330 core
        in vec3 FragPos;
        in vec3 Normal;
        in vec2 TexCoords;
        
        out vec4 FragColor;
        
        uniform vec3 organColor;
        uniform float opacity;
        uniform vec3 lightPos;
        uniform vec3 viewPos;
        uniform bool useTexture;
        uniform sampler2D diffuseTexture;
        
        void main() {
            vec3 color = organColor;
            if (useTexture) {
                color = texture(diffuseTexture, TexCoords).rgb;
            }
            
            vec3 norm = normalize(Normal);
            vec3 lightDir = normalize(lightPos - FragPos);
            
            float diff = max(dot(norm, lightDir), 0.0);
            vec3 diffuse = diff * color;
            
            vec3 viewDir = normalize(viewPos - FragPos);
            vec3 reflectDir = reflect(-lightDir, norm);
            float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
            vec3 specular = spec * vec3(0.5);
            
            vec3 ambient = 0.3 * color;
            vec3 result = ambient + diffuse + specular;
            
            FragColor = vec4(result, opacity);
        }
    )";
}

std::string Shader::GetMarkerFragmentShader() {
    return R"(
        #version 330 core
        in vec3 FragPos;
        in vec3 Normal;
        
        out vec4 FragColor;
        
        uniform vec3 markerColor;
        uniform float opacity;
        
        void main() {
            vec3 lightDir = normalize(vec3(1.0, 1.0, 1.0));
            vec3 norm = normalize(Normal);
            float diff = max(dot(norm, lightDir), 0.0);
            vec3 diffuse = diff * markerColor;
            vec3 ambient = 0.4 * markerColor;
            
            vec3 result = ambient + diffuse;
            FragColor = vec4(result, opacity);
        }
    )";
}
