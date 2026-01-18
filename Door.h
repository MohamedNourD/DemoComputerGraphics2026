#ifndef DOOR_H
#define DOOR_H

#include "InteractionSystem.h"
#include "CollisionSystem.h"
#include <GL/freeglut.h> 

enum DoorState{ CLOSED,OPENING,OPEN,CLOSING };

class Door: public Interactable{
private:
    float angle,width,height;
    DoorState state;
    float openFactor; // 0.0 to 1.0 animation
    Collider* myCollider;

public:
    Door(float _x,float _z,float _angle,CollisionManager* colMgr);
    ~Door();

    void onInteract() override;
    void draw();
};

#endif