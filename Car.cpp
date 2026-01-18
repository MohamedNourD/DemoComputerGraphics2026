#include "Car.h"
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/freeglut.h>
#include <cmath>

// تضمين كافة أجزاء السيارة
#include "FrontEnd.h"
#include "RearEnd.h"
#include "BodyMiddle.h"
#include "RoofTop.h"
#include "Wheel.h"

// إعداد خامة الجسم (الأحمر المعدني لـ AMG)
void setMetallicRed() {
    GLfloat mat_ambient[]={0.2f,0.0f,0.0f,1.0f};
    GLfloat mat_diffuse[]={0.6f,0.05f,0.05f,1.0f};
    GLfloat mat_specular[]={0.8f,0.6f,0.6f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT,mat_ambient);
    glMaterialfv(GL_FRONT,GL_DIFFUSE,mat_diffuse);
    glMaterialfv(GL_FRONT,GL_SPECULAR,mat_specular);
    glMaterialf(GL_FRONT,GL_SHININESS,90.0f);
    glColor3f(0.6f,0.05f,0.05f);
}

// دالة رسم الرفرف (تم نقلها من UrbanTitan لتكون متاحة لـ Car)
void drawFender(float x,float y,float z) {
    glPushMatrix();
    glTranslatef(x,y,z);
    glRotatef(90,0,1,0);
    setMetallicRed();

    float radiusOuter=1.35f,radiusInner=1.0f,width=1.3f;
    float halfW=width/2.0f;

    glBegin(GL_QUAD_STRIP);
    for(int i=0; i<=180; i+=10){
        float angle=i*3.14159f/180.0f;
        glNormal3f(cos(angle),sin(angle),0.0f);
        glVertex3f(cos(angle)*radiusOuter,sin(angle)*radiusOuter,-halfW);
        glVertex3f(cos(angle)*radiusOuter,sin(angle)*radiusOuter,halfW);
    }
    glEnd();
    glPopMatrix();
}

Car::Car(float _x,float _y,float _z,float _r,float _g,float _b)
    : x(_x),y(_y),z(_z),r(_r),g(_g),b(_b) {
}

Car::~Car() {}

void Car::draw(float drawX,float drawY,float drawZ,float angle) {
    GLfloat lightPos[]={0.0f,10.0f,10.0f,1.0f};
    glLightfv(GL_LIGHT0,GL_POSITION,lightPos);
    glPushMatrix();

    // التموضع والدوران
    glTranslatef(drawX,drawY,drawZ);
    glRotatef(angle,0,1,0);

    // تفعيل الإضاءة (بدونها ستظهر السيارة سوداء في القاعة)
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0); // تأكد أن الضوء مفعل في مشروعك الأصلي
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);

    setMetallicRed();

    // 1. الهيكل الأساسي (Main Chassis)
    glPushMatrix();
    glTranslatef(0.0f,1.8f,0.0f);
    glScalef(4.4f,1.8f,9.0f);
    glutSolidCube(1.0);
    glPopMatrix();

    // 2. المقصورة (Cabin)
    glPushMatrix();
    glTranslatef(0.0f,3.4f,-0.6f);
    glScalef(4.0f,1.4f,7.8f);
    glutSolidCube(1.0);
    glPopMatrix();

    // 3. الرفارف (Fenders) - الإضافة المهمة من UrbanTitan
    drawFender(2.21f,0.9f,2.8f);   // أمامي يمين
    drawFender(-2.21f,0.9f,2.8f);  // أمامي يسار
    drawFender(2.21f,0.9f,-2.8f);  // خلفي يمين
    drawFender(-2.21f,0.9f,-2.8f); // خلفي يسار

    // 4. استدعاء المكونات التفصيلية
    BodyMiddle bm; bm.drawDetailedDoors(); bm.drawSideSteps(); bm.drawMirrors();
    FrontEnd fe; fe.drawGrille(); fe.drawHeadlights(); fe.drawBumper();
    RearEnd re; re.drawBackDoor(); re.drawSpareWheel(); re.drawTailLights(); re.drawRearBumper(); re.drawRearWindow();
    RoofTop rt; rt.drawWindows(); rt.drawRoofDetails();

    // 5. العجلات
    Wheel w;
    w.draw(2.3f,0.9f,2.8f,0,false);
    w.draw(-2.3f,0.9f,2.8f,0,true);
    w.draw(2.3f,0.9f,-2.8f,0,false);
    w.draw(-2.3f,0.9f,-2.8f,0,true);

    glPopMatrix();
}