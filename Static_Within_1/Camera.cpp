#include <cmath>
#include "Camera.hpp"

namespace gps {

    //Camera constructor
    Camera::Camera(glm::vec3 cameraPosition, glm::vec3 cameraTarget, glm::vec3 cameraUp) {
        //TODO
        this->cameraPosition = cameraPosition;
        this->cameraTarget = cameraTarget;
        this->cameraUpDirection = cameraUp;
        
    }

    //return the view matrix, using the glm::lookAt() function
    glm::mat4 Camera::getViewMatrix() {
        //TODO

        return glm::lookAt(cameraPosition, cameraTarget, this->cameraUpDirection);
    }

    //update the camera internal parameters following a camera move event
    void Camera::move(MOVE_DIRECTION direction, float speed) {
        glm::vec3 front = glm::normalize(cameraTarget - cameraPosition);

        front.y = 0.0f;
        front = glm::normalize(front);

        glm::vec3 right = glm::normalize(
            glm::cross(front, cameraUpDirection)
        );

        glm::vec3 movement(0.0f);

        if (direction == MOVE_FORWARD) {
            movement = front * speed;
        }

        if (direction == MOVE_BACKWARD) {
            movement = -front * speed;
        }

        if (direction == MOVE_LEFT) {
            movement = -right * speed;
        }

        if (direction == MOVE_RIGHT) {
            movement = right * speed;
        }

        cameraPosition += movement;
        cameraTarget += movement;
    }

    //update the camera internal parameters following a camera rotate event
    //yaw - camera rotation around the y axis
    //pitch - camera rotation around the x axis
    void Camera::rotate(float pitch, float yaw) {
        glm::vec3 direction = glm::normalize(cameraTarget - cameraPosition);

        float currentYaw = glm::degrees(atan2(direction.z, direction.x));
        float currentPitch = glm::degrees(asin(glm::clamp(direction.y, -1.0f, 1.0f)));

        currentYaw += yaw;
        currentPitch += pitch;

        currentPitch = glm::clamp(currentPitch, -89.0f, 89.0f);

        glm::vec3 front;

        front.x = cos(glm::radians(currentYaw)) * cos(glm::radians(currentPitch));
        front.y = sin(glm::radians(currentPitch));
        front.z = sin(glm::radians(currentYaw)) * cos(glm::radians(currentPitch));

        cameraFrontDirection = glm::normalize(front);
        cameraTarget = cameraPosition + cameraFrontDirection;
    }
}
