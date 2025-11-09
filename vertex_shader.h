#ifndef VSHADER
#define VSHADER

#include "camera.h"
#include "vector_math.h"

//Transforms mesh into clip space. Writes new verticies and normals to two passed arrays, returns number of writes.
int vertex_shade_mesh(float* mesh, int attributes_size, int verticies, Matrix4x4 vertexShadingMatrix, Vec4* clipSpace, Vec3* clipSpaceNormals){
    int locationPointer = 0;
    for(int i = 0; i<verticies*attributes_size; i += attributes_size){
        Vec4 newVec = Vec4(mesh[i], mesh[i+1], mesh[i+2], 1);
        newVec = vertexShadingMatrix * newVec;
        Vec3 newNormal = Vec3(mesh[i+3], mesh[i+4], mesh[i+5]);
        *(clipSpace+locationPointer) = newVec;
        *(clipSpaceNormals+locationPointer) = newNormal;
        locationPointer++;
    }
    return verticies;
}


#endif