#include "EcoWing.h"
#include <GL/freeglut.h>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// =========================================================
// 🌿 MATERIALS & LIGHTING FX (EXTERIOR)
// =========================================================

void resetGLState_Ext() {
    GLfloat noEmit[]={0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,noEmit);
    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);
    glLineWidth(1.0f);
}

void setPathLightMaterial(float intensity) {
    GLfloat r=1.0f*intensity;
    GLfloat g=0.9f*intensity;
    GLfloat b=0.6f*intensity;

    GLfloat emit[]={r,g,b,1.0f};
    glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,emit);

    GLfloat diff[]={0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT_AND_BACK,GL_DIFFUSE,diff);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE);
    glDepthMask(GL_FALSE);
}

void setBotanicalRimMaterial() {
    GLfloat emit[]={0.4f,0.8f,0.5f,1.0f};
    glMaterialfv(GL_FRONT,GL_EMISSION,emit);
    GLfloat d[]={0.2f,0.6f,0.3f,1.0f};
    glMaterialfv(GL_FRONT,GL_DIFFUSE,d);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE);
    glLineWidth(2.5f);
    glDepthMask(GL_FALSE);
}

void setSageMetal(bool rim) { resetGLState_Ext(); GLfloat a[]={0.25f,0.35f,0.30f,1.0f}; GLfloat d[]={0.45f,0.65f,0.55f,1.0f}; GLfloat s[]={0.8f,0.8f,0.8f,1.0f}; glMaterialfv(GL_FRONT,GL_AMBIENT,a); glMaterialfv(GL_FRONT,GL_DIFFUSE,d); glMaterialfv(GL_FRONT,GL_SPECULAR,s); glMaterialf(GL_FRONT,GL_SHININESS,70.0f); }
void setLighterWood() { resetGLState_Ext(); GLfloat a[]={0.4f,0.3f,0.2f,1.0f}; GLfloat d[]={0.8f,0.65f,0.45f,1.0f}; GLfloat s[]={0.3f,0.3f,0.3f,1.0f}; glMaterialfv(GL_FRONT,GL_AMBIENT,a); glMaterialfv(GL_FRONT,GL_DIFFUSE,d); glMaterialfv(GL_FRONT,GL_SPECULAR,s); glMaterialf(GL_FRONT,GL_SHININESS,20.0f); }

// تعديل مادة الزجاج لاستقبال معامل "الكثافة"
void setShowroomGlass(float density) {
    resetGLState_Ext();
    GLfloat alpha=0.15f+density; // الطبقة الداخلية أكثر عتامة قليلاً
    GLfloat tint=density*0.2f;   // الطبقة الداخلية تميل للأخضر قليلاً
    GLfloat a[]={0.6f,0.7f+tint,0.8f,alpha};
    GLfloat d[]={0.6f,0.7f+tint,0.8f,alpha};
    GLfloat s[]={1.0f,1.0f,1.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT,a);
    glMaterialfv(GL_FRONT,GL_DIFFUSE,d);
    glMaterialfv(GL_FRONT,GL_SPECULAR,s);
    glMaterialf(GL_FRONT,GL_SHININESS,128.0f);
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_FALSE);
}

void setCoreLight() { GLfloat e[]={0.9f,0.85f,0.7f,1.0f}; glMaterialfv(GL_FRONT,GL_EMISSION,e); }

static const float ANGLE_DEG=120.0f;
static const float OFFSET_DIST=30.0f;

EcoWing::EcoWing()
    : WingBase(20.0f,52.0f,24.0f,
        (float)sin(ANGLE_DEG* M_PI/180.0)* OFFSET_DIST,
        (float)cos(ANGLE_DEG* M_PI/180.0)* OFFSET_DIST,
        ANGLE_DEG,2)
{
    hasCustomShell=true;
    renderShellOnly=true;
    interior=new EcoWingInterior(width,length,height);
}

EcoWing::~EcoWing() { if(interior) delete interior; }

