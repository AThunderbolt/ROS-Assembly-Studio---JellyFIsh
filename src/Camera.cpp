#include "Camera.h"

Camera::Camera(): position(10.0f,10.0f,10.0f), target(10.0f,0.0f,0.0f){}

glm::mat4 Camera::GetViewMatrix() const{
    return glm::lookAt(position, target, glm::vec3(0.0f,1.0f,0.0f));
}