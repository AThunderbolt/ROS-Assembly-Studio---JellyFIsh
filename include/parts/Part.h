#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <glm/glm.hpp>
using PartID = std::uint64_t;
//using JointID = std::uint64_t;

class Part{
    protected:
        PartID id = 0;
        std::string name = "Part";
        glm::vec3 position{0.0f};
        glm::vec3 rotation{0.0f};
        glm::vec3 color{1.0f,1.0f,1.0f};
        float mass = 0.0f;
       // std::vector<JointID> connectedJoints;
    public:
        virtual ~Part() = default;
        virtual float GetVolume() const = 0;
        virtual int GetFaceCount() const = 0;
        virtual float GetFaceArea(int FaceIndex)const = 0;
        virtual std::string GetShapeName() const = 0;
        const std::string& GetName()const;
        void SetName(const std::string& newName);
        float GetMass() const;
        void SetMass(float newMass);
        glm::vec3 GetRotation() const;
        void SetRotation( const glm::vec3& newPosition);
        glm::vec3 GetPosition() const;
        void SetPosition(const glm::vec3& newRotation);
        
        glm::vec3 GetColor() const;
        void SetColor(const glm::vec3& newColor);
};