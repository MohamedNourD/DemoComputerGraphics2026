#ifndef ECO_WING_H
#define ECO_WING_H

#include "WingBase.h"
#include "EcoWingInterior.h"

class EcoWing: public WingBase{
private:
    EcoWingInterior* interior;

    void drawYColumns();
    void drawBioRoof();
    void drawLouvers();
    void drawRearGlassWall();

    void setupLighting();

    void drawRoofRimGlow(int segmentsX,int segmentsZ,float stepX,float stepZ);
    void drawLouverRimGlow(float x,float y,float z,float h,float w);
    void drawEntrancePathLights();

public:
    EcoWing();
    ~EcoWing();

    void draw() override;
};

#endif