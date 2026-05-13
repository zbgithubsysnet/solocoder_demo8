#pragma once

#include <string>
#include <glad/glad.h>
#include "../core/Logger.h"

class TextureLoader {
public:
    static GLuint LoadTexture(const std::string& filepath, bool flipVertically = true);
    static GLuint Load3DTexture(const std::string& filepath, int width, int height, int depth);
    
    static bool CheckTextureError(GLuint textureID);
    static void FreeTexture(GLuint textureID);

private:
    static std::string GetGLErrorString(GLenum error);
};
