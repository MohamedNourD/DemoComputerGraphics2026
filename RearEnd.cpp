#include <windows.h>
#include "RearEnd.h"
#include "Wheel.h"
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/freeglut.h> // المكتبة المطلوبة حصراً

// كائن العجلة (نستخدمه إذا أردنا رسم الإطار الداخلي، لكن الغطاء سيغطيه)
Wheel spare;

// --- دوال الخامات (للتناسق مع باقي الملفات) ---
namespace RearMat{
    void setChrome() {
        GLfloat mat_specular[]={0.9f,0.9f,0.9f,1.0f};
        glMaterialfv(GL_FRONT,GL_SPECULAR,mat_specular);
        glMaterialf(GL_FRONT,GL_SHININESS,120.0f);
        glColor3f(0.8f,0.8f,0.85f);
    }
    void setBodyPaint() { // أحمر معدني
        GLfloat mat_specular[]={0.8f,0.6f,0.6f,1.0f};
        glMaterialfv(GL_FRONT,GL_SPECULAR,mat_specular);
        glMaterialf(GL_FRONT,GL_SHININESS,90.0f);
        glColor3f(0.6f,0.05f,0.05f);
    }
    void setMatteBlack() {
        GLfloat no_shine[]={0.0f,0.0f,0.0f,1.0f};
        glMaterialfv(GL_FRONT,GL_SPECULAR,no_shine);
        glColor3f(0.1f,0.1f,0.1f);
    }
    void setRedLight() {
        GLfloat emission[]={0.4f,0.0f,0.0f,1.0f}; // توهج خفيف
        glMaterialfv(GL_FRONT,GL_EMISSION,emission);
        glColor3f(0.8f,0.0f,0.0f);
    }
    void setGlass() {
        GLfloat mat_specular[]={0.9f,0.9f,0.9f,1.0f};
        glMaterialfv(GL_FRONT,GL_SPECULAR,mat_specular);
        glMaterialf(GL_FRONT,GL_SHININESS,100.0f);
        glColor3f(0.1f,0.1f,0.15f); // زجاج داكن جداً
        GLfloat no_emit[]={0.0f,0.0f,0.0f,1.0f};
        glMaterialfv(GL_FRONT,GL_EMISSION,no_emit);
    }
}

void RearEnd::drawBackDoor() {
    // 1. جسم الباب الخلفي
    RearMat::setBodyPaint();
    glPushMatrix();
    glTranslatef(0.0f,1.8f,-4.5f);
    glScalef(4.4f,1.8f,0.1f);
    glutSolidCube(1.0);
    glPopMatrix();

    // 2. المفصلات الجانبية (G-Class Hinges) - علامة مميزة على اليمين
    RearMat::setMatteBlack();
    float hingeY[]={2.5f,1.2f};
    for(int i=0; i<2; i++){
        glPushMatrix();
        glTranslatef(2.25f,hingeY[i],-4.55f); // على الحافة اليمنى
        glScalef(0.15f,0.25f,0.15f);
        glutSolidCube(1.0);
        glPopMatrix();
    }
}

void RearEnd::drawSpareWheel() {
    // في الـ G-Class، العجلة مغطاة بغطاء صلب (Hard Cover)

    glPushMatrix();
    glTranslatef(0.0f,2.1f,-4.6f); // موقع التثبيت

    // 1. الحلقة الكروم الخارجية (Chrome Ring)
    RearMat::setChrome();
    glPushMatrix();
    // تدوير لرسم الأسطوانة باتجاه الخلف
    glRotatef(180,1,0,0);

    GLUquadric* q=gluNewQuadric();
    // حلقة بعرض الإطار
    gluCylinder(q,1.05,1.05,0.4,40,1);

    // حافة الحلقة الخلفية
    gluDisk(q,1.0,1.05,40,1);
    glPopMatrix();

    // 2. وجه الغطاء (Body Colored Face)
    RearMat::setBodyPaint();
    glPushMatrix();
    glTranslatef(0.0f,0.0f,-0.05f); // يغطي الوجه الخلفي
    glRotatef(180,1,0,0);
    gluDisk(q,0.0,1.05,40,1);
    glPopMatrix();

    // 3. النجمة والشعار في الوسط (Black Center & Star)
    // القرص الأسود
    RearMat::setMatteBlack();
    glPushMatrix();
    glTranslatef(0.0f,0.0f,-0.06f); // بارز قليلاً عن الغطاء
    glRotatef(180,1,0,0);
    gluDisk(q,0.0,0.4,30,1);
    glPopMatrix();

    // النجمة الكروم
    RearMat::setChrome();
    glPushMatrix();
    glTranslatef(0.0f,0.0f,-0.07f);
    glutSolidTorus(0.02,0.35,10,30); // الحلقة المحيطة بالنجمة

    // رسم النجمة الثلاثية
    for(int i=0; i<3; i++){
        glPushMatrix();
        glRotatef(90+(i*120),0,0,1);
        glTranslatef(0.0f,0.15f,0.0f);
        glScalef(0.03f,0.35f,0.02f);
        glutSolidCube(1.0);
        glPopMatrix();
    }
    glPopMatrix();

    gluDeleteQuadric(q);
    glPopMatrix();
}

