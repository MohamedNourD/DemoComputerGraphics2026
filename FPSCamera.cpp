#include "FPSCamera.h"
#include <GL/freeglut.h>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

FPSCamera::FPSCamera(float startX,float startY,float startZ)
    : posX(startX),posY(startY),posZ(startZ),
    yaw(-90.0f),pitch(0.0f),fov(45.0f) {
}

void FPSCamera::updateView() {
    float yawRad=yaw*(static_cast<float>(M_PI)/180.0f);
    float pitchRad=pitch*(static_cast<float>(M_PI)/180.0f);

    float dirX=cos(yawRad)*cos(pitchRad);
    float dirY=sin(pitchRad);
    float dirZ=sin(yawRad)*cos(pitchRad);

    float targetX=posX+dirX;
    float targetY=posY+dirY;
    float targetZ=posZ+dirZ;

    gluLookAt(posX,posY,posZ,
        targetX,targetY,targetZ,
        0.0f,1.0f,0.0f);
}

void FPSCamera::move(float dForward,float dRight) {
    float yawRad=yaw*(static_cast<float>(M_PI)/180.0f);

    float fwdX=cos(yawRad);
    float fwdZ=sin(yawRad);

    float rightX=sin(yawRad);
    float rightZ=-cos(yawRad);

    posX+=(fwdX*dForward)+(rightX*dRight);
    posZ+=(fwdZ*dForward)+(rightZ*dRight);
}

void FPSCamera::moveUp(float dUp) {
    posY+=dUp;
}

void FPSCamera::rotate(float dYaw,float dPitch) {
    yaw+=dYaw;
    pitch+=dPitch;

    if(pitch>89.0f) pitch=89.0f;  // تقييد الزاوية لمنع الشقلبة
    if(pitch<-89.0f) pitch=-89.0f;
}

void FPSCamera::zoom(float amount) {
    fov+=amount;
    if(fov>90.0f) fov=90.0f; // قيم منطقية للـ Zoom
    if(fov<10.0f) fov=10.0f;
}

// 🔥 التصحيح هنا: استخدام الأسماء الصحيحة للمتغيرات 🔥
void FPSCamera::setPosition(float newX,float newY,float newZ) {
    this->posX=newX;
    this->posY=newY;
    this->posZ=newZ;
}

// 🔥 دوال الجلب (Getters) المطلوبة للمشروع 🔥
float FPSCamera::getX() { return posX; }
float FPSCamera::getY() { return posY; }
float FPSCamera::getZ() { return posZ; }
float FPSCamera::getFOV() { return fov; }