#pragma once
#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>
    // this class is responsible for camera position, rotation, and zoom;
class Camera{
    private:
        glm::vec3 target;

        float distance;
        float yaw;
        float pitch;
        
    // glm::vec3 position;
    // glm::vec3 target;

    public:
        Camera();
        glm::mat4 GetViewMatrix() const;

        void Rotate(float dx, float dy);
        void Zoom(float amount);
        glm::vec3 GetPosition()const;
        // void MoveForward(float amount);
        // void MoveRight(float amount);
};


  















//////////old camera logic from learnopengl
//    // Camera():position(0.0f,0.0f,3.0f), target(0.0f, 0.0f, 0.0f){}
//     ///pov
//     glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);  
//     //direction
//     glm::vec3 cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);
//     glm::vec3 cameraDirection = glm::normalize(cameraPos - cameraTarget);
//     //right axis
//     glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f); 
//     glm::vec3 cameraRight = glm::normalize(glm::cross(up, cameraDirection));
//     //up axis 
//     glm::vec3 cameraUp = glm::cross(cameraDirection, cameraRight);
//     //look at
//     glm::mat4 view;
//     view = glm::lookAt(glm::vec3(0.0f, 0.0f, 3.0f), 
//             glm::vec3(0.0f, 0.0f, 0.0f), 
//             glm::vec3(0.0f, 1.0f, 0.0f));
