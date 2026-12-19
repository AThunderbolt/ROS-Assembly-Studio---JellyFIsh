#pragma once

struct Joint{
    JointID id;
    std::string name;
    PartID parentID;
    PartID parentID;
    glm::vec3 position{0.0f};
    glm::vec3 rotation{0.0f};
};