void EcoWing::setupLighting() {
    GLfloat sunPos[]={50.0f,100.0f,50.0f,0.0f};
    GLfloat sunDiff[]={1.3f,1.3f,1.25f,1.0f};
    GLfloat sunSpec[]={1.0f,1.0f,1.0f,1.0f};
    GLfloat skyAmb[]={0.4f,0.45f,0.55f,1.0f};
    glEnable(GL_LIGHT0); glLightfv(GL_LIGHT0,GL_POSITION,sunPos); glLightfv(GL_LIGHT0,GL_DIFFUSE,sunDiff); glLightfv(GL_LIGHT0,GL_SPECULAR,sunSpec); glLightModelfv(GL_LIGHT_MODEL_AMBIENT,skyAmb);
}

void EcoWing::drawRoofRimGlow(int segmentsX,int segmentsZ,float stepX,float stepZ) {
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    setBotanicalRimMaterial();
    for(int side=0; side<=1; side++){
        int i=(side==0)?0:segmentsX;
        float x=(float)i*stepX;
        glBegin(GL_LINE_STRIP);
        for(int j=0; j<=segmentsZ; j++){
            float z=(float)j*stepZ;
            float yCurve=(float)sin(x/width*M_PI)*1.5f+(float)cos(z/length*M_PI*2.0)*0.5f;
            glVertex3f(x,yCurve+0.05f,z);
        }
        glEnd();
    }
    glLineWidth(1.0f);
    for(int j=0; j<=segmentsZ; j+=5){
        glBegin(GL_LINE_STRIP);
        for(int i=0; i<=segmentsX; i++){
            float x=(float)i*stepX;
            float z=(float)j*stepZ;
            float yCurve=(float)sin(x/width*M_PI)*1.5f+(float)cos(z/length*M_PI*2.0)*0.5f;
            glVertex3f(x,yCurve+0.02f,z);
        }
        glEnd();
    }
    glPopAttrib();
    resetGLState_Ext();
}

void EcoWing::drawLouverRimGlow(float x,float y,float z,float h,float w) {
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    setBotanicalRimMaterial();
    glPushMatrix();
    glTranslatef(x,y,z);
    float rotAngle=(x<width/2.0f)?45.0f:-45.0f;
    glRotatef(rotAngle,0,1,0);
    glBegin(GL_LINE_LOOP);
    glVertex3f(-0.21f,-h/2.0f,-0.76f);
    glVertex3f(0.21f,-h/2.0f,-0.76f);
    glVertex3f(0.21f,h/2.0f,-0.76f);
    glVertex3f(-0.21f,h/2.0f,-0.76f);
    glEnd();
    glPopMatrix();
    glPopAttrib();
    resetGLState_Ext();
}

void EcoWing::drawEntrancePathLights() {
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    float pathStartZ=length+20.0f;
    float pathEndZ=length*0.4f;
    float startWidth=12.0f;
    float endWidth=4.0f;
    int numLights=25;

    for(int i=0; i<numLights; i++){
        float t=(float)i/(float)(numLights-1);
        float currentZ=pathStartZ*(1.0f-t)+pathEndZ*t;
        float currentW=startWidth*(1.0f-t)+endWidth*t;
        float intensity=0.2f+(0.8f*t*t);
        setPathLightMaterial(intensity);

        glPushMatrix();
        glTranslatef(width/2.0f-currentW/2.0f,0.02f,currentZ);
        float stripLen=0.2f+(0.4f*t);
        glScalef(0.15f,1.0f,stripLen);
        glBegin(GL_QUADS); glNormal3f(0,1,0); glVertex3f(-1,0,-1); glVertex3f(-1,0,1); glVertex3f(1,0,1); glVertex3f(1,0,-1); glEnd();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(width/2.0f+currentW/2.0f,0.02f,currentZ);
        glScalef(0.15f,1.0f,stripLen);
        glBegin(GL_QUADS); glNormal3f(0,1,0); glVertex3f(-1,0,-1); glVertex3f(-1,0,1); glVertex3f(1,0,1); glVertex3f(1,0,-1); glEnd();
        glPopMatrix();
    }
    glPopAttrib();
    resetGLState_Ext();
}

