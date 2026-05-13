#include "Renderer.h"
#include "../core/Logger.h"
#include <string>

Renderer& Renderer::Instance() {
    static Renderer instance;
    return instance;
}

bool Renderer::Initialize(int width, int height, const char* title) {
    LOG_INFO("正在初始化渲染器...");
    
    if (!glfwInit()) {
        LOG_ERROR("GLFW初始化失败");
        return false;
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    
    windowWidth_ = width;
    windowHeight_ = height;
    
    window_ = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!window_) {
        LOG_ERROR("窗口创建失败");
        glfwTerminate();
        return false;
    }
    
    glfwMakeContextCurrent(window_);
    glfwSetWindowSizeCallback(window_, [](GLFWwindow* window, int w, int h) {
        Renderer::Instance().OnWindowResize(w, h);
    });
    
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        LOG_ERROR("GLAD初始化失败");
        return false;
    }
    
    float aspect = static_cast<float>(width) / static_cast<float>(height);
    camera_ = std::make_unique<Camera>(45.0f, aspect, 0.1f, 1000.0f);
    
    glViewport(0, 0, width, height);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
#ifdef MEDVISION_DEBUG
    EnableDebugOutput();
#endif
    
    LOG_INFO("渲染器初始化成功");
    return true;
}

void Renderer::Shutdown() {
    if (window_) {
        glfwDestroyWindow(window_);
        window_ = nullptr;
    }
    glfwTerminate();
    LOG_INFO("渲染器已关闭");
}

void Renderer::BeginFrame() {
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::EndFrame() {
    glfwSwapBuffers(window_);
    glfwPollEvents();
}

bool Renderer::ShouldClose() {
    return glfwWindowShouldClose(window_);
}

void Renderer::SetWindowTitle(const char* title) {
    glfwSetWindowTitle(window_, title);
}

void Renderer::OnWindowResize(int width, int height) {
    windowWidth_ = width;
    windowHeight_ = height;
    
    glViewport(0, 0, width, height);
    
    if (camera_) {
        float aspect = static_cast<float>(width) / static_cast<float>(height);
        camera_->SetAspectRatio(aspect);
        LOG_INFO("窗口尺寸变化: " + std::to_string(width) + "x" + std::to_string(height) + 
                 ", 宽高比: " + std::to_string(aspect));
    }
}

void Renderer::EnableDebugOutput() {
    LOG_INFO("正在启用OpenGL调试输出...");
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(DebugCallback, nullptr);
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
    LOG_INFO("OpenGL调试输出已启用");
}

void GLAPIENTRY Renderer::DebugCallback(GLenum source, GLenum type, GLuint id, GLenum severity,
                                        GLsizei length, const GLchar* message, const void* userParam) {
    std::string sourceStr;
    switch (source) {
        case GL_DEBUG_SOURCE_API:             sourceStr = "API"; break;
        case GL_DEBUG_SOURCE_WINDOW_SYSTEM:   sourceStr = "窗口系统"; break;
        case GL_DEBUG_SOURCE_SHADER_COMPILER: sourceStr = "着色器编译器"; break;
        case GL_DEBUG_SOURCE_THIRD_PARTY:     sourceStr = "第三方"; break;
        case GL_DEBUG_SOURCE_APPLICATION:     sourceStr = "应用程序"; break;
        default:                              sourceStr = "未知来源"; break;
    }
    
    std::string typeStr;
    switch (type) {
        case GL_DEBUG_TYPE_ERROR:               typeStr = "错误"; break;
        case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR: typeStr = "弃用行为"; break;
        case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:  typeStr = "未定义行为"; break;
        case GL_DEBUG_TYPE_PORTABILITY:         typeStr = "可移植性"; break;
        case GL_DEBUG_TYPE_PERFORMANCE:         typeStr = "性能"; break;
        case GL_DEBUG_TYPE_MARKER:              typeStr = "标记"; break;
        default:                                 typeStr = "未知类型"; break;
    }
    
    std::string logMessage = "[" + sourceStr + "] [" + typeStr + "] " + message;
    
    switch (severity) {
        case GL_DEBUG_SEVERITY_HIGH:
            LOG_ERROR(logMessage);
            break;
        case GL_DEBUG_SEVERITY_MEDIUM:
            LOG_WARN(logMessage);
            break;
        case GL_DEBUG_SEVERITY_LOW:
            LOG_INFO(logMessage);
            break;
        case GL_DEBUG_SEVERITY_NOTIFICATION:
            LOG_DEBUG(logMessage);
            break;
        default:
            LOG_INFO(logMessage);
            break;
    }
}
