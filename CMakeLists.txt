cmake_minimum_required(VERSION 3.20)
project(MedVision3D VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(DEFINED ENV{VCPKG_ROOT})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "Vcpkg toolchain file")
endif()

find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(Stb REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

set(SOURCES
    src/main.cpp
    src/renderer/Renderer.cpp
    src/renderer/TextureLoader.cpp
    src/renderer/Mesh.cpp
    src/renderer/Shader.cpp
    src/ui/ImGuiBackend.cpp
    src/ui/Sidebar.cpp
    src/core/Logger.cpp
    src/core/Camera.cpp
    src/medical/MedicalScene.cpp
)

set(HEADERS
    src/renderer/Renderer.h
    src/renderer/TextureLoader.h
    src/renderer/Mesh.h
    src/renderer/Shader.h
    src/ui/ImGuiBackend.h
    src/ui/Sidebar.h
    src/core/Logger.h
    src/core/Camera.h
    src/medical/MedicalScene.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw
    glad::glad
    imgui::imgui
    nlohmann_json::nlohmann_json
    glm::glm
)

target_include_directories(${PROJECT_NAME} PRIVATE ${Stb_INCLUDE_DIR})

if(WIN32)
    target_compile_definitions(${PROJECT_NAME} PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(${PROJECT_NAME} PRIVATE MEDVISION_DEBUG)
endif()
