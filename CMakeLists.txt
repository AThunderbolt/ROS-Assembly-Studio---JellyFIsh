cmake_minimum_required(VERSION 3.20)

project(JellyFish)

set(CMAKE_CXX_STANDARD 20)

find_package(glfw3 CONFIG REQUIRED)
Find_package(glm CONFIG REQUIRED)
Find_package(glad CONFIG REQUIRED)

add_executable(JellyFish src/core/main.cpp src/rendering/Renderer.cpp src/rendering/Shader.cpp src/core/Camera.cpp src/core/CameraInput.cpp)

target_include_directories(JellyFish PRIVATE include include/core include/rendering include/ui)

target_link_libraries(JellyFish PRIVATE glfw glm::glm glad::glad)