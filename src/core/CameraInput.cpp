#include "CameraInput.h"
#include "Camera.h"

#include <GLFW/glfw3.h>
struct GlFWwindow;

void CameraInput::Update(GLFWwindow*window, Camera& camera){

    double mouseX;
    double mouseY;
        const float rotateSpeed = 1.0f;
        const float zoomSpeed = 0.05f;

    glfwGetCursorPos(window, &mouseX, &mouseY);

    if(firstMouse){
        lastX = mouseX;
        lastY = mouseY;
        firstMouse = false;
    }

    double dx = mouseX -lastX;
    double dy = mouseY -lastY;

    lastX = mouseX;
    lastY = mouseY;
    // const float rotateSpeed = 0.25f;

    if(glfwGetMouseButton(window,GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS){
        camera.Rotate(static_cast<float>(dx),static_cast<float>(-dy));
    }
    // const float zoomSpeed = 0.10f;
    
    
    ///previous implentations before pitch and yawn


    if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){
        camera.Rotate(-rotateSpeed, 0.0f);
    }
    if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
        camera.Zoom(-zoomSpeed);
    }
    if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){
        camera.Rotate(rotateSpeed, 0.0f);
    }
    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
    camera.Zoom(zoomSpeed);
    }
}