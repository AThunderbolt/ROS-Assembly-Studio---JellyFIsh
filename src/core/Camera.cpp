#include "Camera.h"

#include <algorithm>
#include <glm/gtc/constants.hpp>
#include <cmath>

Camera::Camera(): target(0.0f,0.0f,0.0f), distance(15.0f), yaw(-45.0f), pitch(-25.0f){}

glm::vec3 Camera::GetPosition() const{
    float yawRad = glm::radians(yaw);
    float pitchRad = glm::radians(pitch);
    glm::vec3 offset;
    offset.x = distance * cos(pitchRad)*cos(yawRad);
    offset.y = distance * sin(pitchRad);
    offset.z = distance * cos(pitchRad)*sin(yawRad);

    return target + offset;
}

glm::mat4 Camera::GetViewMatrix() const{
    return glm::lookAt(GetPosition(),target, glm::vec3(0.0f,1.0f,0.0f));
}

void Camera::Rotate(float dx, float dy){
    const float sensitivity = 0.25f;

    yaw += dx * sensitivity;
    pitch += dy * sensitivity;
    pitch = std::clamp(pitch, -89.0f,89.0f);
}

void Camera::Zoom(float amount){
    distance -= amount;
    distance = std::clamp(distance,2.0f,100.0f);
}



//nolonger hard coding these values to test camera
// // Camera::Camera(): position(10.0f,10.0f,10.0f), target(10.0f,0.0f,0.0f){}

// glm::mat4 Camera::GetViewMatrix() const{
//     return glm::lookAt(position, target, glm::vec3(0.0f,1.0f,0.0f));
// }