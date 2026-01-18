#include "Environment.h"
#include <iostream>
#include <vector>
#include "GroundLevels.h"
// 🛑 تعريف مكتبة الصور (مهم جداً أن يكون هنا)
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h" 


Environment::Environment(float worldSize): size(worldSize),skyTexture(0),groundTexture(0) {}

Environment::~Environment() {
    if(skyTexture) glDeleteTextures(1,&skyTexture);
    if(groundTexture) glDeleteTextures(1,&groundTexture);
}

// دالة تحميل الصور وتحويلها لنسيج OpenGL
// في ملف Environment.cpp

GLuint Environment::loadTexture(const char* filename) {
    GLuint textureID;
    glGenTextures(1,&textureID);

    int width,height,nrChannels;
    // قلب الصورة عمودياً
    stbi_set_flip_vertically_on_load(true);

    unsigned char* data=stbi_load(filename,&width,&height,&nrChannels,0);

    if(data){
        GLenum format=(nrChannels==4)?GL_RGBA:GL_RGB;

        glBindTexture(GL_TEXTURE_2D,textureID);
        glTexImage2D(GL_TEXTURE_2D,0,format,width,height,0,format,GL_UNSIGNED_BYTE,data);

        // إعدادات التكرار والفلترة
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);

        // ✅ الإصلاح هنا: استبدلنا glGenerateMipmap بـ gluBuild2DMipmaps
        // هذه الدالة تعمل دائماً مع FreeGLUT وبدون مشاكل تعريف
        gluBuild2DMipmaps(GL_TEXTURE_2D,format,width,height,format,GL_UNSIGNED_BYTE,data);

        stbi_image_free(data);
        std::cout<<"Texture Loaded Successfully: "<<filename<<std::endl;
    } else{
        std::cout<<"Failed to load texture: "<<filename<<std::endl;
        // تحميل لون احتياطي في حال الفشل
        stbi_image_free(data);
    }
    return textureID;
}

void Environment::initTextures(const char* skyImageName,const char* groundImageName) {
    if(skyImageName) skyTexture=loadTexture(skyImageName);
    if(groundImageName) groundTexture=loadTexture(groundImageName);
}

void Environment::drawSky(float x,float z) {
    if(!skyTexture) return;

    glPushMatrix();
    glTranslatef(x,0.0f,z); // السماء تتحرك مع اللاعب

    // تعطيل الإضاءة والعمق للسماء
    glDisable(GL_LIGHTING);
    glDepthMask(GL_FALSE);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D,skyTexture);
    glColor3f(1.0f,1.0f,1.0f); // لون أبيض نقي للصورة

    // رسم كرة ضخمة للسماء (النسيج يغطيها من الداخل)
    GLUquadric* quad=gluNewQuadric();
    gluQuadricTexture(quad,GL_TRUE);
    gluQuadricNormals(quad,GLU_SMOOTH);
    gluQuadricOrientation(quad,GLU_INSIDE); // الرسم من الداخل

    glRotatef(90,1,0,0); // تعديل اتجاه الكرة
    gluSphere(quad,size,60,60);

    gluDeleteQuadric(quad);

    glDepthMask(GL_TRUE);
    glEnable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}

void Environment::drawGround(float w,float l) {
    // رسم أرضية إسفلتية كبيرة حول المبنى
    glEnable(GL_TEXTURE_2D);
    if(groundTexture) glBindTexture(GL_TEXTURE_2D,groundTexture);
    else glDisable(GL_TEXTURE_2D); // لون سادة إذا لم توجد صورة

    float bigW=500.0f; // بعيد
    float repeat=40.0f; // خشن بصريًا
    float bigL=500;

    // مادة الأرضية
    GLfloat matAmb[]={0.2f,0.2f,0.2f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,matAmb);
    float y=GroundLevel::BASE-0.1;
    glBegin(GL_QUADS);
    glNormal3f(0,1,0);
    glTexCoord2f(0,0);           glVertex3f(-bigW,y,-bigL);
    glTexCoord2f(0,repeat);      glVertex3f(-bigW,y,bigL);
    glTexCoord2f(repeat,repeat); glVertex3f(bigW,y,bigL);
    glTexCoord2f(repeat,0);      glVertex3f(bigW,y,-bigL);
    glEnd();

    glDisable(GL_TEXTURE_2D);
}