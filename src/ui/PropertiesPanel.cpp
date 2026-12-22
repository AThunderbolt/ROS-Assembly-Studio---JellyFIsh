#include "PropertiesPanel.h"

#include "EditorState.h"
#include "Part.h"
#include "BoxPart.h"

#include "imgui.h"

#include <cstdio>


void PropertiesPanel::Draw(EditorState& state){
    ImGui::Begin("Properties");
    Part* part = state.selectedPart;
    if(!part){
        ImGui::Text("No part selected.");
        ImGui::End();
        return;
    }
    ImGui::Text("Shape: %s", part->GetShapeName().c_str());

    char nameBuffer[128];
    std::snprintf(nameBuffer, sizeof(nameBuffer),"%s",part->GetName().c_str());

    if(ImGui::InputText("Name", nameBuffer,sizeof(nameBuffer))){
        if(nameBuffer[0] != '\0')part->SetName(nameBuffer);
    }
    ImGui::Separator();

    glm::vec3 position = part->GetPosition();

    if(ImGui::DragFloat3("Position(m)", &position.x,0.01f)){
        part->SetPosition(position);
    }
    glm::vec3 rotation = part->GetRotation();

    if(ImGui::DragFloat3("Rotation(rad)", &rotation.x,0.01f)){
        part->SetRotation(rotation);
    }
    ImGui::Separator();

    float mass = part->GetMass();

    if(ImGui::DragFloat("Mass(kg)", &mass,0.01f,0.0f,10000.0f)){
        part->SetMass(mass);
    }

    glm::vec3 color = part->GetColor();

    if(ImGui::ColorEdit3("Color", &color.x)){
        part->SetColor(color);
    }

    ImGui::Separator();

    if(BoxPart* box = dynamic_cast<BoxPart*>(part)){
        ImGui::Text("Box Dimesnsions");

        float length = box->GetLength();
        float width = box->GetWidth();
        float height = box->GetHeight();

        if(ImGui::DragFloat("Length (m)", &length,0.01f, 0.01f,100.0f)){
            box->SetLength(length);
        }
        if(ImGui::DragFloat("Width (m)",&width,0.01,0.01,100.0f)){
            box->SetWidth(width);
        }
        if(ImGui::DragFloat("Height (m)",&height,0.01,0.01,100.0f)){
            box->SetHeight(height);
        }
        ImGui::Separator();

        ImGui::Text("Volume: %3.f m^3", box->GetVolume());
        ImGui::Text("Faces: %d", box->GetFaceCount());
    }
    ImGui::End();
}





