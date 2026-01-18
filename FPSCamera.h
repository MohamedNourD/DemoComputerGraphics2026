#ifndef FPSCAMERA_H
#define FPSCAMERA_H

class FPSCamera{
private:
    float posX,posY,posZ;
    float yaw,pitch;
    float fov;

    // ÀÊ«»  «› —«÷Ì… ··ÕœÊœ
    const float MAX_PITCH=89.0f;
    const float MIN_PITCH=-89.0f;
    const float MAX_FOV=90.0f;
    const float MIN_FOV=10.0f;

public:
    FPSCamera(float startX,float startY,float startZ);

    void updateView();
    void move(float dForward,float dRight);
    void moveUp(float dUp);
    void rotate(float dYaw,float dPitch);
    void zoom(float amount);

    // «·œÊ«· «·„÷«›… ÕœÌÀ«
    void setPosition(float newX,float newY,float newZ);

    float getX();
    float getY();
    float getZ();
    float getFOV();
};

#endif