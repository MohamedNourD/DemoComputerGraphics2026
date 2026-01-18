#ifndef REAREND_H
#define REAREND_H

#include <GL/freeglut.h>

class RearEnd{
public:
    void drawBackDoor();     // الباب والمفصلات
    void drawSpareWheel();   // غطاء العجلة الفاخر
    void drawTailLights();   // المصابيح الخلفية
    void drawRearBumper();   // الصدام الخلفي
    void drawRearWindow();   // الزجاج والممسحة
};

#endif