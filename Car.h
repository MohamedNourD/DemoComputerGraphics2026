#ifndef CAR_H
#define CAR_H

#include <GL/freeglut.h>

class Car{
public:
    float x,y,z;
    float r,g,b;

    // Constructor íØÇÈŞ 6 ÈÇÑÇãÊÑÇÊ
    Car(float _x,float _y,float _z,float _r,float _g,float _b);
    ~Car();

    // ÏÇáÉ ÇáÑÓã ÇáÃÓÇÓíÉ ÇáÊí ÊÓÊÏÚíåÇ İí Rotunda
    void draw(float drawX,float drawY,float drawZ,float angle);
};

#endif