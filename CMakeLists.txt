cmake_minimum_required(VERSION 3.20)

project(JellyFish)

set(CMAKE_CXX_STANDARD 20)

find_package(glfw3 CONFIG REQUIRED)
Find_package(glm CONFIG REQUIRED)
Find_package(glad CONFIG REQUIRED)

add_executable(JellyFish src/core/main.cpp
src/rendering/Renderer.cpp
src/rendering/Shader.cpp

src/core/Camera.cpp
src/core/CameraInput.cpp
src/core/Model.cpp

src/parts/Part.cpp
src/parts/BoxPart.cpp

src/ui/EditorSettings.cpp
src/ui/EditorState.cpp
src/ui/FilePanel.cpp
src/ui/HierarchyPanel.cpp
src/ui/MenuBar.cpp
src/ui/PropertiesPanel.cpp

third_party/imgui/imgui.cpp
third_party/imgui/imgui_draw.cpp
third_party/imgui/imgui_tables.cpp
third_party/imgui/imgui_widgets.cpp
third_party/imgui/backends/imgui_impl_glfw.cpp
third_party/imgui/backends/imgui_impl_opengl3.cpp
)

target_include_directories(JellyFish PRIVATE include 
include/core 
include/rendering 
include/ui
include/parts

third_party/imgui
third_party/imgui/backends
)

target_link_libraries(JellyFish PRIVATE glfw glm::glm glad::glad)