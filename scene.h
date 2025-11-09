#ifndef SCENE_CLASS
#define SCENE_CLASS

#include <SPI.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
 #include <cmath>

#include "box.h"
#include "camera.h"
#include "vertex_shader.h"
#include "clipper.h"
#include "device_coords.h"
#include "draw_buffer.h"
#include "box_collision.h"



class Scene
{
    public:

    //Size of each vertex (floats)
        int attributes_size = 6;

    //Pointer to display
        Adafruit_SSD1306* display;
    
    //Screen size information
        int width = 128;
        int height = 64;

    //Camera to render scene from
        Camera cam = Camera(Vec3(0,0,0), 45, (float)width/(float)height);
        

    //Buffers to store information during rendering pipeline
        Vec4 clipSpace[100];
        Vec3 clipSpaceNormals[100];

        Vec4 NDCSpace[100];
        Vec3 NDCNormals[100];

        Vec4 finalScreenSpace[100];
        Vec3 finalScreenSpaceNormals[100];  

    //Buffer containing position of each cube
        Vec3 cubes[100];
    //Number of cubes/write offset in the buffer
        int cubeOffset = 0;
        int maxCubes = 50;

    Scene(Adafruit_SSD1306* disp){
        display = disp;
    }

    /*
        Draws all the stored cubes to the Scenes display.
    */
    void drawCubes(){
        
        (*display).clearDisplay();
        for(int i = 0; i<cubeOffset; i++){

            //generate the traslation matrix based on the cube were drawing
            Matrix4x4 translationMatrix = translate(cubes[i]);
            //Make the matrix that converts points to clip space by combining translation matrix, cam space matrix, and the projection matrix
            Matrix4x4 vertexShadingMatrix = cam.projectionMatrix * cam.camSpaceMatrix * translationMatrix;
            //conver the points with the matrix above
            int vertices = vertex_shade_mesh(boxVertices, attributes_size, sizeof(boxVertices)/sizeof(float)/attributes_size, vertexShadingMatrix, clipSpace, clipSpaceNormals);

            //Perform near plane clipping on all the new points in clip space
            int newPoints = clipSpaceTransform(clipSpace, clipSpaceNormals, vertices, NDCSpace, NDCNormals);

            //perform perspective divide and convert to coordinates in between [0, 1]
            int finalPoints = convertToDeviceCoords(NDCSpace, NDCNormals, newPoints, finalScreenSpace, finalScreenSpaceNormals);


            //draw the triangles
            drawBuffer(display, finalScreenSpace, finalPoints, width, height);
        }
    }


    //adds a cube to the cubes list
    //cube: vec3 representing the cubes position in space
    void addCube(Vec3 cube){
        if(cubeOffset < maxCubes){
            cubes[cubeOffset] = cube;
            cubeOffset++;
        }

    }

    //returns the distance from the camera pointing forward to the nearest box. Returns far distance if no valid box exists
    float getDistanceToTarget(){
        float intersection = cam.far;
        for(int i = 0; i < cubeOffset; i++){
            float distToBox = lineBoxIntersection(cam.position, cam.forwards, cubes[i]);
            if(distToBox < intersection && distToBox >= 0){
                intersection = distToBox;
            }
        }
        return intersection;
    }

    //returns the index of the cubes array of the block the camera is looking at. returns far distance if not existant
    int getNearestTargetIndex(){
        float intersection = cam.far;
        int index = -1;
        for(int i = 0; i < cubeOffset; i++){
            float distToBox = lineBoxIntersection(cam.position, cam.forwards, cubes[i]);
            if(distToBox < intersection && distToBox >= 0){
                intersection = distToBox;
                index = i;
            }
        }
        return index;
    }

    //removes cube from cubes list at given index
    int deleteCubeAtIndex(int index){
        if(index < cubeOffset && index >= 0){
            for(int i = index+1; i < cubeOffset; i++){
                cubes[i-1] = cubes[i];
            }
            cubeOffset -= 1;
            return 1;
        }
        return -1;
    }

    //adds cube to cubes list based on where the camera is looking
    int placeCube(){
        if(cubeOffset < maxCubes){
            float distance = getDistanceToTarget();
            
            if(distance < cam.far && distance >= 0){
                distance -= .01;
            } 
            else{
                distance = 3.0f;
            }

            Vec3 position = cam.position + normalize(cam.forwards)*distance;
            position.x = std::round(position.x);
            position.y = std::round(position.y);
            position.z = std::round(position.z);
            addCube(position);
            return cubeOffset;
        }
        return -1;
    }

    


};


#endif