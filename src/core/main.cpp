#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
//classes, also keep main WINDOW code only
#include "Scene.h"
#include "Camera.h"
#include "Renderer.h"
#include "CameraInput.h"

int main(){

    Scene scene;
    Camera camera;
    CameraInput cameraInput;
    Renderer renderer;

    if(!glfwInit()){
        glfwTerminate();
        return -1;
    }
    //intailze GLFW, then creaate window, mainloop clean up;
    GLFWwindow* window = glfwCreateWindow(1280, 720, "Ros2 ASSEMBLY STUDIO", nullptr, nullptr);
    
    if(!window){
        glfwTerminate();
        return -1;
    }
    
    glfwMakeContextCurrent(window);
    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){ return -1;}
    if(!renderer.Init()){return -1;}
    //Dear imGUI
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    (void)io;
    ImGui::StyleColorsDark();//
    ImGui_ImplGlfw_InitForOpenGL(window,true);
    ImGui_ImplOpenGL3_Init("#version 330");
    
    
    while(!glfwWindowShouldClose(window)){
        //////////////////camerainput 
        cameraInput.Update(window, camera);
      //
        glClearColor(0.1,0.1f,0.15f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // finally lets us view the grid
        //glClear(GL_COLOR_BUFFER_BIT);
        //renderer.h logic here
        //glm::mat4 viewProj{1.0f};
        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 projection =glm::perspective(glm::radians(45.0f),1280.0f/720.0f,0.1f,100.0f);
        glm::mat4 viewProj = projection * view;
        

        renderer.DrawGrid(viewProj);
        renderer.DrawAxes(viewProj);
        // Dear imGui
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        ImGui::Begin("JellyFish");
        ImGui::Text("Welcome to JellyFish");
        ImGui::Text("ROS2 Assembly Studio");
        ImGui::End();
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        //
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    
    renderer.Shutdown();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}