#ifndef DCORDS
#define DCORDS

#include "vector_math.h"


/*
Performs perspective divide on all points in passed buffer. passes on normals.
pointBuffer: Buffer holding vert data
normalBuffer: Buffer holding normal data
vertexCount: number of verts in pointBuffer
writePointBuffer: buffer to write new points to
writeNormalBuffer: buffer to write normals to (unchanged)

returns the verts updated (should be same as vertexCount, largely redundant)

*/
int convertToDeviceCoords(Vec4 pointBuffer[], Vec3 normalBuffer[], int vertexCount, Vec4 writePointBuffer[], Vec3 writeNormalBuffer[])
{
    for(int i = 0; i<vertexCount; i++){
        writePointBuffer[i] = (pointBuffer[i] * (1/pointBuffer[i].w));
        writeNormalBuffer[i] = normalBuffer[i];
    }
    return vertexCount;
}


#endif