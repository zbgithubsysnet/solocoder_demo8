#include "Camera.h"
#include <cmath>

Camera::Camera(float fov, float aspect, float near, float far)
    : position_(glm::vec3(0.0f, 0.0f, 5.0f))
    , target_(glm::vec3(0.0f, 0.0f, 0.0f))
    , worldUp_(glm::vec3(0.0f, 1.0f, 0.0f))
    , yaw_(-90.0f)
    , pitch_(0.0f)
    , fov_(fov)
    , aspectRatio_(aspect)
    , nearPlane_(near)
    , farPlane_(far)
    , movementSpeed_(2.5f)
    , mouseSensitivity_(0.1f)
    , zoom_(fov) {
    UpdateCameraVectors();
}

void Camera::SetPosition(const glm::vec3& position) {
    position_ = position;
    UpdateCameraVectors();
}

void Camera::SetTarget(const glm::vec3& target) {
    target_ = target;
    glm::vec3 direction = glm::normalize(target_ - position_);
    yaw_ = glm::degrees(std::atan2(direction.z, direction.x));
    pitch_ = glm::degrees(std::asin(direction.y));
    UpdateCameraVectors();
}

void Camera::SetUp(const glm::vec3& up) {
    worldUp_ = up;
    UpdateCameraVectors();
}

void Camera::SetFOV(float fov) {
    fov_ = fov;
    zoom_ = fov;
}

void Camera::SetAspectRatio(float aspect) {
    aspectRatio_ = aspect;
}

void Camera::SetNearPlane(float near) {
    nearPlane_ = near;
}

void Camera::SetFarPlane(float far) {
    farPlane_ = far;
}

glm::vec3 Camera::GetPosition() const {
    return position_;
}

glm::vec3 Camera::GetTarget() const {
    return target_;
}

glm::vec3 Camera::GetUp() const {
    return up_;
}

float Camera::GetFOV() const {
    return fov_;
}

float Camera::GetAspectRatio() const {
    return aspectRatio_;
}

float Camera::GetNearPlane() const {
    return nearPlane_;
}

float Camera::GetFarPlane() const {
    return farPlane_;
}

glm::mat4 Camera::GetViewMatrix() const {
    return glm::lookAt(position_, target_, up_);
}

glm::mat4 Camera::GetProjectionMatrix() const {
    return glm::perspective(glm::radians(zoom_), aspectRatio_, nearPlane_, farPlane_);
}

glm::mat4 Camera::GetViewProjectionMatrix() const {
    return GetProjectionMatrix() * GetViewMatrix();
}

void Camera::ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch) {
    xoffset *= mouseSensitivity_;
    yoffset *= mouseSensitivity_;

    yaw_ += xoffset;
    pitch_ += yoffset;

    if (constrainPitch) {
        if (pitch_ > 89.0f)
            pitch_ = 89.0f;
        if (pitch_ < -89.0f)
            pitch_ = -89.0f;
    }

    UpdateCameraVectors();
}

void Camera::ProcessMouseScroll(float yoffset) {
    zoom_ -= (float)yoffset;
    if (zoom_ < 1.0f)
        zoom_ = 1.0f;
    if (zoom_ > 45.0f)
        zoom_ = 45.0f;
}

void Camera::ProcessKeyboard(int direction, float deltaTime) {
    float velocity = movementSpeed_ * deltaTime;
    if (direction == 0) position_ += right_ * velocity;
    if (direction == 1) position_ -= right_ * velocity;
    if (direction == 2) position_ += glm::normalize(glm::cross(right_, worldUp_)) * velocity;
    if (direction == 3) position_ -= glm::normalize(glm::cross(right_, worldUp_)) * velocity;
}

void Camera::UpdateCameraVectors() {
    glm::vec3 front;
    front.x = std::cos(glm::radians(yaw_)) * std::cos(glm::radians(pitch_));
    front.y = std::sin(glm::radians(pitch_));
    front.z = std::sin(glm::radians(yaw_)) * std::cos(glm::radians(pitch_));
    
    target_ = position_ + glm::normalize(front);
    right_ = glm::normalize(glm::cross(target_ - position_, worldUp_));
    up_ = glm::normalize(glm::cross(right_, target_ - position_));
}
