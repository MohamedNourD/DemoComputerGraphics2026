#include <windows.h>
#include "FrontEnd.h"
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/freeglut.h>
#include <math.h>
#include<cmath>
// --- دوال مساعدة للخامات (مكررة لضمان عمل الملف بشكل مستقل) ---
namespace FrontMat{
    void setChrome() {
        GLfloat mat_specular[]={0.9f,0.9f,0.9f,1.0f};
        glMaterialfv(GL_FRONT,GL_SPECULAR,mat_specular);
        glMaterialf(GL_FRONT,GL_SHININESS,120.0f);
        glColor3f(0.85f,0.85f,0.9f);
    }
    void setMatteBlack() {
        GLfloat no_shine[]={0.0f,0.0f,0.0f,1.0f};
        glMaterialfv(GL_FRONT,GL_SPECULAR,no_shine);
        glColor3f(0.05f,0.05f,0.05f);
    }
    void setPaintRed() {
        GLfloat mat_specular[]={0.8f,0.6f,0.6f,1.0f};
        glMaterialfv(GL_FRONT,GL_SPECULAR,mat_specular);
        glMaterialf(GL_FRONT,GL_SHININESS,90.0f);
        glColor3f(0.6f,0.05f,0.05f);
    }
    void setEmissiveWhite() {
        GLfloat emission[]={1.0f,1.0f,1.0f,1.0f};
        glMaterialfv(GL_FRONT,GL_EMISSION,emission);
        glColor3f(1.0f,1.0f,1.0f);
    }
    void resetEmission() {
        GLfloat no_emission[]={0.0f,0.0f,0.0f,1.0f};
        glMaterialfv(GL_FRONT,GL_EMISSION,no_emission);
    }
}

void FrontEnd::drawGrille() {
    glPushMatrix();

    // --- 1. غطاء المحرك (Bonnet) ---
    FrontMat::setPaintRed();

    // القبة الوسطى (Power Dome)
    glPushMatrix();
    glTranslatef(0.0f,2.85f,2.8f);
    glScalef(2.1f,0.35f,3.7f);
    glutSolidCube(1.0);
    glPopMatrix();

    // الجوانب
    glPushMatrix();
    glTranslatef(1.55f,2.7f,2.8f);
    glScalef(1.3f,0.25f,3.7f);
    glutSolidCube(1.0);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-1.55f,2.7f,2.8f);
    glScalef(1.3f,0.25f,3.7f);
    glutSolidCube(1.0);
    glPopMatrix();

    // --- NEW: إشارات الانعطاف العلوية (The G-Class Indicators) ---
    // هذه العلامة الفارقة للسيارة!
    float indicatorX[]={1.8f,-1.8f};
    for(int i=0; i<2; i++){
        glPushMatrix();
        glTranslatef(indicatorX[i],3.0f,3.8f); // فوق الرفرف الأمامي

        // القاعدة السوداء
        FrontMat::setMatteBlack();
        glPushMatrix();
        glScalef(0.3f,0.1f,0.4f);
        glutSolidCube(1.0);
        glPopMatrix();

        // العدسة البرتقالية
        GLfloat orange[]={1.0f,0.5f,0.0f,1.0f};
        glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,orange);
        glPushMatrix();
        glTranslatef(0.0f,0.08f,0.0f);
        glScalef(0.25f,0.08f,0.35f);
        glutSolidCube(1.0);
        glPopMatrix();
        glPopMatrix();
    }

    // --- 2. الشبك الأمامي (Panamericana Grille) ---

    // الإطار الأسود الخلفي للشبك
    FrontMat::setMatteBlack();
    glPushMatrix();
    glTranslatef(0.0f,2.05f,4.5f);
    glScalef(2.6f,1.1f,0.1f);
    glutSolidCube(1.0);
    glPopMatrix();

    // القضبان العمودية (Vertical Slats) - AMG Style
    FrontMat::setChrome();
    for(float x=-1.1f; x<=1.1f; x+=0.18f){
        // نترك مسافة في الوسط للشعار
        if(abs(x)<0.3f) continue;

        glPushMatrix();
        glTranslatef(x,2.05f,4.55f); // بارز قليلاً للأمام
        glScalef(0.04f,0.95f,0.05f); // قضبان عمودية رفيعة
        glutSolidCube(1.0);
        glPopMatrix();
    }

    // --- 3. شعار مرسيدس (The Star) ---
    glPushMatrix();
    glTranslatef(0.0f,2.05f,4.6f);

    // الحلقة الخارجية
    glutSolidTorus(0.03,0.35,10,30);

    // النجمة الثلاثية (رسم مبسط باستخدام أسطوانات مائلة)
    for(int i=0; i<3; i++){
        glPushMatrix();
        glRotatef(90+(i*120),0,0,1);
        glTranslatef(0.0f,0.15f,0.0f);
        glScalef(0.04f,0.35f,0.02f);
        glutSolidCube(1.0);
        glPopMatrix();
    }
    glPopMatrix();

    glPopMatrix();
}

