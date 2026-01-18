#ifndef ECO_WING_INTERIOR_H
#define ECO_WING_INTERIOR_H

class EcoWingInterior{
private:
    float width;
    float length;
    float height;

    float mezzH;
    float mezzStartZ;

    float stairWidth;
    float stairLength;
    float stairXPos;
    float stairZStart;

    // دوال الرسم المساعدة
    void drawFloorsAndMezzanine(bool isReflectionPass);
    void drawLivingStaircase();
    void drawOrganicSeating();

    // ✅ المنصة الجديدة (Zen Platform)
    void drawZenPlatform(float x,float y,float z);

    void drawRainOfLight();
    void drawVolumetricLightBeams(); // مخففة
    void drawTurbineBlade(float length);
    void drawArchitecturalTurbine();
    void drawStraightRailing(float startX,float startZ,float endX,float endZ,float yBase);

    void drawFloorEnergyGrid();
    void drawGreenWall(float x,float z,float w,float h,bool onXAxis);

    // تفاصيل دقيقة
    void drawExpansionJoints();
    void drawTensionCables();
    void drawInfoKiosk(float x,float z,float angle,bool isReflection);
    void drawDustMotes();

    // دالة تجميع المشهد
    void drawSceneObjects(bool isReflection);

public:
    EcoWingInterior(float w,float l,float h);
    ~EcoWingInterior();

    void draw(); // تحتوي على منطق الانعكاس (Stencil)
};

#endif