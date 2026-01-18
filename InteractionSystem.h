#ifndef INTERACTION_SYSTEM_H
#define INTERACTION_SYSTEM_H

#include <string>
#include <vector>
#include <cmath>

class Interactable{
public:
    float x,z,radius;
    std::string message;

    Interactable(float _x,float _z,float _r,std::string _msg)
        : x(_x),z(_z),radius(_r),message(_msg) {
    }

    virtual ~Interactable() {} // Destructor «› —«÷Ì „Â„
    virtual void onInteract()=0;

    bool isPlayerClose(float px,float pz) {
        float dx=px-x;
        float dz=pz-z;
        return (dx*dx+dz*dz)<(radius*radius);
    }
};

class InteractionManager{
private:
    std::vector<Interactable*> objects;
    Interactable* currentFocus;

public:
    InteractionManager(): currentFocus(nullptr) {}

    void registerObject(Interactable* obj) {
        objects.push_back(obj);
    }

    void update(float px,float pz) {
        currentFocus=nullptr;
        float minD=9999.0f;
        for(auto* obj:objects){
            if(obj->isPlayerClose(px,pz)){
                float dist=sqrt(pow(px-obj->x,2)+pow(pz-obj->z,2));
                if(dist<minD){ minD=dist; currentFocus=obj; }
            }
        }
    }

    void trigger() {
        if(currentFocus) currentFocus->onInteract();
    }

    std::string getPrompt() {
        if(currentFocus) return "[F] "+currentFocus->message;
        return "";
    }
};

#endif