void FrontEnd::drawHeadlights() {
    // المصابيح في G-Class مربعة من الخارج، دائرية من الداخل
    float lightX[]={1.9f,-1.9f};

    for(int i=0; i<2; i++){
        glPushMatrix();
        glTranslatef(lightX[i],2.05f,4.5f);

        // 1. بيت المصباح (Housing) - صندوقي بلون السيارة
        FrontMat::setPaintRed();
        glPushMatrix();
        glScalef(1.0f,1.0f,0.4f);
        glutSolidCube(1.0);
        glPopMatrix();

        // 2. الخلفية السوداء داخل المصباح
        FrontMat::setMatteBlack();
        glPushMatrix();
        glTranslatef(0.0f,0.0f,0.21f); // الوجه الأمامي
        glScalef(0.8f,0.8f,0.05f);
        glutSolidCube(1.0);
        glPopMatrix();

        // 3. حلقة LED النهارية (Halo Ring) - مضيئة
        glPushMatrix();
        glTranslatef(0.0f,0.0f,0.23f);
        FrontMat::setEmissiveWhite(); // تفعيل الإضاءة الذاتية
        glutSolidTorus(0.04,0.3,20,30); // حلقة ناعمة
        FrontMat::resetEmission(); // إيقاف الإضاءة الذاتية
        glPopMatrix();

        // 4. العدسة الرئيسية (Main Beam Lens)
        glPushMatrix();
        glTranslatef(0.0f,0.0f,0.22f);
        // زجاجي
        glColor4f(0.9f,0.9f,1.0f,0.6f);
        glutSolidSphere(0.15,20,20);
        glPopMatrix();

        glPopMatrix();
    }
}

void FrontEnd::drawBumper() {
    glPushMatrix();

    // 1. الجسم الرئيسي للصدام (Main Bar)
    FrontMat::setPaintRed();
    glPushMatrix();
    glTranslatef(0.0f,1.0f,4.7f);
    glScalef(4.8f,0.9f,0.6f); // أعرض قليلاً ليغطي العجلات
    glutSolidCube(1.0);
    glPopMatrix();

    // 2. فتحات التهوية السوداء الكبيرة (AMG Intakes)
    FrontMat::setMatteBlack();

    // فتحة يمنى
    glPushMatrix();
    glTranslatef(1.6f,1.0f,4.75f);
    glScalef(1.2f,0.5f,0.6f); // فتحة عريضة
    glutSolidCube(1.0); // هنا يمكن استخدام تكسشر شبك لو توفر، لكن المكعب الأسود يفي بالغرض
    glPopMatrix();

    // فتحة يسرى
    glPushMatrix();
    glTranslatef(-1.6f,1.0f,4.75f);
    glScalef(1.2f,0.5f,0.6f);
    glutSolidCube(1.0);
    glPopMatrix();

    // فتحة وسطى (رفيعة وطويلة)
    glPushMatrix();
    glTranslatef(0.0f,0.8f,4.75f);
    glScalef(1.5f,0.25f,0.6f);
    glutSolidCube(1.0);
    glPopMatrix();

    // 3. لوح الحماية السفلي (Skid Plate) - كروم
    FrontMat::setChrome();
    glPushMatrix();
    glTranslatef(0.0f,0.6f,4.8f);
    glScalef(1.8f,0.15f,0.2f);
    glutSolidCube(1.0);
    glPopMatrix();

    glPopMatrix();
}