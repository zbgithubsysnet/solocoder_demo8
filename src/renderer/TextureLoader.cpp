#include "TextureLoader.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

GLuint TextureLoader::LoadTexture(const std::string& filepath, bool flipVertically) {
    LOG_INFO("正在加载纹理: " + filepath);
    
    stbi_set_flip_vertically_on_load(flipVertically);
    
    int width, height, channels;
    unsigned char* data = stbi_load(filepath.c_str(), &width, &height, &channels, 0);
    
    if (!data) {
        LOG_ERROR("纹理加载失败: " + filepath + " - " + stbi_failure_reason());
        return 0;
    }
    
    GLenum format;
    if (channels == 1)
        format = GL_RED;
    else if (channels == 3)
        format = GL_RGB;
    else if (channels == 4)
        format = GL_RGBA;
    else {
        LOG_ERROR("不支持的通道数: " + std::to_string(channels));
        stbi_image_free(data);
        return 0;
    }
    
    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    stbi_image_free(data);
    
    GLenum error = glGetError();
    if (error != GL_NO_ERROR) {
        LOG_ERROR("OpenGL纹理错误: " + GetGLErrorString(error));
        glDeleteTextures(1, &textureID);
        return 0;
    }
    
    LOG_INFO("纹理加载成功: " + filepath + " (" + std::to_string(width) + "x" + std::to_string(height) + ")");
    return textureID;
}

GLuint TextureLoader::Load3DTexture(const std::string& filepath, int width, int height, int depth) {
    LOG_INFO("正在加载3D纹理: " + filepath);
    
    stbi_set_flip_vertically_on_load(true);
    
    int channels;
    unsigned char* data = stbi_load(filepath.c_str(), &width, &height, &channels, 0);
    
    if (!data) {
        LOG_ERROR("3D纹理加载失败: " + filepath + " - " + stbi_failure_reason());
        return 0;
    }
    
    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_3D, textureID);
    
    glTexImage3D(GL_TEXTURE_3D, 0, GL_RGBA, width, height, depth, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_3D);
    
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    stbi_image_free(data);
    
    GLenum error = glGetError();
    if (error != GL_NO_ERROR) {
        LOG_ERROR("OpenGL 3D纹理错误: " + GetGLErrorString(error));
        glDeleteTextures(1, &textureID);
        return 0;
    }
    
    LOG_INFO("3D纹理加载成功: " + filepath);
    return textureID;
}

bool TextureLoader::CheckTextureError(GLuint textureID) {
    if (!glIsTexture(textureID)) {
        LOG_ERROR("纹理对象无效");
        return false;
    }
    return true;
}

void TextureLoader::FreeTexture(GLuint textureID) {
    if (textureID != 0) {
        glDeleteTextures(1, &textureID);
    }
}

std::string TextureLoader::GetGLErrorString(GLenum error) {
    switch (error) {
        case GL_NO_ERROR:          return "无错误";
        case GL_INVALID_ENUM:      return "无效枚举";
        case GL_INVALID_VALUE:     return "无效值";
        case GL_INVALID_OPERATION: return "无效操作";
        case GL_STACK_OVERFLOW:    return "栈溢出";
        case GL_STACK_UNDERFLOW:   return "栈下溢";
        case GL_OUT_OF_MEMORY:     return "内存不足";
        default:                   return "未知错误";
    }
}
