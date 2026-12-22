#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include<memory>
#include<string>
#include<utility>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
//classes, also keep main WINDOW code only
#include "Scene.h"
#include "Camera.h"
#include "Renderer.h"
#include "CameraInput.h"
#include "MenuBar.h"
#include "EditorState.h"
#include "HierarchyPanel.h"
#include "PropertiesPanel.h"

#include "Model.h"
#include "BoxPart.h"

int main(){

    Scene scene;
    Camera camera;
    CameraInput cameraInput;
    Renderer renderer;
    
    MenuBar menuBar;
    EditorState editorState;
    HierarchyPanel hierarchyPanel;
    PropertiesPanel propertiesPanel;
    std::unique_ptr<Model> activeModel; //---temporay commment remove next line after test
   //std::unique_ptr<Model> activeModel = std::make_unique<Model>(); -- changing back to top line ^
    // //////////TESTING MODELS
    // Model robot;
    
    // robot.SetName("Jeremy");
    
    // auto box = std::make_unique<BoxPart>();
    
    // box->SetLength(8.0f);
    // box->SetWidth(8.0f);
    // box->SetHeight(4.0f);
    // box->SetMass(10.0f);
    
    // robot.AddPart(std::move(box));
    
    // std::cout << "Model: "
    //           << robot.GetName() << '\n';
    
    // std::cout << "Parts: "
    //           << robot.GetPartCount() << '\n';
    
    // std::cout << "Mass: "
    //           << robot.GetTotalMass() << " kg\n";
    
    // std::cout << "Volume: "
    //           << robot.GetTotalVolume() << " m^3\n";
    // /////////////////////////////////////////////////////////OTHER model/test block
    // auto box = std::make_unique<BoxPart>();
    
    // box->SetName("base_link");
    
    // box->SetLength(1.0f);
    // box->SetWidth(1.0f);
    // box->SetHeight(1.0f);
    
    // // Raise the box so it sits on the grid
    // box->SetPosition(glm::vec3(0.0f, 0.5f, 0.0f));
    
    // box->SetColor(glm::vec3(0.2f, 0.5f, 1.0f));
    
    // activeModel->AddPart(std::move(box));
    //////////////////////////////////////////////////////////////END OF TEST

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
        ////////////Part stuff
        if(activeModel){
            renderer.DrawModel(*activeModel, viewProj);
        }
        /////////////////
        // Dear imGui
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        menuBar.Draw();
        // if(menuBar.newProjectRequested){activeModel = std::make_unique<Model>();} -- this line is being update to the next statement to implenent editorstate.h
        if(menuBar.newProjectRequested){
            editorState.selectedPart = nullptr;
            activeModel = std::make_unique<Model>();
        }
        ///
        if(menuBar.addBoxRequested && activeModel){
            auto box = std::make_unique<BoxPart>();
            box->SetName("Box_" + std::to_string(activeModel->GetPartCount() + 1));
            box->SetLength(1.0f);
            box->SetWidth(1.0f);
            box->SetHeight(1.0f);

            box->SetPosition(glm::vec3(0.0f,0.5f,0.0f));
            box->SetColor(glm::vec3(0.2f,0.5f,1.0f));
//activeModel->AddPart(std::move(box));
            Part* newPart = box.get();
            activeModel->AddPart(std::move(box));
            editorState.selectedPart = newPart;
        }
        ImGui::Begin("Project Information");
        
        if (activeModel){
            ImGui::Text("Model: %s",activeModel->GetName().c_str());
        
            ImGui::Text("Parts: %zu",activeModel->GetPartCount());
        }else{
            ImGui::Text("No project opened.");
        }
        
        ImGui::End();
        // TEST to see if  draw works
        // if (menuBar.showHierarchy){ -- this block replace with the following block
        //     ImGui::Begin("Hierarchy");
        //     ImGui::Text("Scene objects will appear here.");
        //     ImGui::End();
        // }
        if(menuBar.showHierarchy){
            hierarchyPanel.Draw(activeModel.get(),editorState);
        }
        
        // if (menuBar.showProperties){ -- this block also getting replace to support slecection part __TEMPORARY__
        //     ImGui::Begin("Properties");
        //     ImGui::Text("Selected part properties will appear here.");
        //     ImGui::End();
        // }
        // /////////////////////Temporty block
        // if(menuBar.showProperties){
        //     ImGui::Begin("Properties");
        //     if(editorState.selectedPart){
        //         ImGui::Text("Selected Part: %s", editorState.selectedPart->GetName().c_str());
        //         ImGui::Text("Shape: %s", editorState.selectedPart->GetShapeName().c_str());
        // // 
        //     }else{
        //         ImGui::Text("No part Selected.");
        //     }
        //     ImGui::End();
        //  }
        // ///////////////////////////////////////////
        if(menuBar.showProperties){
            propertiesPanel.Draw(editorState);
        }
        
        if (menuBar.showSettings){
            ImGui::Begin("Editor Settings");
            ImGui::Text("Camera sensitivity and display settings.");
            ImGui::End();
        }
        ////////////////////////////////ImGui Frame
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