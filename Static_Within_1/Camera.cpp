#include <cmath>
#include <vector>//adica un array resizable dinamic de obiecte de acelasi tip
#include "Camera.hpp"

//coord pt delimitarea obstacolelor mobilierului din camera
struct CollisonBox {
	float minX;
	float maxX;
    float minY;
    float maxY;
	float minZ;
	float maxZ;
};

//limits of obstacles in the room
//order: {minX, maxX, minY, maxY, minZ, maxZ}
const std::vector<CollisonBox> obstacles = {
    {-9.92f, -7.80f, 0.67f, 7.32f, -17.59f, -12.40f},
    {-9.91f, -4.10f, 0.67f, 7.32f, -7.12f, -5.02f},
    {-4.14f,  1.66f, 0.67f, 7.32f, -7.28f, -5.18f},
    { 1.88f,  4.41f, 0.48f, 7.56f, -6.74f, -5.02f},
    {-4.20f, -1.61f, 0.54f, 2.82f, -18.15f, -11.83f}
};

bool checkFurnitureCollision(const glm::vec3& pos)
{
    const float playerRadius = 0.35f;
    const float playerHeight = 3.5f;
    //in ce interval se afla tot playerul cu inaltimea sa
    float playerMinY = pos.y - playerHeight;
    float playerMaxY = pos.y + 0.2f;

    for (const auto& obj : obstacles)//limitele obiectului taken into account cu radiusul playerului
        if (pos.x > obj.minX - playerRadius && pos.x < obj.maxX + playerRadius &&
            pos.z > obj.minZ - playerRadius && pos.z < obj.maxZ + playerRadius &&
            playerMaxY > obj.minY && playerMinY < obj.maxY)
            return true; //adica suntem in interiorul obiectului
    

    return false;
}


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
        glm::vec3 previousPosition = cameraPosition;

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
        float doorMinZ = -15.016644f;
        float doorMaxZ = -11.305038f;

        bool insideDoor =
            cameraPosition.z > doorMinZ + playerRadius &&
            cameraPosition.z < doorMaxZ - playerRadius;

        float wallX = 7.891555f;
        float insideLimit = wallX - playerRadius;
        float outsideLimit = wallX + playerRadius;

        if (previousPosition.x <= insideLimit) {
            if (!insideDoor && cameraPosition.x > insideLimit) {
                cameraPosition.x = insideLimit;
            }
        }
        else if (previousPosition.x >= outsideLimit) {
            if (!insideDoor && cameraPosition.x < outsideLimit) {
                cameraPosition.x = outsideLimit;
            }
        }

        bool outsideRoom = cameraPosition.x > wallX;

        if (!outsideRoom) {
            cameraPosition.x = glm::max(cameraPosition.x, minX);
            cameraPosition.z = glm::clamp(cameraPosition.z, minZ, maxZ);
        }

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


        //CORECTION OF CAMERA POS AND TARGET WITH OBJ WITHIN ROOM
        //use sliding as well, adica daca exista o coliziune pe axa x
        //pe asa z ar trebui sa ma pot deplasa in continuare
        
        //positionAfterWalls= poz inainte de corectia lovirii cu the mobilier
        glm::vec3 positionAfterWalls = cameraPosition;
        //verificam miscarea pe z, adica daca pe z ne lovin de u obiect
        //ne vom deplasa doar pe x daca este posibil, de aia
        //la z ne ducem la prev pos si pe x ne deplasam in continuare
        //daca este permis
        glm::vec3 testX = cameraPosition;
        //linia de mai jos cu  testX.z ne asigura ca pe z nu va fi o 
        //coliziune pt ca la x ii punem z ul vechi unde nu era coliziune
        //deci daca din urm if avem o coliziune, ea este doar pe x
        testX.z = previousPosition.z;

        if (checkFurnitureCollision(testX)) {
            cameraPosition.x = previousPosition.x;
        }

        //am terminat de verificat coliziune pe OX, acum vedem daca
        //avem pe OZ ul poz camerei actuale, nu a celei prev
        glm::vec3 testZ = cameraPosition;
        if (checkFurnitureCollision(testZ)) {
            cameraPosition.z = previousPosition.z;
        }
        //corectam targhetul ca mai sus
        cameraTarget += cameraPosition - positionAfterWalls;

    }

    void Camera::moveVertical(float distance)
    {
        cameraPosition.y += distance;
        cameraTarget.y += distance;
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
