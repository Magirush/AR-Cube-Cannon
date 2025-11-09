#ifndef COLLIDEBOX
#define COLLIDEBOX

#include <algorithm>
#include "vector_math.h"


/*
Given a starting point, a direction, and the position of a 1x1x1 box center, determine if the line passes
through the box and if so return the distance to the box
*/
float lineBoxIntersection(Vec3 start, Vec3 direction, Vec3 boxPosition){
    Vec3 dir = normalize(direction);

    float xMin = boxPosition.x - .5;
    float xMax = boxPosition.x + .5;

    float yMin = boxPosition.y - .5;
    float yMax = boxPosition.y + .5;

    float zMin = boxPosition.z - .5;
    float zMax = boxPosition.z + .5;

    float xMinIntersect;
    float xMaxIntersect;
    float yMinIntersect;
    float yMaxIntersect;
    float zMinIntersect;
    float zMaxIntersect;

    
    if(dir.x == 0){
        if(!(start.x <= xMax && start.x >= xMin)){
            return -1.0f;
        }
        xMinIntersect = 0;
        xMaxIntersect = 101;
    }
    else
    {
        xMinIntersect = (xMin - start.x)/dir.x;
        xMaxIntersect = (xMax - start.x)/dir.x;
    }

    if(dir.y == 0){
        if(!(start.y < yMax && start.y > yMin)){
            return -1.0f;
        }
        yMinIntersect = 0;
        yMaxIntersect = 101;
    }
    else{
        yMinIntersect = (yMin - start.y)/dir.y;
        yMaxIntersect = (yMax - start.y)/dir.y;
    }

    if(dir.z == 0){
        if(!(start.z < zMax && start.z > zMin)){
            return -1.0f;
        }
        zMinIntersect = 0;
        zMaxIntersect = 101;
    }
    else{
        zMinIntersect = (zMin - start.z)/dir.z;
        zMaxIntersect = (zMax - start.z)/dir.z;
    }


    float xClose = std::min(xMinIntersect, xMaxIntersect);
    float xFar = std::max(xMinIntersect, xMaxIntersect);

    float yClose = std::min(yMinIntersect, yMaxIntersect);
    float yFar = std::max(yMinIntersect, yMaxIntersect);

    float zClose = std::min(zMinIntersect, zMaxIntersect);
    float zFar = std::max(zMinIntersect, zMaxIntersect);

    //Now that we know when the line enters and leaves each bounding area, check if its in all three at once

    float maxClose = std::max( std::max(xClose, yClose), zClose);
   

    float minFar = std::min(std::min(xFar, yFar), zFar);

    if(maxClose <= minFar){
        return maxClose;
    }
    return -1;

    



}



#endif