void RearEnd::drawTailLights() {
    // المصابيح منخفضة أفقية

    float lightX[]={1.6f,-1.6f};
    for(int i=0; i<2; i++){
        glPushMatrix();
        glTranslatef(lightX[i],1.1f,-4.52f);

        // 1. الإطار الأسود (Housing)
        RearMat::setMatteBlack();
        glPushMatrix();
        glScalef(0.9f,0.4f,0.15f);
        glutSolidCube(1.0);
        glPopMatrix();

        // 2. العدسة الحمراء (Red Lens)
        RearMat::setRedLight();
        glPushMatrix();
        glTranslatef(0.0f,0.05f,-0.05f); // للأعلى قليلاً
        glScalef(0.8f,0.25f,0.05f);
        glutSolidCube(1.0);
        glPopMatrix();

        // 3. ضوء الرجوع للخلف الأبيض (Reverse Light)
        GLfloat white_emit[]={0.8f,0.8f,0.8f,1.0f};
        glMaterialfv(GL_FRONT,GL_EMISSION,white_emit);
        glColor3f(1.0f,1.0f,1.0f);

        glPushMatrix();
        glTranslatef(0.0f,-0.12f,-0.05f); // شريط رفيع أسفل الأحمر
        glScalef(0.8f,0.05f,0.05f);
        glutSolidCube(1.0);
        glPopMatrix();

        // Reset Emission
        GLfloat no_emit[]={0.0f,0.0f,0.0f,1.0f};
        glMaterialfv(GL_FRONT,GL_EMISSION,no_emit);

        glPopMatrix();
    }
}

void RearEnd::drawRearBumper() {
    glPushMatrix();

    // الجسم الرئيسي للصدام
    RearMat::setMatteBlack(); // أو لون السيارة حسب الموديل، الأسود أكثر شيوعاً في الصدامات الخلفية
    glPushMatrix();
    glTranslatef(0.0f,0.6f,-4.65f);
    glScalef(4.7f,0.5f,0.5f);
    glutSolidCube(1.0);
    glPopMatrix();

    // عواكس حمراء صغيرة (Reflectors) على جانبي الصدام
    RearMat::setRedLight();
    float refX[]={1.8f,-1.8f};
    for(int i=0; i<2; i++){
        glPushMatrix();
        glTranslatef(refX[i],0.6f,-4.91f); // أقصى الخلف
        glScalef(0.4f,0.08f,0.02f);
        glutSolidCube(1.0);
        glPopMatrix();
    }

    glPopMatrix();
}

void RearEnd::drawRearWindow() {
    // الزجاج الخلفي
    RearMat::setGlass();

    glPushMatrix();
    glTranslatef(0.0f,3.2f,-4.52f);
    glScalef(3.6f,1.1f,0.05f);
    glutSolidCube(1.0);
    glPopMatrix();

    // ممسحة الزجاج الخلفي (Rear Wiper)
    RearMat::setMatteBlack();
    glPushMatrix();
    glTranslatef(0.0f,3.6f,-4.55f); // مثبتة من الأعلى

    // الذراع
    glPushMatrix();
    glRotatef(-10,0,0,1); // مائلة قليلاً
    glScalef(0.05f,0.6f,0.05f);
    glutSolidCube(1.0);
    glPopMatrix();

    glPopMatrix();
}