// ✅ 5. تعديل السقف الزجاجي ليكون مزدوج الطبقات (Double-Skin)
void EcoWing::drawBioRoof() {
    int sx=20; int sz=50;
    float stx=(width+4.0f)/sx;
    float stz=(length+4.0f)/sz;

    glPushMatrix();
    glTranslatef(-2.0f,height-0.5f,-2.0f);

    // الطبقة الأولى (الخارجية)
    setShowroomGlass(0.0f);
    for(int i=0; i<sx; i++){
        glBegin(GL_QUAD_STRIP);
        for(int j=0; j<=sz; j++){
            float x1=(float)i*stx; float x2=(float)(i+1)*stx; float z=(float)j*stz;
            float y1=(float)sin(x1/width*M_PI)*1.5f+(float)cos(z/length*M_PI*2.0)*0.5f;
            float y2=(float)sin(x2/width*M_PI)*1.5f+(float)cos(z/length*M_PI*2.0)*0.5f;
            glNormal3f(0,1,0); // تبسيط النورمال
            glVertex3f(x1,y1,z); glVertex3f(x2,y2,z);
        }
        glEnd();
    }

    // الطبقة الثانية (الداخلية) - إزاحة بسيطة للأسفل
    setShowroomGlass(0.2f); // أكثر كثافة قليلاً
    glPushMatrix();
    glTranslatef(0.0f,-0.2f,0.0f); // سماكة 20 سم
    for(int i=0; i<sx; i++){
        glBegin(GL_QUAD_STRIP);
        for(int j=0; j<=sz; j++){
            float x1=(float)i*stx; float x2=(float)(i+1)*stx; float z=(float)j*stz;
            float y1=(float)sin(x1/width*M_PI)*1.5f+(float)cos(z/length*M_PI*2.0)*0.5f;
            float y2=(float)sin(x2/width*M_PI)*1.5f+(float)cos(z/length*M_PI*2.0)*0.5f;
            glNormal3f(0,-1,0); // نورمال معكوس للداخل
            glVertex3f(x1,y1,z); glVertex3f(x2,y2,z);
        }
        glEnd();
    }
    glPopMatrix();

    // الهيكل المعدني
    setSageMetal(false);
    for(int i=0; i<=sx; i+=sx){
        glBegin(GL_LINE_STRIP);
        for(int j=0; j<=sz; j++){
            float x=(float)i*stx; float z=(float)j*stz;
            float y=(float)sin(x/width*M_PI)*1.5f+(float)cos(z/length*M_PI*2.0)*0.5f;
            glVertex3f(x,y,z);
        }
        glEnd();
    }
    drawRoofRimGlow(sx,sz,stx,stz);
    glPopMatrix();
    resetGLState_Ext();
}

void EcoWing::drawLouvers() {
    float ls=2.0f; setShowroomGlass(0.0f);
    glBegin(GL_QUADS); glNormal3f(1,0,0); glVertex3f(0.2f,0,0); glVertex3f(0.2f,height,0); glVertex3f(0.2f,height,length); glVertex3f(0.2f,0,length); glNormal3f(-1,0,0); glVertex3f(width-0.2f,0,length); glVertex3f(width-0.2f,height,length); glVertex3f(width-0.2f,height,0); glVertex3f(width-0.2f,0,0); glEnd();
    float os=length*0.2f; float oe=length*0.8f;
    for(float z=0; z<length; z+=ls){
        if(z>os&&z<oe) continue;
        setLighterWood(); glPushMatrix(); glTranslatef(0.0f,height/2.0f,z); glRotatef(45,0,1,0); glScalef(0.4f,height,1.5f); glutSolidCube(1.0f); glPopMatrix();
        drawLouverRimGlow(0.0f,height/2.0f,z,height,1.5f);
        setLighterWood(); glPushMatrix(); glTranslatef(width,height/2.0f,z); glRotatef(-45,0,1,0); glScalef(0.4f,height,1.5f); glutSolidCube(1.0f); glPopMatrix();
        drawLouverRimGlow(width,height/2.0f,z,height,1.5f);
    }
    setSageMetal(false);
    glPushMatrix(); glTranslatef(0.0f,height-0.5f,length/2.0f); glScalef(0.3f,0.5f,length*0.6f); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f,0.5f,length/2.0f); glScalef(0.3f,0.5f,length*0.6f); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(width,height-0.5f,length/2.0f); glScalef(0.3f,0.5f,length*0.6f); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(width,0.5f,length/2.0f); glScalef(0.3f,0.5f,length*0.6f); glutSolidCube(1.0f); glPopMatrix();
    resetGLState_Ext();
}

