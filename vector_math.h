#ifndef VECTORMATH
#define VECTORMATH

#include <math.h>
#include <stdio.h>
#include <string.h>




class Vec3
{
    public:
        float x;
        float y;
        float z;

    Vec3(){
        x = 0;
        y = 0;
        z = 0;
    }

    Vec3(float xV, float yV, float zV){
        x = xV;
        y = yV;
        z = zV;
    }

    Vec3 operator*(const Vec3 &other){
        return Vec3(x * other.x, y * other.y, z * other.z);
    }

    Vec3 operator*(const float scaler){
        return Vec3(x * scaler, y * scaler, z * scaler);
    }

    Vec3 operator+(const Vec3 &other){
        return Vec3(x + other.x, y + other.y, z + other.z);
    }
    Vec3 operator-(const Vec3 &other){
        return Vec3(x - other.x, y - other.y, z - other.z);
    }
};



class Vec4{
    public:
        float x;
        float y;
        float z;
        float w;

    Vec4(){
        x = 0;
        y = 0;
        z = 0;
        w = 0;
    }
    Vec4(float xV, float yV, float zV, float wV){
        x = xV;
        y = yV;
        z = zV;
        w = wV;
    }

    Vec4(Vec3 vec, float wV){
        x = vec.x;
        y = vec.y;
        z = vec.z;
        w = wV;
    }

    Vec4 operator*(const Vec4 &other){
        return Vec4(x * other.x, y * other.y, z * other.z, w * other.w);
    }

    Vec4 operator*(const float scaler){
        return Vec4(x * scaler, y * scaler, z * scaler, w * scaler);
    }

    Vec4 operator+(const Vec4 &other){
        return Vec4(x + other.x, y + other.y, z + other.z, w + other.w);
    }
    Vec4 operator-(const Vec4 &other){
        return Vec4(x - other.x, y - other.y, z - other.z, w - other.w);
    }
};



//functions for working with vec3s

Vec3 normalize(Vec3 input_vector){
    float divisor = 1/sqrt((input_vector.x * input_vector.x + input_vector.y * input_vector.y + input_vector.z * input_vector.z));
    return Vec3(input_vector.x * divisor, input_vector.y * divisor, input_vector.z * divisor);
}

Vec3 cross(Vec3 vec1, Vec3 vec2){
    float val1 = vec1.y * vec2.z - vec1.z * vec2.y;
    float val2 = -1*(vec1.x * vec2.z - vec1.z * vec2.x);
    float val3 = vec1.x * vec2.y - vec1.y * vec2.x;
    return Vec3(val1, val2, val3);
}

float dot(Vec3 vec1, Vec3 vec2){
    return vec1.x * vec2.x + vec1.y * vec2.y + vec1.z * vec2.z;
}


//Class for representing 4x4 matricies

class Matrix4x4{
    public:
        Vec4 column1;
        Vec4 column2;
        Vec4 column3;
        Vec4 column4;

    //initialize the diagonal values
    Matrix4x4(float value){
        column1 = Vec4(value, 0, 0, 0);
        column2 = Vec4(0, value, 0, 0);
        column3 = Vec4(0, 0, value, 0);
        column4 = Vec4(0, 0, 0, value);
    }

    Vec4 operator*(const Vec4 &vec){
        //initialize new vector
        Vec4 newVector = Vec4(0,0,0,0);
        //dot product the rows of the matrix with the vector to get each component of the new vector
        newVector.x = column1.x * vec.x + column2.x * vec.y + column3.x * vec.z + column4.x * vec.w;
        newVector.y = column1.y * vec.x + column2.y * vec.y + column3.y * vec.z + column4.y * vec.w;
        newVector.z = column1.z * vec.x + column2.z * vec.y + column3.z * vec.z + column4.z * vec.w;
        newVector.w = column1.w * vec.x + column2.w * vec.y + column3.w * vec.z + column4.w * vec.w;
        //return result
        return newVector;
    }

