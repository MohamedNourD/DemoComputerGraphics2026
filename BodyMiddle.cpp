#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/freeglut.h>
#include "BodyMiddle.h"

// دوال مساعدة لضبط الخامات بسرعة داخل الـ Fixed Pipeline
namespace Materials{
    void setMatteBlack() {
        GLfloat mat_ambient[]={0.05f,0.05f,0.05f,1.0f};
        GLfloat mat_diffuse[]={0.1f,0.1f,0.1f,1.0f};
        GLfloat mat_specular[]={0.1f,0.1f,0.1f,1.0f}; // لمعان منخفض جداً
        GLfloat shine=10.0f;
        glMaterialfv(GL_FRONT,GL_AMBIENT,mat_ambient);
        glMaterialfv(GL_FRONT,GL_DIFFUSE,mat_diffuse);
        glMaterialfv(GL_FRONT,GL_SPECULAR,mat_specular);
        glMaterialf(GL_FRONT,GL_SHININESS,shine);
        glColor3f(0.1f,0.1f,0.1f); // Fallback if lighting off
    }

    void setChrome() {
        GLfloat mat_ambient[]={0.25f,0.25f,0.25f,1.0f};
        GLfloat mat_diffuse[]={0.7f,0.7f,0.7f,1.0f};
        GLfloat mat_specular[]={0.9f,0.9f,0.9f,1.0f}; // لمعان عالي
        GLfloat shine=120.0f; // درجة لمعان حادة
        glMaterialfv(GL_FRONT,GL_AMBIENT,mat_ambient);
        glMaterialfv(GL_FRONT,GL_DIFFUSE,mat_diffuse);
        glMaterialfv(GL_FRONT,GL_SPECULAR,mat_specular);
        glMaterialf(GL_FRONT,GL_SHININESS,shine);
        glColor3f(0.8f,0.8f,0.8f);
    }

    void setCarPaintRed() {
        // أحمر معدني داكن (Metallic Red)
        GLfloat mat_ambient[]={0.2f,0.0f,0.0f,1.0f};
        GLfloat mat_diffuse[]={0.6f,0.05f,0.05f,1.0f};
        GLfloat mat_specular[]={0.8f,0.6f,0.6f,1.0f}; // انعكاس أبيض محمر
        GLfloat shine=90.0f;
        glMaterialfv(GL_FRONT,GL_AMBIENT,mat_ambient);
        glMaterialfv(GL_FRONT,GL_DIFFUSE,mat_diffuse);
        glMaterialfv(GL_FRONT,GL_SPECULAR,mat_specular);
        glMaterialf(GL_FRONT,GL_SHININESS,shine);
        glColor3f(0.6f,0.05f,0.05f);
    }
}

void BodyMiddle::drawDetailedDoors() {
    // 1. الشريط الجانبي الأسود (AMG Protective Strip)
    // تم تقسيمه لقطعتين لواقعية أكثر (باب أمامي وباب خلفي)
    Materials::setMatteBlack();

    float stripZ[]={1.5f,-1.5f}; // مواقع تقريبية لمنتصف الأبواب
    float stripLen[]={2.8f,2.6f}; // أطوال الشرائط

    for(int side=-1; side<=1; side+=2){ // يمين ويسار
        for(int i=0; i<2; i++){
            glPushMatrix();
            // X: نبرزها قليلاً عن الجسم (2.22)
            // Y: ارتفاع الشريط المميز للـ G-Class
            glTranslatef(side*2.22f,2.2f,stripZ[i]);
            glScalef(0.05f,0.12f,stripLen[i]);
            glutSolidCube(1.0);
            glPopMatrix();
        }
    }

    // 2. فواصل الأبواب (Door Gaps) - خطوط رفيعة جداً للظلال
    glColor3f(0.0f,0.0f,0.0f);
    float doorGapsZ[]={0.0f,-2.9f}; // الفاصل بين البابين، ونهاية الباب الخلفي
    for(int i=0; i<2; i++){
        glPushMatrix(); glTranslatef(2.21f,2.0f,doorGapsZ[i]); glScalef(0.01f,3.5f,0.02f); glutSolidCube(1.0); glPopMatrix();
        glPushMatrix(); glTranslatef(-2.21f,2.0f,doorGapsZ[i]); glScalef(0.01f,3.5f,0.02f); glutSolidCube(1.0); glPopMatrix();
    }

    // 3. مقابض الأبواب (Handles)
    // مقابض الـ G-Class صلبة وبارزة
    float handlePos[]={1.2f,-1.8f}; // مواقع المقابض
    for(int side=-1; side<=1; side+=2){
        for(int i=0; i<2; i++){
            glPushMatrix();
            glTranslatef(side*2.25f,2.3f,handlePos[i]);

            // جسم المقبض (أسود)
            Materials::setMatteBlack();
            glPushMatrix();
            glScalef(0.15f,0.1f,0.5f);
            glutSolidCube(1.0);
            glPopMatrix();

            // الزر الضاغط (كروم) - تفصيل صغير ومهم
            Materials::setChrome();
            glTranslatef(side*0.08f,0.0f,0.15f); // موقع الزر في المقبض
            glutSolidSphere(0.04,8,8);

            glPopMatrix();
        }
    }
}

