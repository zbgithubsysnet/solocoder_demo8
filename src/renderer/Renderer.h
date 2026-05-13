#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <memory>
#include "../core/Camera.h"
#include "TextureLoader.h"

class Renderer {
public:
    static Renderer& Instance();
    
    bool Initialize(int width, int height, const char* title);
    void Shutdown();
    
    void BeginFrame();
    void EndFrame();
    
    bool ShouldClose();
    void SetWindowTitle(const char* title);
    
    Camera* GetCamera() { return camera_.get(); }
    GLFWwindow* GetWindow() { return window_; }
    
    void OnWindowResize(int width, int height);
    
    void EnableDebugOutput();
    static void GLAPIENTRY DebugCallback(GLenum source, GLenum type, GLuint id, GLenum severity,
                                         GLsizei length, const GLchar* message, const void* userParam);

private:
    Renderer() = default;
    
    GLFWwindow* window_ = nullptr;
    std::unique_ptr<Camera> camera_;
    
    int windowWidth_ = 0;
    int windowHeight_ = 0;
};
