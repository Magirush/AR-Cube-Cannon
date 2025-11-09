#ifndef DRAWBUFF
#define DRAWBUFF

#include "vector_math.h"


void drawBuffer(Adafruit_SSD1306* display, Vec4 finalScreenSpace[], int points, int width, int height){
    for(int i = 0; i<points; i+=3){
        (*display).drawTriangle((((finalScreenSpace[i].x)+1)/2)*width, (((finalScreenSpace[i].y)+1)/2)*height, (((finalScreenSpace[i+1].x)+1)/2)*width, (((finalScreenSpace[i+1].y)+1)/2)*height, (((finalScreenSpace[i+2].x)+1)/2)*width, (((finalScreenSpace[i+2].y)+1)/2)*height, 1);
     }
}

#endif