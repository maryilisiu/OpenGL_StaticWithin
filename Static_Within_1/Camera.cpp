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
        //cameraTarget = pct din spatiul 3D spre care priveste camera playerului
        //cameraTarget =unde se uita playerul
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

        cameraPosition += movement;//actual pos of camera
        cameraTarget += movement;


        //implement the min distance between an obj and the camera of the player
        //limit the position of the camera within the rectangle of the room
        //the x coord of the player camera cannot go beyond the x of the room

        float playerRadius = 0.35f;
        //max x and z of the room
        //these values are from the obj room file
        //FACEM NUMA X SI Z PT CA IN OPENGL Y SE REFERA LA INALTIME
        //X -> STANGA-DREAPTA
		//X -> FATA-SPATE
		//Y -> SUS-JOS
        float minX = -9.989182f + playerRadius;
        float maxX = 7.891555f - playerRadius;

        float minZ = -18.221699f + playerRadius;
        float maxZ = -5.069442f - playerRadius;

        glm::vec3 oldPosition = cameraPosition;
        //oldPosition = pozitia camerei inainte de a face corectia si a limita 
        // cameraPosition in room space
        //glm::clamp limiteaza cameraPosition.x/cameraPosition.z intre limitele date ca arg1 si 2 fct clamp
        cameraPosition.x = glm::clamp(cameraPosition.x, minX, maxX);
        cameraPosition.z = glm::clamp(cameraPosition.z, minZ, maxZ);

        //daca avem o coliziune, prin fct clamp, limitam pozitia camerei in interiorul
        //room ului
        
        //aceasta linie de cod face ca atunci cand corectam cameraPosition
        //sa corectam si cameraTarget deoarece de exp sa zicem ca avem, oldPosition =12 pt x,
        //dar limita max de x =10, atunci cameraPosition e corectat cu 
        // clamp si e trimis inapoi la maxX =10 , dar camera target este inca
        // in legatura cu oldPosition pt ca nu a luat in considerare corectia
        //si atunci cand playerul e mutat inapoi la maxX el se va uiat sa zicem ca
        //targetul e in sus, se va uita oblic in loc sa se uite perpendicular in sus
        //de aia facem corectia cu cameraTarget si aceasta linie de cod
        //READUCE TARGETUL DE VIEW LA POZITIA CAMEREI
        cameraTarget += cameraPosition - oldPosition;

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