void BodyMiddle::drawSideSteps() {
    // العتبات الجانبية في AMG عبارة عن لوح ستانلس ستيل مع نتوءات مطاطية

    for(int side=-1; side<=1; side+=2){
        glPushMatrix();

        // 1. اللوح المعدني الأساسي (Stainless Steel Base)
        Materials::setChrome();
        glTranslatef(side*2.45f,0.7f,-0.5f); // الموقع العام

        glPushMatrix();
        glScalef(0.5f,0.05f,6.0f); // لوح طويل
        glutSolidCube(1.0);
        glPopMatrix();

        // 2. النتوءات المطاطية المانعة للانزلاق (Rubber Studs)
        Materials::setMatteBlack();
        for(float z=-2.8f; z<=2.8f; z+=0.3f){
            glPushMatrix();
            glTranslatef(0.0f,0.03f,z); // فوق اللوح قليلاً
            glScalef(0.3f,0.02f,0.15f); // نتوءات مستطيلة
            glutSolidCube(1.0);
            glPopMatrix();
        }

        glPopMatrix();
    }
}

void BodyMiddle::drawMirrors() {
    // مرايا G-Class AMG مربعة الشكل مع حواف ناعمة

    for(int side=-1; side<=1; side+=2){
        glPushMatrix();
        // الموقع: عند زاوية النافذة الأمامية
        glTranslatef(side*2.3f,2.9f,1.8f);

        // تدوير المرآة لتواجه الخلف قليلاً (أكثر واقعية)
        glRotatef(side*-10.0f,0,1,0);

        // 1. حامل المرآة (The Neck)
        Materials::setMatteBlack();
        glPushMatrix();
        glTranslatef(side*-0.1f,-0.2f,0.0f);
        glRotatef(side*30.0f,0,0,1); // زاوية الحامل
        glScalef(0.1f,0.4f,0.1f);
        glutSolidCube(1.0);
        glPopMatrix();

        // 2. بيت المرآة (Housing) - بلون السيارة
        Materials::setCarPaintRed();
        glPushMatrix();
        glScalef(0.3f,0.4f,0.6f); // شكل صندوقي
        glutSolidCube(1.0);
        glPopMatrix();

        // 3. زجاج المرآة (Mirror Glass) - عاكس وداكن
        glPushMatrix();
        // تحريك الزجاج للوجه الخلفي للمرآة
        glTranslatef(side*-0.16f,0.0f,0.0f);

        GLfloat mat_glass[]={0.8f,0.9f,1.0f,1.0f}; // زجاج مزرق قليلاً
        glMaterialfv(GL_FRONT,GL_SPECULAR,mat_glass);
        glColor3f(0.2f,0.2f,0.3f); // لون الزجاج

        glScalef(0.05f,0.35f,0.55f);
        glutSolidCube(1.0);
        glPopMatrix();

        // 4. إشارة الانعطاف (Turn Signal) - شريط رفيع على الغطاء
        glPushMatrix();
        glTranslatef(side*0.16f,0.0f,0.0f); // الوجه الأمامي

        // خامة مضيئة قليلاً (Emissive look simulation)
        GLfloat mat_emission[]={0.8f,0.4f,0.0f,1.0f};
        glMaterialfv(GL_FRONT,GL_EMISSION,mat_emission);
        glColor3f(1.0f,0.5f,0.0f); // برتقالي

        glScalef(0.02f,0.05f,0.4f); // شريط رفيع
        glutSolidCube(1.0);

        // إعادة ضبط Emission لتجنب التأثير على باقي المجسمات
        GLfloat no_emission[]={0.0f,0.0f,0.0f,1.0f};
        glMaterialfv(GL_FRONT,GL_EMISSION,no_emission);
        glPopMatrix();

        glPopMatrix();
    }
}