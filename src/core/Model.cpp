#include "Model.h"
#include <memory>
#include <utility>
#include <vector>
#include<string>

const std::string& Model::GetName() const{return name;}

void Model::SetName(const std::string& newName){name = newName;}

void Model::AddPart(std::unique_ptr<Part> part){
    if(part){
        parts.push_back(std::move(part));
    }
}

const std::vector<std::unique_ptr<Part>>& Model::GetParts() const{
    return parts;
}

std::size_t Model::GetPartCount() const{
    return parts.size();
}

float Model::GetTotalMass() const{
    float total =0.0f;
    for(const auto& part: parts){
        total += part->GetMass();
    }
    return total;
}

float Model::GetTotalVolume()const{
    float total = 0.0f;
    for(const auto& part : parts){
        total += part->GetVolume();
    }
    return total;
}