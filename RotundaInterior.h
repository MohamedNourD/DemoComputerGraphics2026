#ifndef ROTUNDA_INTERIOR_H
#define ROTUNDA_INTERIOR_H
#include "UrbanTitan.h"
#include "Car.h"
class RotundaInterior{
private:
    float mainRadius;
    float rVoid;
    float rPathInner;
    float rPathOuter;
    float rAnchor;
   // UrbanTitan myCar;
    Car myCar;
    void drawVoidBoundary();
    void drawCirculationRing();
    void drawOrientationAnchors();
    void drawVerticalFins();
    
public:
    RotundaInterior(float radius);
    void draw();
    Car& getCar();
};

#endif