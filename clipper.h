#ifndef CLIPPER
#define CLIPPER
#include "vector_math.h"


/*
Takes two points and a plane and finds the intersection from the first point to the second point on it
Writes the percentage of the origion point used (for interpolation) to "percent"
from: starting point
to: point going towards
plane: plane to find point on
*/

Vec4 fromToPlaneIntersection(Vec4 from, Vec4 to, Vec4 plane, float* percent){
    Vec4 line = to - from;
    
    float equals = 0 - plane.x * from.x - plane.y * from.y - plane.z * from.z - plane.w * from.w;
    float t = equals/(line.x * plane.x + line.y * plane.y + line.z * plane.z + line.w * plane.w);

    *percent = t;
    return from + line * t;
}


//first point outside, other 2 in
/*
Creates two new triangles based one one input triangle. The first point is behind the near plane, the other two in front
vec1: vec4 behind near plane
norm1: associated normal with first

vec2
*/
void doubleClip(Vec4 vec1, Vec3 norm1, Vec4 vec2, Vec3 norm2, Vec4 vec3, Vec3 norm3, int writeLocation, Vec4 newVert[], Vec3 newNorm[]){
            float percentStore;
            Vec4 newPoint1 = fromToPlaneIntersection(vec1, vec2, Vec4(0,0,1,1), &percentStore);

            newVert[writeLocation] = newPoint1;
            newNorm[writeLocation] = norm1*percentStore + norm2*(1-percentStore);
            writeLocation++;

            newVert[writeLocation] = vec2;
            newNorm[writeLocation] = norm2;
            writeLocation++;

            newVert[writeLocation] = vec3;
            newNorm[writeLocation] = norm3;
            writeLocation++;

            float percentStore2;
            Vec4 newPoint2 = fromToPlaneIntersection(vec1, vec3, Vec4(0,0,1,1), &percentStore2);

            newVert[writeLocation] = newPoint1;
            newNorm[writeLocation] = norm1*percentStore + norm2*(1-percentStore);;
            writeLocation++;

            newVert[writeLocation] = vec3;
            newNorm[writeLocation] = norm3;
            writeLocation++;

            newVert[writeLocation] = newPoint2;
            newNorm[writeLocation] = norm1*percentStore2 + norm3*(1-percentStore2);
            writeLocation++;
}


//first point inside, other two out
/*
    Creates one new triangle from three points. one point is in front of the near plane, others behind.
    vec1: First vertex, in front of plane
    norm1: first vertex normal
    vec2: second vertex, behind near plane
    norm2: second vertex normal
    vec3: third vertex, behind near plane
    norm3: third vertex normal
    writeLocation: buffer offset to write new points to
    newVert: buffer to write the new points to
    newNorm: buffer to write new interpolated normals to
*/
void singleClip(Vec4 vec1, Vec3 norm1, Vec4 vec2, Vec3 norm2, Vec4 vec3, Vec3 norm3, int writeLocation, Vec4 newVert[], Vec3 newNorm[]){
            float percentStore;
            float percentStore2;
            Vec4 newPoint1 = fromToPlaneIntersection(vec2, vec1, Vec4(0,0,1,1), &percentStore);
            Vec4 newPoint2 = fromToPlaneIntersection(vec3, vec1, Vec4(0,0,1,1), &percentStore2);

            newVert[writeLocation] = vec1;
            newNorm[writeLocation] = norm1;
            writeLocation++;

            newVert[writeLocation] = newPoint1;
            newNorm[writeLocation] = norm2*percentStore + norm1*(1-percentStore);
            writeLocation++;

            newVert[writeLocation] = newPoint2;
            newNorm[writeLocation] = norm3*percentStore + norm1*(1-percentStore2);
            writeLocation++;

}


/*
Transforms an array of verticies in clip space by clipping to the near plane.
verticies: array of verticies to clip
normals: corrosponding normals for each vert
vertexCount: number of verticies in array
newVerticies: new array to write updated list to
newNormals: new array to write updated normals to
*/
int clipSpaceTransform(Vec4 verticies[], Vec3 normals[], int vertexCount, Vec4 newVerticies[], Vec3 newNormals[]){
    int writeBuffer = 0;
    for(int i = 0; i<vertexCount; i+=3){

        //get the triangle verticies in order
        Vec4 v1 = verticies[i];
        Vec4 v2 = verticies[i+1];
        Vec4 v3 = verticies[i+2];
    

        //if all three points are behind the near plane, skip this itteration, removing the tri 
        /*
            Remove things all less than the negative of the planes
        */
        if(v1.z < -v1.w && v2.z < -v2.w && v3.z < -v3.w){
            continue;
        }

        if(v1.x < -v1.w && v2.x < -v2.w && v3.x < -v3.w){
            continue;
        }

        if(v1.y < -v1.w && v2.y < -v2.w && v3.y < -v3.w){
            continue;
        }

        /*
            Remove things all greater than the positive of the planes
        */
        if(v1.z > v1.w && v2.z > v2.w && v3.z > v3.w){
            continue;
        }

        if(v1.x > v1.w && v2.x > v2.w && v3.x > v3.w){
            continue;
        }

        if(v1.y > v1.w && v2.y > v2.w && v3.y > v3.w){
            continue;
        }

        Vec3 n1 = normals[i];
        Vec3 n2 = normals[i+1];
        Vec3 n3 = normals[i+2];

        // doing it the silly way because im tired


        // checks for tri's with one point behind near plane, two in front
        if(v1.z < -v1.w && !(v2.z < -v2.w) && !(v3.z < -v3.w)){
            doubleClip(v1, n1, v2, n2, v3, n3, writeBuffer, newVerticies, newNormals);
            writeBuffer += 6;
        }

        else if(v3.z < -v3.w && !(v1.z < -v1.w) && ! (v2.z < -v2.w)){
            doubleClip(v3, n3, v1, n1, v2, n2, writeBuffer, newVerticies, newNormals);
            writeBuffer += 6;
        }

        else if(v2.z < -v2.w && !(v3.z < -v3.w)&& !(v1.z < -v1.w)){
            doubleClip(v2, n2, v3, n3, v1, n1, writeBuffer, newVerticies, newNormals);
            writeBuffer += 6;
        }


        // for single triangle clipping (2 points behind) first point in front

        else if(!(v1.z < -v1.w) &&  v2.z < -v2.w &&  v3.z < -v3.w){
            singleClip(v1, n1, v2, n2, v3, n3, writeBuffer, newVerticies, newNormals);
            writeBuffer += 3;
        }

        else if(!(v3.z < -v3.w) &&  v1.z < -v1.w &&  v2.z < -v2.w){
            singleClip(v3, n3, v1, n1, v2, n2, writeBuffer, newVerticies, newNormals);
            writeBuffer += 3;
        }

        else if(!(v2.z < -v2.w)&&  v3.z < -v3.w &&  v1.z < -v1.w){
            singleClip(v2, n2, v3, n3, v1, n1, writeBuffer, newVerticies, newNormals);
            writeBuffer += 3;
        }
        
        // if all points are inside, just write the whole triangle to the buffer
        else{
            newVerticies[writeBuffer] = v1;
            newNormals[writeBuffer] = n1;
            writeBuffer++;

            newVerticies[writeBuffer] = v2;
            newNormals[writeBuffer] = n2;
            writeBuffer++;

            newVerticies[writeBuffer] = v3;
            newNormals[writeBuffer] = n3;
            writeBuffer++;

        }

    }

    return writeBuffer;
}


#endif