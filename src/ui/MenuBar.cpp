#include "MenuBar.h"
#include "imgui.h"

void MenuBar::Draw(){
    newProjectRequested = false;
    addBoxRequested = false;
    //add bar
    if(ImGui::BeginMainMenuBar()){
        if(ImGui::BeginMenu("add")){
            if(ImGui::MenuItem("Box")){
                addBoxRequested = true;
            }
            ImGui::EndMenu();
        }
        //file
        if(ImGui::BeginMenu("File")){
            if (ImGui::MenuItem("New Project")){newProjectRequested = true;}
            ImGui::MenuItem("Open Project", nullptr, false, false);
            ImGui::MenuItem("Save Project",nullptr, false, false);
            ImGui::Separator();
            ImGui::MenuItem("Import", nullptr, false, false);
            ImGui::MenuItem("Export", nullptr, false, false);
            ImGui::MenuItem("Undo", nullptr, false, false);
            ImGui::EndMenu();
        }
        if(ImGui::BeginMenu("View")){
            ImGui::MenuItem("Hierarchy", nullptr, &showHierarchy);
            ImGui::EndMenu();
        }
        if(ImGui::BeginMenu("Settings")){
            ImGui::MenuItem("Editor Settings", nullptr, &showSettings);
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }
}