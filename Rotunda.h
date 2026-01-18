#ifndef ROTUNDA_H
#define ROTUNDA_H

//  ÷„Ì‰ «·ﬂ·«” «·œ«Œ·Ì · Ã‰» Œÿ√ Incomplete Type
#include "RotundaInterior.h"
#include "RotundaLighting.h" 
class Rotunda{
private:
    // Dimensions
    float radiusOuter;
    float radiusInner;
    float height;
    int segments;
    float platformRotation;
    RotundaLighting* lightingSystem;
    // Internal Zones Calculation
    float rCore;
    float rCirculation;
    float rThreshold;

    // Pointer to Interior Logic
    RotundaInterior* interiorDesign;

    // Private Helper Methods
    bool isDoorwayAngle(float angle);
    void drawInternalFloor();
    void drawCentralPlatform();
    void drawBalustrades();
    void setupInteriorLighting();

    // Private Architecture Methods
    void drawStructuralWalls(float baseH);
    void drawMainEntrance(float gapRad,float baseH);
    void drawCelestialRoof(float baseH);
    void drawCrownRing(float baseH,float topH);
    void drawRotatingPlatform();
public:
    Rotunda(float r,float h,float thick);
    ~Rotunda(); // Destructor definition

    void draw();
    bool checkCollision(float x,float z);
};

#endif