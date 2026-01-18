#include "OutdoorShowcase.h"
#include <cmath>
#include <iostream>
#include "stb_image.h"

// دالة حماية الحالة (لمنع اللون الأبيض)
static void ResetState() {
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    GLfloat noEmit[]={0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,noEmit);
    glColor4f(1.0f,1.0f,1.0f,1.0f);
}

OutdoorShowcase::OutdoorShowcase() {
    texID1=0;
    texID2=0;
}

OutdoorShowcase::~OutdoorShowcase() {
    if(texID1) glDeleteTextures(1,&texID1);
    if(texID2) glDeleteTextures(1,&texID2);
}

void OutdoorShowcase::loadBillboardsTextures(const std::string& path1,const std::string& path2) {
    texID1=loadSingleTexture(path1);
    texID2=loadSingleTexture(path2);
}

GLuint OutdoorShowcase::loadSingleTexture(const std::string& filename) {
    GLuint textureID=0;
    glGenTextures(1,&textureID);
    int w,h,nr;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data=stbi_load(filename.c_str(),&w,&h,&nr,0);
    if(data){
        GLenum fmt=(nr==4)?GL_RGBA:GL_RGB;
        glBindTexture(GL_TEXTURE_2D,textureID);
        glTexImage2D(GL_TEXTURE_2D,0,fmt,w,h,0,fmt,GL_UNSIGNED_BYTE,data);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
        stbi_image_free(data);
    } else{
        unsigned char white[]={255,255,255};
        glBindTexture(GL_TEXTURE_2D,textureID);
        glTexImage2D(GL_TEXTURE_2D,0,GL_RGB,1,1,0,GL_RGB,GL_UNSIGNED_BYTE,white);
    }
    return textureID;
}

void OutdoorShowcase::update() {
}

void OutdoorShowcase::draw() {
    ResetState();
    // المنصة الأولى
    drawModernMediaStand(25.0f,60.0f,150.0f,1);
    // المنصة الثانية
    drawModernMediaStand(-25.0f,60.0f,210.0f,2);
    ResetState();
}

// ================================================================================
// التعديلات الرئيسية تمت في هذه الدالة
// ================================================================================
void OutdoorShowcase::drawModernMediaStand(float x,float z,float angle,int texIndex) {
    glPushMatrix();
    glTranslatef(x,0.0f,z);
    glRotatef(angle,0.0f,1.0f,0.0f);

    // 1. القاعدة (Dark Glossy Base) - جعلناها أعرض قليلاً لدعم الشاشة الأكبر
    setMatDarkGlossy();
    glPushMatrix();
    glTranslatef(0.0f,0.1f,0.0f); // رفع القاعدة قليلاً عن الأرض
    glScalef(3.0f,0.2f,1.5f);     // قاعدة أعرض وأعمق
    glutSolidCube(1.0f);
    glPopMatrix();

    // 2. الحامل السفلي (The Bottom Support)
    // تم تغيير التصميم من عمود طويل خلفي إلى حامل قصير وعريض تحت الشاشة
    glPushMatrix();
    glTranslatef(0.0f,0.6f,0.0f); // موقعه فوق القاعدة مباشرة
    glScalef(2.0f,0.8f,0.4f);     // قصير وعريض ليدعم الشاشة من الأسفل
    glutSolidCube(1.0f);
    glPopMatrix();

    // 3. الشاشة (The Screen Panel)
    // ✅ التعديل الأول: زيادة حجم الشاشة
    float screenW=9.0f;  // كانت 6.0
    float screenH=5.0f;  // كانت 3.5
    float thickness=0.25f; // سمك الإطار

    glPushMatrix();
    // حساب موقع مركز الشاشة: ارتفاع القاعدة + ارتفاع الحامل + نصف ارتفاع الشاشة
    // نضعها بحيث تستند تماماً على الحامل السفلي
    glTranslatef(0.0f,1.0f+(screenH/2.0f),0.0f);

    // ميلان خفيف للشاشة نفسها للأناقة
    glRotatef(-5.0f,1.0f,0.0f,0.0f);

    // الإطار الأسود حول الشاشة (Bezel)
    glColor3f(0.1f,0.1f,0.1f);
    glPushMatrix();
    glScalef(screenW+0.3f,screenH+0.3f,thickness);
    glutSolidCube(1.0f);
    glPopMatrix();

    // === رسم الصور (مزدوجة الجوانب) ===
    setMatScreen();
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D,(texIndex==1?texID1:texID2));
    glColor3f(1.0f,1.0f,1.0f);

    // حساب الإزاحة عن المركز (نصف السمك + مسافة بسيطة جداً)
    float zOffset=thickness/2.0f+0.01f;

    // ✅ الوجه الأمامي (Front Face)
    glBegin(GL_QUADS);
    glNormal3f(0.0f,0.0f,1.0f);
    glTexCoord2f(0.0f,0.0f); glVertex3f(-screenW/2,-screenH/2,zOffset);
    glTexCoord2f(1.0f,0.0f); glVertex3f(screenW/2,-screenH/2,zOffset);
    glTexCoord2f(1.0f,1.0f); glVertex3f(screenW/2,screenH/2,zOffset);
    glTexCoord2f(0.0f,1.0f); glVertex3f(-screenW/2,screenH/2,zOffset);
    glEnd();

    // ✅ التعديل الثالث: الوجه الخلفي (Back Face)
    glBegin(GL_QUADS);
    glNormal3f(0.0f,0.0f,-1.0f); // المتجه العمودي يشير للخلف
    // لاحظ عكس إحداثيات التكستشر الأفقية (1.0 بدلاً من 0.0) لمنع الصورة من الظهور معكوسة
    glTexCoord2f(1.0f,0.0f); glVertex3f(-screenW/2,-screenH/2,-zOffset);
    glTexCoord2f(0.0f,0.0f); glVertex3f(screenW/2,-screenH/2,-zOffset);
    glTexCoord2f(0.0f,1.0f); glVertex3f(screenW/2,screenH/2,-zOffset);
    glTexCoord2f(1.0f,1.0f); glVertex3f(-screenW/2,screenH/2,-zOffset);
    glEnd();

    glDisable(GL_TEXTURE_2D);
    glPopMatrix(); // نهاية الشاشة

    glPopMatrix(); // نهاية المنصة الكاملة

    ResetState();
}

void OutdoorShowcase::setMatDarkGlossy() {
    GLfloat m[]={0.1f,0.1f,0.1f,1.0f};
    GLfloat s[]={1.0f,1.0f,1.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,m);
    glMaterialfv(GL_FRONT,GL_SPECULAR,s);
    glMaterialf(GL_FRONT,GL_SHININESS,100.0f);
}

void OutdoorShowcase::setMatScreen() {
    GLfloat m[]={1.0f,1.0f,1.0f,1.0f};
    GLfloat e[]={0.15f,0.15f,0.15f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,m);
    glMaterialfv(GL_FRONT,GL_EMISSION,e);
}