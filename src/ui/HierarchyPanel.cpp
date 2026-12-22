#include "HierarchyPanel.h"

#include "Model.h"
#include "Part.h"
#include "EditorState.h"

#include "Imgui.h"//thirdptry
#include <string>



void HierarchyPanel::Draw(Model* model, EditorState& state){
    ImGui::Begin("Hierarchy");
    if(!model){
        ImGui::Text("No project opened.");
        ImGui::End();
        return;
    }

    ImGui::Text("Model: %s", model->GetName().c_str());
    ImGui::Separator();

    const auto& parts = model->GetParts();

    for(std::size_t i = 0; i < parts.size(); ++i){
        Part* part = parts[i].get();
        if(!part)continue;
        bool selected = (state.selectedPart == part); //dc

        std::string label = part->GetName() + "##part_" + std::to_string(i);

        if(ImGui::Selectable(label.c_str(), selected)){
            state.selectedPart = part;
        }
     }
    ImGui::End();
}
