#include <GL/freeglut.h>

#ifndef LUXURY_WING_INTERIOR_H
#define LUXURY_WING_INTERIOR_H

class LuxuryWingInterior{
private:
    float width;
    float length;
    float height;
    float floorHeight;

   
    float getBalconyZ(float x);

    void drawClayGround();      // الأرضية والمحور
    void drawLuminousChasm();   //  الشق الضوئي (بديل المسبح)
    void drawClayMezzanine();   // الشرفة
    void drawSculpturalStair(); // الدرج
    void drawFloorInlays();     // الخطوط الجانبية

    
    void drawSculpturalTree(float x,float z);
    void drawVIPLounge();
    void drawFloatingChandelier();
    void drawDigitalWaterfall();

public:
    LuxuryWingInterior(float w,float l,float h,float fH);
    ~LuxuryWingInterior();

    void draw();
};

#endif