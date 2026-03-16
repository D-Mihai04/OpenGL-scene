#include "Camera.hpp"
#include <iostream>

namespace gps {

  
    Camera::Camera(glm::vec3 cameraPosition, glm::vec3 cameraTarget, glm::vec3 cameraUp) {
        this->cameraPosition = cameraPosition;
        this->cameraTarget = cameraTarget;

     
        this->cameraFrontDirection = glm::normalize(cameraTarget - cameraPosition);

     
        this->cameraRightDirection = glm::normalize(glm::cross(cameraFrontDirection, glm::vec3(0.0f, 1.0f, 0.0f)));


        this->cameraUpDirection = glm::cross(cameraRightDirection, cameraFrontDirection);
    }

 
    glm::mat4 Camera::getViewMatrix() {
      
        return glm::lookAt(cameraPosition, cameraTarget, this->cameraUpDirection);
    }

    
    void Camera::move(MOVE_DIRECTION direction, float speed) {
        
        switch (direction) {
        case MOVE_FORWARD:
            cameraPosition += cameraFrontDirection * speed;
            break;
        case MOVE_BACKWARD:
            cameraPosition -= cameraFrontDirection * speed;
            break;
        case MOVE_RIGHT:
            cameraPosition += cameraRightDirection * speed;
            break;
        case MOVE_LEFT:
            cameraPosition -= cameraRightDirection * speed;
            break;
        }

        if (cameraPosition.y != 1.0f) {
            cameraPosition.y = 1.0f;
        }
      /*  std::cout << "Camera position: x=" << cameraPosition.x
            << " y=" << cameraPosition.y
            << " z=" << cameraPosition.z << std::endl;*/

		
        
        
        
        cameraTarget = cameraPosition + cameraFrontDirection;
    }

   
    void Camera::rotate(float pitch, float yaw) {
        
        glm::vec3 front;
        front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        front.y = sin(glm::radians(pitch));
        front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

        this->cameraFrontDirection = glm::normalize(front);

       
        this->cameraRightDirection = glm::normalize(glm::cross(cameraFrontDirection, glm::vec3(0.0f, 1.0f, 0.0f)));
        this->cameraUpDirection = glm::normalize(glm::cross(cameraRightDirection, cameraFrontDirection));

        cameraTarget = cameraPosition + cameraFrontDirection;
    }
}