void EcoWing::drawYColumns() {
    float cr=0.6f; float bh=height*0.6f; int np=6; float sp=length/(float)(np-1);
    for(int i=0; i<np; i++){
        float z=(float)i*sp; float xp[]={1.0f,width-1.0f};
        for(int k=0; k<2; k++){
            float x=xp[k]; glPushMatrix(); glTranslatef(x,0.0f,z); glPushMatrix(); glRotatef(-90,1,0,0); setCoreLight(); glutSolidCylinder(cr*0.3f,bh,12,1); glPopMatrix();
            setLighterWood(); glPushMatrix(); glRotatef(-90,1,0,0); glutSolidCylinder(cr,bh,20,5); glPopMatrix();
            glTranslatef(0.0f,bh,0.0f); glPushMatrix(); float ra=(k==0)?30.0f:-30.0f; glRotatef(ra,0,0,1); glRotatef(-90,1,0,0); glutSolidCylinder(cr*0.7f,height-bh+1.0f,20,5); glPopMatrix();
            glPushMatrix(); ra=(k==0)?-15.0f:15.0f; glRotatef(ra,0,0,1); glRotatef(-90,1,0,0); glutSolidCylinder(cr*0.7f,height-bh,20,5); glPopMatrix(); glPopMatrix();
        }
    }
}

// ✅ 5. تعديل الجدار الخلفي ليكون مزدوج الطبقات (Double-Skin)
void EcoWing::drawRearGlassWall() {
    // الطبقة الخارجية
    setShowroomGlass(0.0f);
    int s=20; float sx=width/(float)s;
    glBegin(GL_QUAD_STRIP); for(int i=0; i<=s; i++){
        float x=(float)i*sx; float ze=length+2.0f; float yt=height-0.5f+(float)sin(x/width*M_PI)*1.5f+(float)cos(ze/length*M_PI*2.0)*0.5f;
        float zc=length+(float)sin(x/width*M_PI)*2.0f;
        glNormal3f(0.0f,0.1f,1.0f); glVertex3f(x,0.0f,zc); glVertex3f(x,yt,zc);
    } glEnd();

    // الطبقة الداخلية (مزاحة للداخل بـ 20 سم)
    setShowroomGlass(0.2f);
    glPushMatrix();
    glTranslatef(0.0f,0.0f,-0.2f); // إزاحة في Z
    glBegin(GL_QUAD_STRIP); for(int i=0; i<=s; i++){
        float x=(float)i*sx; float ze=length+2.0f; float yt=height-0.5f+(float)sin(x/width*M_PI)*1.5f+(float)cos(ze/length*M_PI*2.0)*0.5f;
        float zc=length+(float)sin(x/width*M_PI)*2.0f;
        glNormal3f(0.0f,0.1f,-1.0f); // عكس النورمال
        glVertex3f(x,0.0f,zc); glVertex3f(x,yt,zc);
    } glEnd();
    glPopMatrix();

    resetGLState_Ext();
}

void EcoWing::draw() {
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glPushMatrix();
    glTranslatef(posX,0.0f,posZ);
    glRotatef(rotationY,0.0f,1.0f,0.0f);
    glTranslatef(-width/2.0f,0.0f,0.0f);

    glDisable(GL_COLOR_MATERIAL);
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);
    glEnable(GL_DEPTH_TEST);

    glColor3f(1.0f,1.0f,1.0f);
    setupLighting();

    if(interior) interior->draw();

    drawYColumns();
    drawLouvers();
    drawRearGlassWall();
    drawBioRoof();
    drawEntrancePathLights();

    glDisable(GL_LIGHT0);
    glPopMatrix();
    glPopAttrib();
}