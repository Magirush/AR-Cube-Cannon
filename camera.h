#ifndef CAMERA_CLASS
#define CAMERA_CLASS

#include <math.h>
#include "vector_math.h"


class Camera 
{
    public:
     Vec3 position = Vec3(0, 0, 0);
     Vec3 forwards = Vec3(0, 0, 1);
     Vec3 up = Vec3(0, 1, 0);



     Matrix4x4 camSpaceMatrix = Matrix4x4(1.0f);
     Matrix4x4 projectionMatrix = Matrix4x4(1.0f);

     float roll = 0;
     float pitch = 0;
     float yaw = 0;

     float FOV = 45.0f;
     float AspectRatio;

     float near = 1.0f;
     float far = 100.0f;


     Camera(Vec3 pos, float fov, float aspect){
        AspectRatio = aspect;
        position = pos;
        FOV = to_radians(fov);
        cameraSpace();
        projectionMatrixCalc();
     }

     void rotateRollPitchYaw(float rotationRoll, float rotationPitch, float rotationYaw){

        roll = rotationRoll;
        pitch = rotationPitch;
        yaw = rotationYaw;
        

        Vec3 newDirection(0,0,0);
        Vec3 newUpDirection(0,0,0);

        newUpDirection.y = cos(to_radians(roll));
        newUpDirection.x = sin(to_radians(roll));

        up = normalize(newUpDirection);

        newDirection.x = sin(to_radians(yaw)) * cos(to_radians(pitch));
        newDirection.y = sin(to_radians(pitch));
        newDirection.z = cos(to_radians(yaw)) * cos(to_radians(pitch));
        
        forwards = normalize(newDirection);

        cameraSpace();

     }



     void cameraSpace(){
        //forwards = glm::rotate(pitch, glm::vec3(1,0,0)) * forwards;
        //forwards = glm::rotate(yaw, glm::vec3(0,1,0)) * forwards;
        
        camSpaceMatrix = lookAt(position, position + forwards, up);
     }

     void projectionMatrixCalc(){
         projectionMatrix = getProjectionMatrix(FOV, AspectRatio, near, far);
     }

     void moveForwards(float distance){
        position = position + forwards * distance;
        cameraSpace();
     }

     void moveRight(float distance){
        Vec3 right = cross(forwards, up);
        position = position + right * distance;
        cameraSpace();
     }

      void moveUp(float distance){
        position = position + up * distance;
        cameraSpace();
     }

     void setPosition(float xV, float yV, float zV){
      position.x = xV;
      position.y = yV;
      position.z = zV;
      cameraSpace();
     }



};



#endif