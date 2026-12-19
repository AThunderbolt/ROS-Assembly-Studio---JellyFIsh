#pragma once
#include <string>
#include <vector>
#include <memory>
#include <utility>

#include "Part.h"

class Model{
    private:
        std::string name = "Robot";
        std::vector<std::unique_ptr<Part>>parts;
       // std::vector<Joint> joints;
    public:
        Model() = default;
        const std::string& GetName() const;
        void SetName(const std::string& newName);
        
        float GetTotalMass() const;
        float GetTotalVolume() const;
        void AddPart(std::unique_ptr<Part> part);
        const std::vector<std::unique_ptr<Part>>& GetParts() const;
        std::size_t GetPartCount() const;
        //void AddJoint(const Joint& joint);
};