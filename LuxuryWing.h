#ifndef LUXURY_WING_H
#define LUXURY_WING_H

#include "WingBase.h"

class LuxuryWingInterior;

class LuxuryWing: public WingBase{
private:
    LuxuryWingInterior* interior;

    // --- 📐 الأبعاد المعدلة (زيادة المساحة 4%) ---
    // القيمة الأصلية كانت 3.5 و 4.0
    // نضربها في 1.04 لزيادة مساحة السقف فقط دون التأثير على مواقع الأعمدة
    const float ROOF_OVERHANG_X=3.5f*1.04f;
    const float ROOF_OVERHANG_Z=4.0f*1.04f;

    const int   ROOF_SEGMENTS_X=30;
    const int   ROOF_SEGMENTS_Z=60;

    // دالة الارتفاع الموجي
    float getWaveHeight(float x,float z);

    // دوال الرسم
    void drawDynamicColumns();
    void drawSingleShellRoof();
    void drawGlassWalls();

protected:
    void drawRoof() override;

public:
    LuxuryWing();
    ~LuxuryWing() override;

    void toggleLuxuryTheme();
    void draw() override;
};

#endif