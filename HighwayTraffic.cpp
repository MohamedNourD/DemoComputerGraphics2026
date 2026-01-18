#include "HighwayTraffic.h"
#include <cmath>
#include <cstdlib>
#include <iostream>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

const float ROAD_RADIUS=450.0f;
const float ROAD_HEIGHT=20.0f;

HighwayTraffic::HighwayTraffic() {
    initCars();
}

void HighwayTraffic::initCars() {
    // عدد السيارات
    for(int i=0; i<20; i++){
        TrafficCar car;

        car.angle=(float)(rand()%360);

        // المسار الداخلي والخارجي
        if(i%2==0){
            car.radius=ROAD_RADIUS-6.0f;
            car.clockwise=true;
            car.speed=0.4f+((rand()%20)/100.0f);
        } else{
            car.radius=ROAD_RADIUS+6.0f;
            car.clockwise=false;
            car.speed=0.4f+((rand()%20)/100.0f);
        }

        car.height=ROAD_HEIGHT+0.5f; // ارتفاع مناسب فوق الطريق

        // ألوان عشوائية زاهية (Saturation عالي)
        // نستخدم HSV logic مبسط لضمان ألوان قوية وليست باهتة
        int colorType=rand()%5;
        switch(colorType){
        case 0: car.r=0.9f; car.g=0.1f; car.b=0.1f; break; // أحمر
        case 1: car.r=0.1f; car.g=0.4f; car.b=0.9f; break; // أزرق
        case 2: car.r=0.9f; car.g=0.8f; car.b=0.1f; break; // أصفر
        case 3: car.r=0.1f; car.g=0.8f; car.b=0.1f; break; // أخضر
        case 4: car.r=0.8f; car.g=0.1f; car.b=0.8f; break; // بنفسجي
        }

        cars.push_back(car);
    }
}

void HighwayTraffic::update() {
    for(auto& car:cars){
        if(car.clockwise){
            car.angle-=car.speed;
            if(car.angle<0) car.angle+=360.0f;
        } else{
            car.angle+=car.speed;
            if(car.angle>360) car.angle-=360.0f;
        }
    }
}

void HighwayTraffic::draw() {
    // حماية الحالة + تفعيل تتبع الألوان
    glPushAttrib(GL_ALL_ATTRIB_BITS);

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
    glEnable(GL_DEPTH_TEST);

    // 🛠️ الحل لمشكلة اللون الرمادي:
    // تفعيل GL_COLOR_MATERIAL يخبر OpenGL أن يستخدم glColor لتلوين المجسم
    // بدلاً من الاعتماد على إعدادات المادة السابقة (لون الجسر)
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT,GL_AMBIENT_AND_DIFFUSE);

    // التأكد من إطفاء أي توهج سابق
    GLfloat noEmit[]={0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_EMISSION,noEmit);

    for(const auto& car:cars){
        glPushMatrix();

        // 1. الموقع
        float rad=car.angle*M_PI/180.0f;
        float x=cos(rad)*car.radius;
        float z=sin(rad)*car.radius;

        glTranslatef(x,car.height,z);

        // 2. الدوران (التوجيه)
        // نقوم بتدوير السيارة لتكون مماسية للدائرة
        // الزاوية السالبة لـ angle توجه العنصر نحو المماس
        float rotAngle=-car.angle;

        // إذا كانت السيارة في المسار المعاكس، نقلبها 180 درجة
        if(!car.clockwise) rotAngle+=180.0f;

        glRotatef(rotAngle,0.0f,1.0f,0.0f);

        // رسم السيارة
        drawSimpleCar(car.r,car.g,car.b,!car.clockwise);

        glPopMatrix();
    }

    glDisable(GL_COLOR_MATERIAL); // تنظيف
    glPopAttrib();
}

void HighwayTraffic::drawSimpleCar(float r,float g,float b,bool reverse) {

    // تكبير حجم السيارة (Scale)
    float size=1.8f;
    glScalef(size,size,size);

    // ===========================
    // 1. جسم السيارة (Body)
    // ===========================
    glColor3f(r,g,b); // هذا سيعمل الآن بسبب GL_COLOR_MATERIAL

    glPushMatrix();
    glTranslatef(0.0f,0.5f,0.0f);

    // 🛠️ تصحيح الأبعاد:
    // X = 1.0 (العرض)
    // Z = 2.0 (الطول - اتجاه الحركة)
    // هذا يحل مشكلة "السيارة بالعرض"
    glScalef(1.0f,0.6f,2.0f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // ===========================
    // 2. السقف (Top)
    // ===========================
    glColor3f(0.2f,0.2f,0.25f); // لون الزجاج/السقف الداكن
    glPushMatrix();
    glTranslatef(0.0f,0.9f,-0.1f); // للخلف قليلاً
    glScalef(0.8f,0.5f,1.2f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // ===========================
    // 3. العجلات (Wheels)
    // ===========================
    glColor3f(0.1f,0.1f,0.1f); // أسود

    auto drawWheel=[&](float wx,float wz){
        glPushMatrix();
        glTranslatef(wx,0.2f,wz);
        // العجلة يجب أن تدور حول X لتكون واقفة، وتواجه Z
        glRotatef(90.0f,0.0f,1.0f,0.0f); // توجيه
        glutSolidTorus(0.15f,0.25f,8,8);
        glPopMatrix();
        };

    // بما أن Z هو الطول، نضع العجلات على محور Z
    drawWheel(0.5f,0.6f);   // يمين أمام
    drawWheel(-0.5f,0.6f);  // يسار أمام
    drawWheel(0.5f,-0.6f);  // يمين خلف
    drawWheel(-0.5f,-0.6f); // يسار خلف

    // ===========================
    // 4. الأضواء (Lights)
    // ===========================

    // (Z+) هو الأمام
    // المصابيح الأمامية (صفراء)
    glColor3f(1.0f,1.0f,0.8f);

    // يمين
    glPushMatrix();
    glTranslatef(0.3f,0.5f,1.01f); // في مقدمة السيارة
    glScalef(0.2f,0.2f,0.05f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // يسار
    glPushMatrix();
    glTranslatef(-0.3f,0.5f,1.01f);
    glScalef(0.2f,0.2f,0.05f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // المصابيح الخلفية (حمراء)
    glColor3f(1.0f,0.0f,0.0f);

    glPushMatrix();
    glTranslatef(0.3f,0.5f,-1.01f); // في مؤخرة السيارة
    glScalef(0.2f,0.2f,0.05f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.3f,0.5f,-1.01f);
    glScalef(0.2f,0.2f,0.05f);
    glutSolidCube(1.0f);
    glPopMatrix();
}