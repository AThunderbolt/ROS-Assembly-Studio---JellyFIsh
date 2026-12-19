#include "Part.h"

const std::string& Part::GetName() const{return name;}

void Part::SetName(const std::string& newName){name = newName;}


float Part::GetMass() const{ return mass;}

void Part::SetMass(float newMass){
    if (newMass >= 0.0f)
    {
        mass = newMass;
    }
}

glm::vec3 Part::GetPosition() const{ return position;}

void Part::SetPosition(const glm::vec3& newPosition){ position = newPosition;}

glm::vec3 Part::GetRotation() const{return rotation;}

void Part::SetRotation(const glm::vec3& newRotation){rotation = newRotation;}


glm::vec3 Part::GetColor() const{return color;}

void Part::SetColor(const glm::vec3& newColor)
{
    color = glm::clamp(
        newColor,
        glm::vec3(0.0f),
        glm::vec3(1.0f)
    );
}