    Matrix4x4 operator*(const Matrix4x4 &otherMat){
        //initialize new matrix
        Matrix4x4 newMatrix = Matrix4x4(1.0f);

        //
        newMatrix.column1 = *this * otherMat.column1;
        newMatrix.column2 = *this * otherMat.column2;
        newMatrix.column3 = *this * otherMat.column3;
        newMatrix.column4 = *this * otherMat.column4;

        return newMatrix;

    }
};


Matrix4x4 transpose(Matrix4x4 mat){
    //Make a new matrix
    Matrix4x4 newMat = Matrix4x4(1.0f);

    //swap the rows and columns of the old matrix
    newMat.column1 = Vec4(mat.column1.x, mat.column2.x, mat.column3.x, mat.column4.x);
    newMat.column2 = Vec4(mat.column1.y, mat.column2.y, mat.column3.y, mat.column4.y);
    newMat.column3 = Vec4(mat.column1.z, mat.column2.z, mat.column3.z, mat.column4.z);
    newMat.column4 = Vec4(mat.column1.w, mat.column2.w, mat.column3.w, mat.column4.w);

    //Return it
    return newMat;
}


//Creates a 4x4 matrix that takes a point and transforms it to be in the coordinate space of a given camera
//This space is based on the camera position, the position its looking at, and a vector representing globlal "up"
Matrix4x4 lookAt(Vec3 position, Vec3 target, Vec3 up){
    Vec3 forwardVec = normalize(target - position);
    Vec3 rightVec = normalize(cross(up, forwardVec));
    Vec3 upVec = normalize(cross(forwardVec, rightVec));

    //Construct the look at matrix
    Matrix4x4 newLookAtMatrix = Matrix4x4(1.0f);

    //Set all the columns
    newLookAtMatrix.column1.x = rightVec.x;
    newLookAtMatrix.column1.y = upVec.x;
    newLookAtMatrix.column1.z = forwardVec.x;
    newLookAtMatrix.column1.w = 0;

    newLookAtMatrix.column2.x = rightVec.y;
    newLookAtMatrix.column2.y = upVec.y;
    newLookAtMatrix.column2.z = forwardVec.y;
    newLookAtMatrix.column2.w = 0;

    newLookAtMatrix.column3.x = rightVec.z;
    newLookAtMatrix.column3.y = upVec.z;
    newLookAtMatrix.column3.z = forwardVec.z;
    newLookAtMatrix.column3.w = 0;

    newLookAtMatrix.column4.x = 0.0f;
    newLookAtMatrix.column4.y = 0.0f;
    newLookAtMatrix.column4.z = 0.0f;
    newLookAtMatrix.column4.w = 1.0f;

    //Now we must construct the translation matrix and multiply it with the rotation matrix above

    Matrix4x4 translation = Matrix4x4(1.0f);
    translation.column4.x = -position.x;
    translation.column4.y = -position.y;
    translation.column4.z = -position.z;
    translation.column4.w = 1;

    

    return newLookAtMatrix * translation;
}


Matrix4x4 getProjectionMatrix(float FOV, float AR, float near, float far){
    Matrix4x4 newMatrix = Matrix4x4(0.0f);

    newMatrix.column1.x = (1/(AR * tan(FOV/2)));

    newMatrix.column2.y = (1/tan(FOV/2));

    newMatrix.column3.z = (far/(far-near));
    newMatrix.column3.w = 1.0f;

    newMatrix.column4.z = ((-1.0f*far*near)/(far-near));

    return newMatrix;

    //NOTE: everything still needs to be adjusted for depth. This is done by dividing by the w
    //of the output vector, wich will store our Z
}


  //Make a new matrix that translates a vec4 by the given vec3
Matrix4x4 translate(Vec3 translation){
    Matrix4x4 translation_matrix = Matrix4x4(1.0f);

    translation_matrix.column4.x = translation.x;
    translation_matrix.column4.y = translation.y;
    translation_matrix.column4.z = translation.z;

    return translation_matrix;
}

//Other misc functions


//convert from degrees to radians
float to_radians(float degrees){
    return degrees * (3.14159f/180.0f);
}

#endif