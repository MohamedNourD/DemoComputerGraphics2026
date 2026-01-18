#include "Door.h"
#include "Material.h" 
#include <GL/freeglut.h>
#include <cmath>

// إزالة الاعتماد على المكتبات الحديثة لضمان التوافق
// نستخدم if-checks بسيطة بدلاً من std::clamp

Door::Door(float _x,float _z,float _angle,CollisionManager* colMgr)
    : Interactable(_x,_z,12.0f,"Open Gate"),
    angle(_angle),
    width(12.0f),
    height(24.0f), // الارتفاع الكامل للسقف
    state(CLOSED),openFactor(0.0f)
{
    // تسجيل تصادم الباب
    myCollider=colMgr->addDoorCollider(_x,_z,4.0f);
}

Door::~Door() {}

void Door::onInteract() {
    if(state==CLOSED||state==CLOSING){
        state=OPENING;
        message="Close Gate";
        myCollider->active=false;
    } else{
        state=CLOSING;
        message="Open Gate";
        myCollider->active=true;
    }
}

// دالة مساعدة لرسم لوح الباب
void drawDoorPanel(float w,float h) {
    // 1. الإطار المعدني الهيكلي
    Material::apply(MAT_METAL_STRUCTURAL);
    glColor3f(0.3f,0.3f,0.35f); // لون احتياطي في حال فشل المادة

    // القوائم
    glPushMatrix(); glTranslatef(-w/2.0f+0.15f,h/2.0f,0.0f); glScalef(0.3f,h,0.2f); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(w/2.0f-0.15f,h/2.0f,0.0f); glScalef(0.3f,h,0.2f); glutSolidCube(1.0f); glPopMatrix();

    // العوارض
    glPushMatrix(); glTranslatef(0.0f,0.2f,0.0f); glScalef(w,0.4f,0.25f); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f,h/2.0f,0.0f); glScalef(w,0.3f,0.2f); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f,h-0.2f,0.0f); glScalef(w,0.4f,0.25f); glutSolidCube(1.0f); glPopMatrix();

    // 2. الزجاج (Glass)
    // تفعيل الشفافية
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE); // إيقاف الكتابة في العمق للزجاج

    Material::apply(MAT_ROTUNDA_GLASS);
    // 🔥 إجبار اللون الأزرق الفاتح الشفاف 🔥
    glColor4f(0.6f,0.8f,1.0f,0.4f);

    // اللوح السفلي
    glPushMatrix(); glTranslatef(0.0f,h/4.0f+0.1f,0.0f); glScalef(w-0.6f,h/2.0f-0.8f,0.1f); glutSolidCube(1.0f); glPopMatrix();
    // اللوح العلوي
    glPushMatrix(); glTranslatef(0.0f,h*0.75f-0.1f,0.0f); glScalef(w-0.6f,h/2.0f-0.8f,0.1f); glutSolidCube(1.0f); glPopMatrix();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    // 3. المقبض
    Material::apply(MAT_METAL);
    glColor3f(0.9f,0.9f,0.9f); // لون فضي
    glPushMatrix();
    glTranslatef(w/2.0f-0.8f,h/2.0f,0.15f);
    glScalef(0.1f,h*0.4f,0.1f);
    glutSolidCube(1.0f);
    glPopMatrix();
}

void Door::draw() {
    // ----------------------------------------------------
    // 🔥 إصلاح مشكلة السواد: تعطيل التكستشر والإضاءة المشوشة 🔥
    // ----------------------------------------------------
    glPushAttrib(GL_ALL_ATTRIB_BITS); // حفظ الإعدادات الحالية
    glDisable(GL_TEXTURE_2D);         // تعطيل أي صور مفعلة سابقاً (أهم سطر)
    glEnable(GL_LIGHTING);            // التأكد من وجود إضاءة
    glEnable(GL_NORMALIZE);           // تصحيح تفاعل الضوء مع التحجيم

    // منطق الحركة
    float speed=0.025f;
    if(state==OPENING) openFactor+=speed;
    else if(state==CLOSING) openFactor-=speed;

    // Clamp manual implementation
    if(openFactor>1.0f){ openFactor=1.0f; if(state==OPENING) state=OPEN; }
    if(openFactor<0.0f){ openFactor=0.0f; if(state==CLOSING) state=CLOSED; }

    // تنعيم الحركة
    float smoothFactor=openFactor*openFactor*(3.0f-2.0f*openFactor);
    float slideDist=smoothFactor*(width*0.48f);

    glPushMatrix();
    glTranslatef(x,0.0f,z);
    glRotatef(angle,0.0f,1.0f,0.0f);

    // --- رسم الإطار العلوي الثابت (Bulkhead) ---
    Material::apply(MAT_DARK_ACCENT);
    glColor3f(0.2f,0.2f,0.25f); // رمادي مزرق غامق

    glPushMatrix();
    glTranslatef(0.0f,height-0.5f,0.0f);
    glScalef(width+1.0f,1.0f,0.8f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // --- الضلفة اليسرى ---
    glPushMatrix();
    glTranslatef(-(width/4.0f)-slideDist,0.0f,0.0f);
    glScalef(-1.0f,1.0f,1.0f);
    drawDoorPanel(width/2.0f,height-1.0f);
    glPopMatrix();

    // --- الضلفة اليمنى ---
    glPushMatrix();
    glTranslatef((width/4.0f)+slideDist,0.0f,0.0f);
    drawDoorPanel(width/2.0f,height-1.0f);
    glPopMatrix();

    glPopMatrix();

    // استعادة الإعدادات الأصلية (لمنع التأثير على باقي المشهد)
    glPopAttrib();
}