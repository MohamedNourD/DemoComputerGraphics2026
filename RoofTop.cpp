#include <windows.h>
#include "RoofTop.h"
#include <GL/gl.h>
#include <GL/freeglut.h>

// --- دوال الخامات (للتوحيد) ---
namespace RoofMat{
    void setTintedGlass() {
        // زجاج أسود عاكس (VIP Privacy Glass)
        GLfloat mat_specular[]={0.9f,0.9f,0.9f,1.0f};
        glMaterialfv(GL_FRONT,GL_SPECULAR,mat_specular);
        glMaterialf(GL_FRONT,GL_SHININESS,110.0f); // لمعان زجاجي حاد
        glColor3f(0.05f,0.05f,0.1f); // أسود مائل للأزرق الداكن جداً
    }

    void setMatteRubber() {
        GLfloat no_shine[]={0.0f,0.0f,0.0f,1.0f};
        glMaterialfv(GL_FRONT,GL_SPECULAR,no_shine);
        glColor3f(0.05f,0.05f,0.05f);
    }

    void setBodyPaint() {
        // نحتاج لون الجسم لبعض التفاصيل (مثل حواف السقف)
        GLfloat mat_specular[]={0.8f,0.6f,0.6f,1.0f};
        glMaterialfv(GL_FRONT,GL_SPECULAR,mat_specular);
        glMaterialf(GL_FRONT,GL_SHININESS,90.0f);
        glColor3f(0.6f,0.05f,0.05f);
    }
}

void RoofTop::drawWindows() {
    RoofMat::setTintedGlass();

    // 1. الزجاج الأمامي (Windshield)
    // مسطح وشبه عمودي (من سمات G-Class)
    glPushMatrix();
    glTranslatef(0.0f,3.4f,2.15f);
    glScalef(3.7f,1.05f,0.02f);
    glutSolidCube(1.0);
    glPopMatrix();

    // 2. الزجاج الجانبي (Side Windows)
    // ثلاث نوافذ لكل جانب مفصولة بالأعمدة
    float sideZPositions[]={0.8f,-1.2f,-3.2f}; // مواقع النوافذ الثلاث
    float windowWidths[]={1.6f,1.6f,1.4f};     // عرض كل نافذة

    for(int side=-1; side<=1; side+=2){
        float x=(side==1)?2.02f:-2.02f; // بارز قليلاً عن الجسم

        for(int i=0; i<3; i++){
            glPushMatrix();
            glTranslatef(x,3.35f,sideZPositions[i]);
            glScalef(0.02f,0.9f,windowWidths[i]);
            glutSolidCube(1.0);
            glPopMatrix();
        }
    }
}

void RoofTop::drawRoofDetails() {
    // هذه الدالة ترسم التفاصيل العلوية بدلاً من المرايا القديمة

    // --- 1. مساحات الزجاج الأمامي (Windshield Wipers) ---
    // تفصيل صغير يضيف واقعية كبيرة
    RoofMat::setMatteRubber();
    float wiperX[]={0.5f,-0.8f}; // مواقع المساحات

    for(int i=0; i<2; i++){
        glPushMatrix();
        glTranslatef(wiperX[i],2.95f,2.16f); // أسفل الزجاج
        glRotatef(-10,0,0,1); // زاوية الارتكاز

        // ذراع المساحة
        glScalef(1.2f,0.05f,0.05f);
        glutSolidCube(1.0);
        glPopMatrix();
    }

    // --- 2. قنوات تصريف المطر (Rain Gutters) ---
    // الـ G-Class مشهورة بحواف السقف البارزة جداً
    RoofMat::setMatteRubber(); // عادة تكون سوداء أو بلون السيارة

    for(int side=-1; side<=1; side+=2){
        glPushMatrix();
        glTranslatef(side*2.1f,3.95f,-1.0f); // حافة السقف العلوية
        glScalef(0.1f,0.05f,7.5f); // ممتدة على طول السيارة
        glutSolidCube(1.0);
        glPopMatrix();
    }

    // --- 3. فتحة السقف (Sunroof) ---
    // زجاج داكن على السطح
    RoofMat::setTintedGlass();
    glPushMatrix();
    glTranslatef(0.0f,3.96f,0.5f); // أعلى السقف بقليل
    glScalef(2.0f,0.02f,1.2f);
    glutSolidCube(1.0);
    glPopMatrix();
}