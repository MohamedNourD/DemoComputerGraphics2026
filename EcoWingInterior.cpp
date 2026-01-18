#include "EcoWingInterior.h"
#include <GL/freeglut.h>
#include <cmath>
#include <cstdlib>
#include <iostream>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// --- Materials Definitions ---

static void resetGLState_Int() {
    GLfloat noEmit[]={0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,noEmit);
    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);
    glEnable(GL_LIGHTING);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glLineWidth(1.0f);
}

static void setGlassBaseLayer() {
    resetGLState_Int();
    GLfloat amb[]={0.5f,0.6f,0.7f,0.1f};
    GLfloat diff[]={0.5f,0.6f,0.7f,0.1f};
    GLfloat spec[]={0.8f,0.8f,0.8f,1.0f};
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT,amb);
    glMaterialfv(GL_FRONT_AND_BACK,GL_DIFFUSE,diff);
    glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR,spec);
    glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,30.0f);
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_FALSE);
}

static void setGlassReflectionLayer() {
    GLfloat amb[]={0.0f,0.0f,0.0f,0.0f};
    GLfloat diff[]={0.0f,0.0f,0.0f,0.0f};
    GLfloat spec[]={1.0f,1.0f,1.0f,1.0f};
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT,amb);
    glMaterialfv(GL_FRONT_AND_BACK,GL_DIFFUSE,diff);
    glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR,spec);
    glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,120.0f);
    glEnable(GL_BLEND); glBlendFunc(GL_ONE,GL_ONE); glDepthMask(GL_FALSE);
}

static void setLivingMarble(int variant) {
    resetGLState_Int();
    GLfloat amb[4],diff[4];
    if(variant==0){
        amb[0]=0.85f; amb[1]=0.85f; amb[2]=0.85f; amb[3]=1.0f;
        diff[0]=0.9f; diff[1]=0.9f; diff[2]=0.9f; diff[3]=1.0f;
    } else{
        amb[0]=0.75f; amb[1]=0.72f; amb[2]=0.70f; amb[3]=1.0f;
        diff[0]=0.8f; diff[1]=0.78f; diff[2]=0.75f; diff[3]=1.0f;
    }
    GLfloat spec[]={0.6f,0.6f,0.6f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT,amb);
    glMaterialfv(GL_FRONT,GL_DIFFUSE,diff);
    glMaterialfv(GL_FRONT,GL_SPECULAR,spec);
    glMaterialf(GL_FRONT,GL_SHININESS,40.0f);
}

static void setGraduatedLight(float progress) {
    float r=1.0f;
    float g=0.6f+(0.3f*progress);
    float b=0.1f+(0.7f*progress);
    float intensity=0.6f+(0.4f*progress);
    GLfloat emit[]={r*intensity,g*intensity,b*intensity,1.0f};
    glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,emit);
    GLfloat diff[]={0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_DIFFUSE,diff);
}

static void setBrushedSteel() { resetGLState_Int(); GLfloat a[]={0.25f,0.25f,0.3f,1}; GLfloat d[]={0.4f,0.4f,0.45f,1}; GLfloat s[]={0.8f,0.8f,0.9f,1}; glMaterialfv(GL_FRONT,GL_AMBIENT,a); glMaterialfv(GL_FRONT,GL_DIFFUSE,d); glMaterialfv(GL_FRONT,GL_SPECULAR,s); glMaterialf(GL_FRONT,GL_SHININESS,60); }
static void setDarkSteelStructure() { resetGLState_Int(); GLfloat a[]={0.1f,0.1f,0.12f,1}; GLfloat d[]={0.15f,0.15f,0.18f,1}; GLfloat s[]={0.3f,0.3f,0.35f,1}; glMaterialfv(GL_FRONT,GL_AMBIENT,a); glMaterialfv(GL_FRONT,GL_DIFFUSE,d); glMaterialfv(GL_FRONT,GL_SPECULAR,s); glMaterialf(GL_FRONT,GL_SHININESS,20); }

static void setConcreteFloor(bool transparent) {
    resetGLState_Int();
    GLfloat alpha=transparent?0.85f:1.0f;
    GLfloat a[]={0.5f,0.5f,0.52f,alpha};
    GLfloat d[]={0.6f,0.6f,0.62f,alpha};
    GLfloat s[]={0.8f,0.8f,0.8f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT,a);
    glMaterialfv(GL_FRONT,GL_DIFFUSE,d);
    glMaterialfv(GL_FRONT,GL_SPECULAR,s);
    glMaterialf(GL_FRONT,GL_SHININESS,60.0f);
    if(transparent){
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    }
}

static void setWoodFlooring() { resetGLState_Int(); GLfloat a[]={0.4f,0.3f,0.2f,1}; GLfloat d[]={0.6f,0.45f,0.3f,1}; GLfloat s[]={0.3f,0.3f,0.3f,1}; glMaterialfv(GL_FRONT,GL_AMBIENT,a); glMaterialfv(GL_FRONT,GL_DIFFUSE,d); glMaterialfv(GL_FRONT,GL_SPECULAR,s); glMaterialf(GL_FRONT,GL_SHININESS,25); }
static void setWarmLED() { GLfloat e[]={1.0f,0.9f,0.7f,1}; glMaterialfv(GL_FRONT,GL_EMISSION,e); }
static void setTurbineGlow() { resetGLState_Int(); GLfloat e[]={0.9f,0.6f,0.2f,1}; glMaterialfv(GL_FRONT,GL_EMISSION,e); }
static void setDarkTurbineBack() { resetGLState_Int(); GLfloat m[]={0.1f,0.1f,0.1f,1}; glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,m); }
static void setHalo() { GLfloat e[]={0.8f,0.9f,1.0f,1}; glMaterialfv(GL_FRONT,GL_EMISSION,e); }
static void setGlass() { setGlassBaseLayer(); }

static void setEnergyGridMaterial() {
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    GLfloat emit[]={0.0f,0.8f,1.0f,1.0f};
    glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,emit);
    glColor3f(0.0f,0.8f,1.0f);
    glLineWidth(2.0f);
}

static void setFoliageMaterial() {
    resetGLState_Int();
    GLfloat a[]={0.1f,0.4f,0.1f,1.0f};
    GLfloat d[]={0.2f,0.6f,0.2f,1.0f};
    GLfloat s[]={0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT,a);
    glMaterialfv(GL_FRONT,GL_DIFFUSE,d);
    glMaterialfv(GL_FRONT,GL_SPECULAR,s);
}

static void setTensionCableMaterial() {
    resetGLState_Int();
    GLfloat a[]={0.1f,0.1f,0.1f,1.0f};
    GLfloat d[]={0.2f,0.2f,0.2f,1.0f};
    GLfloat s[]={1.0f,1.0f,1.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT,a);
    glMaterialfv(GL_FRONT,GL_DIFFUSE,d);
    glMaterialfv(GL_FRONT,GL_SPECULAR,s);
    glMaterialf(GL_FRONT,GL_SHININESS,120.0f);
    glEnable(GL_LINE_SMOOTH);
}

EcoWingInterior::EcoWingInterior(float w,float l,float h)
    : width(w),length(l),height(h)
{
    mezzH=6.0f;
    mezzStartZ=length*0.4f;
    stairXPos=1.5f;
    stairWidth=2.5f;

    float rise=6.0f-0.15f;
    float angleRad=30.0f*(float)M_PI/180.0f;
    stairLength=rise/(float)tan(angleRad);
    stairZStart=mezzStartZ-stairLength;
}

EcoWingInterior::~EcoWingInterior() {}

// ✅ منصة الزن الخشبية (بديلة المنصات التقنية)
void EcoWingInterior::drawZenPlatform(float x,float y,float z) {
    glPushMatrix();
    glTranslatef(x,y,z);

    float pWidth=3.5f;
    float pLength=5.0f;
    float baseH=0.15f;

    // قاعدة حجرية
    resetGLState_Int();
    GLfloat stoneAmb[]={0.6f,0.6f,0.6f,1.0f};
    GLfloat stoneDiff[]={0.8f,0.8f,0.8f,1.0f};
    GLfloat stoneSpec[]={0.1f,0.1f,0.1f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT,stoneAmb);
    glMaterialfv(GL_FRONT,GL_DIFFUSE,stoneDiff);
    glMaterialfv(GL_FRONT,GL_SPECULAR,stoneSpec);

    glPushMatrix();
    glScalef(pWidth+0.6f,baseH,pLength+0.6f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // سطح خشبي
    setWoodFlooring();
    glPushMatrix();
    glTranslatef(0,baseH,0);
    glScalef(pWidth,0.05f,pLength);
    glutSolidCube(1.0f);
    glPopMatrix();

    // خطوط الألواح
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glColor3f(0.3f,0.2f,0.1f);
    glLineWidth(1.0f);

    float plankSize=0.25f;
    float startX=-pWidth/2.0f;
    float deckY=baseH+0.03f;

    glBegin(GL_LINES);
    for(float i=0; i<=pWidth; i+=plankSize){
        glVertex3f(startX+i,deckY,-pLength/2.0f);
        glVertex3f(startX+i,deckY,pLength/2.0f);
    }
    glEnd();
    glPopAttrib();

    glPopMatrix();
    resetGLState_Int();
}

void EcoWingInterior::drawExpansionJoints() {
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glColor3f(0.15f,0.15f,0.15f);
    glLineWidth(1.0f);

    float floorY=0.152f;
    float step=3.0f;

    glBegin(GL_LINES);
    for(float z=0; z<=length; z+=step){
        glVertex3f(0,floorY,z);
        glVertex3f(width,floorY,z);
    }
    for(float x=0; x<=width; x+=step){
        glVertex3f(x,floorY,0);
        glVertex3f(x,floorY,length);
    }
    glEnd();
    glPopAttrib();
}

void EcoWingInterior::drawTensionCables() {
    setTensionCableMaterial();
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    for(float z=5.0f; z<length; z+=10.0f){
        glVertex3f(0.5f,height-0.5f,z);
        glVertex3f(width-0.5f,height-0.5f,z+5.0f);
        glVertex3f(width-0.5f,height-0.5f,z);
        glVertex3f(0.5f,height-0.5f,z+5.0f);
    }
    glVertex3f(width-0.2f,mezzH,mezzStartZ);
    glVertex3f(width-0.2f,height,mezzStartZ);
    glVertex3f(width-0.2f,mezzH,length);
    glVertex3f(width-0.2f,height,length);
    glEnd();
    glDisable(GL_LINE_SMOOTH);
    resetGLState_Int();
}

void EcoWingInterior::drawInfoKiosk(float x,float z,float angle,bool isReflection) {
    glPushMatrix();
    glTranslatef(x,0.15f,z);
    glRotatef(angle,0,1,0);

    setDarkTurbineBack();
    glPushMatrix();
    glRotatef(-15.0f,1,0,0);
    glTranslatef(0,1.2f,0);
    glScalef(0.6f,1.4f,0.1f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPushMatrix();
    glScalef(0.6f,0.05f,0.6f);
    glutSolidCube(1.0f);
    glPopMatrix();

    resetGLState_Int();
    GLfloat screenEmit[]={0.5f,0.8f,1.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_EMISSION,screenEmit);

    glPushMatrix();
    glRotatef(-15.0f,1,0,0);
    glTranslatef(0,1.2f,0.06f);
    glScalef(0.5f,1.0f,0.02f);
    glutSolidCube(1.0f);
    glPopMatrix();

    if(!isReflection){
        glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT);
        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA,GL_ONE);

        glBegin(GL_TRIANGLE_FAN);
        glColor4f(0.0f,0.5f,1.0f,0.3f);
        glVertex3f(0,0.01f,0.5f);
        glColor4f(0.0f,0.0f,0.0f,0.0f);
        for(int i=0; i<=360; i+=20){
            float rad=i*(float)M_PI/180.0f;
            glVertex3f(cos(rad)*1.5f,0.01f,0.5f+sin(rad)*1.5f);
        }
        glEnd();
        glPopAttrib();
    }
    glPopMatrix();
    resetGLState_Int();
}

void EcoWingInterior::drawDustMotes() {
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_POINT_BIT);
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE);
    glPointSize(2.0f);
    float time=(float)glutGet(GLUT_ELAPSED_TIME)*0.0005f;
    srand(555);
    int numParticles=200;
    glBegin(GL_POINTS);
    for(int i=0; i<numParticles; i++){
        float x=(float)(rand()%100)/100.0f*width;
        float z=(float)(rand()%100)/100.0f*length;
        float yBase=(float)(rand()%100)/100.0f*height;
        float y=yBase+sin(time+x)*0.2f;
        glColor4f(1.0f,0.9f,0.7f,0.3f);
        glVertex3f(x,y,z);
    }
    glEnd();
    glPopAttrib();
}

void EcoWingInterior::drawGreenWall(float x,float z,float w,float h,bool onXAxis) {
    setFoliageMaterial();
    srand((int)(x*100+z*100));
    int leavesCount=(int)(w*h*40);
    glBegin(GL_TRIANGLES);
    for(int i=0; i<leavesCount; i++){
        float rW=(float)(rand()%100)/100.0f*w;
        float rH=(float)(rand()%100)/100.0f*h;
        float depth=(float)(rand()%20)/100.0f-0.1f;
        float brightness=0.3f+(rH/h)*0.5f;
        glColor3f(0.1f,brightness,0.1f);
        float leafSize=0.15f;
        float px=x+(onXAxis?rW:depth);
        float py=0.15f+rH;
        float pz=z+(onXAxis?depth:rW);
        glVertex3f(px,py,pz);
        glVertex3f(px+leafSize,py+leafSize,pz);
        glVertex3f(px-leafSize,py+leafSize,pz);
    }
    glEnd();
    glColor3f(1.0f,1.0f,1.0f);
}

// ✅ تخفيف الأشعة (Volumetric Light)
void EcoWingInterior::drawVolumetricLightBeams() {
    glPushAttrib(GL_ENABLE_BIT|GL_LIGHTING_BIT|GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_CURRENT_BIT|GL_POLYGON_BIT|GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE);
    glDepthMask(GL_FALSE);
    glDisable(GL_CULL_FACE);

    // شفافية منخفضة جداً (0.02)
    glColor4f(1.0f,1.0f,0.95f,0.02f);
    glLineWidth(1.0f);

    srand(1234);
    int numBeams=12; // عدد أقل
    glBegin(GL_LINES);
    for(int i=0; i<numBeams; i++){
        float x=(float)(rand()%80)/100.0f*(width-6.0f)+3.0f;
        float z=(float)(rand()%80)/100.0f*(length-6.0f)+3.0f;
        float ceilingY=height+(float)sin(x/width*M_PI)*1.5f+(float)cos(z/length*M_PI*2.0)*0.5f;
        glVertex3f(x,ceilingY,z);
        glVertex3f(x,0.0f,z);
        glVertex3f(x+0.1f,ceilingY,z+0.1f);
        glVertex3f(x+0.1f,0.0f,z+0.1f);
    }
    glEnd();
    glPopAttrib();
}

void EcoWingInterior::drawFloorEnergyGrid() {
    setEnergyGridMaterial();
    float yLevel=0.16f;
    float platformsX[]={width*0.75f,width*0.25f};
    float platformsZ[]={length*0.2f,length*0.6f};
    for(int k=0; k<2; ++k){
        float cx=platformsX[k];
        float cz=platformsZ[k];
        glBegin(GL_LINE_LOOP);
        for(int i=0; i<36; ++i){
            float theta=(float)i*10.0f*(float)M_PI/180.0f;
            float px=cx+4.0f*cos(theta);
            float pz=cz+4.0f*sin(theta);
            glVertex3f(px,yLevel,pz);
        }
        glEnd();
        glBegin(GL_LINES);
        if(cx>width/2){
            glVertex3f(cx+4.0f,yLevel,cz);
            glVertex3f(width-1.0f,yLevel,cz);
        } else{
            glVertex3f(cx-4.0f,yLevel,cz);
            glVertex3f(1.0f,yLevel,cz);
        }
        glEnd();
    }
    glBegin(GL_LINES);
    glVertex3f(width/2.0f,yLevel,2.0f);
    glVertex3f(width/2.0f,yLevel,length-2.0f);
    glEnd();
    glPopAttrib();
    resetGLState_Int();
}

void EcoWingInterior::drawStraightRailing(float startX,float startZ,float endX,float endZ,float yBase) {
    float h=1.0f;
    setBrushedSteel();
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex3f(startX,yBase+h,startZ); glVertex3f(endX,yBase+h,endZ);
    glVertex3f(startX,yBase+0.1f,startZ); glVertex3f(endX,yBase+0.1f,endZ);
    glEnd();
    float len=(float)sqrt(pow(endX-startX,2)+pow(endZ-startZ,2));
    int numPosts=(int)(len/1.5f)+1;
    float angle=(float)atan2(endX-startX,endZ-startZ)*180.0f/(float)M_PI;
    for(int i=0; i<=numPosts; i++){
        float t=(float)i/(float)numPosts;
        float cx=startX*(1.0f-t)+endX*t;
        float cz=startZ*(1.0f-t)+endZ*t;
        glPushMatrix(); glTranslatef(cx,yBase,cz); glRotatef(-90,1,0,0); glutSolidCylinder(0.03f,h,10,1); glPopMatrix();
    }
    glPushMatrix();
    glTranslatef(startX,yBase,startZ);
    glRotatef(angle,0,1,0);
    setGlassBaseLayer();
    glBegin(GL_QUADS); glNormal3f(1,0,0); glVertex3f(0,0.1f,0); glVertex3f(0,0.1f,len); glVertex3f(0,h,len); glVertex3f(0,h,0); glEnd();
    setGlassReflectionLayer();
    glPushMatrix(); glTranslatef(0.005f,0,0); glBegin(GL_QUADS); glNormal3f(1,0,0); glVertex3f(0,0.1f,0); glVertex3f(0,0.1f,len); glVertex3f(0,h,len); glVertex3f(0,h,0); glEnd(); glPopMatrix();
    glPopMatrix();
    resetGLState_Int();
}

void EcoWingInterior::drawLivingStaircase() {
    float startY=0.15f;
    float endY=6.0f;
    int numSteps=35;
    float dY=(endY-startY)/(float)numSteps;
    float dZ=stairLength/(float)numSteps;
    float tiltAngle=(float)atan2(endY-startY,stairLength)*180.0f/(float)M_PI;
    glPushMatrix();
    glTranslatef(stairXPos,startY,stairZStart);
    setDarkSteelStructure();
    glPushMatrix();
    glRotatef(tiltAngle,1,0,0);
    glPushMatrix(); glTranslatef(0.2f,-0.15f,stairLength/2.0f); glScalef(0.15f,0.3f,stairLength+0.5f); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(stairWidth-0.2f,-0.15f,stairLength/2.0f); glScalef(0.15f,0.3f,stairLength+0.5f); glutSolidCube(1.0f); glPopMatrix();
    glPopMatrix();
    for(int i=0; i<numSteps; i++){
        float curY=(float)i*dY;
        float curZ=(float)i*dZ;
        float progress=(float)i/(float)numSteps;
        int marbleVariant=((i/3)%2);
        setLivingMarble(marbleVariant);
        glPushMatrix();
        glTranslatef(stairWidth/2.0f,curY+dY,curZ+dZ/2.0f);
        glPushMatrix(); glScalef(stairWidth,0.06f,dZ+0.02f); glutSolidCube(1.0f); glPopMatrix();
        setGraduatedLight(progress);
        glPushMatrix(); glTranslatef(0.0f,-0.04f,(dZ+0.02f)/2.0f-0.02f); glScalef(stairWidth*0.9f,0.02f,0.02f); glutSolidCube(1.0f); glPopMatrix();
        glPopMatrix();
        if(i%4==0||i==numSteps-1){
            setBrushedSteel();
            glPushMatrix(); glTranslatef(stairWidth-0.1f,curY+dY,curZ+dZ/2.0f); glRotatef(-90,1,0,0); glutSolidCylinder(0.02f,1.0f,8,1); glPopMatrix();
        }
    }
    float railStopZ=stairLength;
    float railStopY=endY-startY+1.1f;
    setBrushedSteel();
    glPushMatrix(); glTranslatef(stairWidth-0.1f,endY-startY,railStopZ); glRotatef(-90,1,0,0); glutSolidCylinder(0.04f,1.1f,10,1); glPopMatrix();
    glPushMatrix(); glTranslatef(stairWidth-0.1f,dY,dZ/2.0f); glRotatef(-90,1,0,0); glutSolidCylinder(0.04f,1.1f,10,1); glPopMatrix();
    glLineWidth(4.0f);
    glBegin(GL_LINES); glVertex3f(stairWidth-0.1f,dY+1.1f,dZ/2.0f); glVertex3f(stairWidth-0.1f,railStopY,railStopZ); glEnd();
    resetGLState_Int();
    glPopMatrix();
}

void EcoWingInterior::drawFloorsAndMezzanine(bool isReflectionPass) {
    setWoodFlooring();
    glBegin(GL_QUADS); glNormal3f(0,1,0); glVertex3f(0,mezzH,mezzStartZ); glVertex3f(0,mezzH,length); glVertex3f(width,mezzH,length); glVertex3f(width,mezzH,mezzStartZ); glEnd();
    float stairGapEnd=stairXPos+stairWidth;
    drawStraightRailing(stairGapEnd-0.1f,mezzStartZ,width,mezzStartZ,mezzH);
    resetGLState_Int();
}

void EcoWingInterior::drawOrganicSeating() { setWoodFlooring(); glPushMatrix(); glTranslatef(width*0.25f,0.5f,length*0.7f); glScalef(3.0f,0.4f,1.5f); glutSolidSphere(1.0f,30,20); glPopMatrix(); glPushMatrix(); glTranslatef(width*0.75f,6.5f,length*0.6f); glScalef(2.5f,0.4f,1.2f); glutSolidSphere(1.0f,30,20); glPopMatrix(); resetGLState_Int(); }

void EcoWingInterior::drawRainOfLight() { glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_LINE_BIT|GL_POINT_BIT); glDisable(GL_LIGHTING); glLineWidth(1.0f); glPointSize(3.5f); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA); srand(9999); int numDrops=300; for(int i=0; i<numDrops; i++){ float x=(float)(rand()%80)/100.0f*width+width*0.1f; float z=(float)(rand()%80)/100.0f*length+length*0.1f; float dropLen=(float)(rand()%35)/10.0f+1.5f; glBegin(GL_LINES); glColor4f(0.7f,0.7f,0.6f,0.2f); glVertex3f(x,height-0.2f,z); glVertex3f(x,height-dropLen,z); glEnd(); glBegin(GL_POINTS); glColor4f(1.0f,0.9f,0.6f,1.0f); glVertex3f(x,height-dropLen,z); glEnd(); } glPopAttrib(); resetGLState_Int(); }

void EcoWingInterior::drawTurbineBlade(float len) { glPushMatrix(); glRotatef(30.0f,1,0,0); glScalef(0.5f,len,0.1f); glutSolidCube(1.0f); glPopMatrix(); }

void EcoWingInterior::drawArchitecturalTurbine() { glPushMatrix(); glTranslatef(width/2.0f,height/2.0f,length+0.1f); float minDimension=(width<height)?width:height; float outerRad=minDimension*0.35f; float innerRad=outerRad*0.7f; float coreRad=innerRad*0.25f; setDarkTurbineBack(); glBegin(GL_QUADS); glNormal3f(0,0,1); glVertex3f(-width/2,-height/2,-0.5f); glVertex3f(width/2,-height/2,-0.5f); glVertex3f(width/2,height/2,-0.5f); glVertex3f(-width/2,height/2,-0.5f); glEnd(); setBrushedSteel(); glPushMatrix(); glutSolidTorus(0.6f,outerRad,30,50); glPopMatrix(); setWoodFlooring(); glPushMatrix(); glTranslatef(0.0f,0.0f,-0.2f); glutSolidTorus(0.5f,innerRad,20,40); glPopMatrix(); setGlassBaseLayer(); int numBlades=12; for(int i=0; i<numBlades; i++){ float angle=(float)i*(360.0f/(float)numBlades); glPushMatrix(); glRotatef(angle,0,0,1); glTranslatef(0.0f,(innerRad+coreRad)/2.0f,0.0f); drawTurbineBlade(outerRad-coreRad-0.5f); glPopMatrix(); } setTurbineGlow(); glPushMatrix(); glutSolidCone(coreRad,coreRad*1.5f,30,10); glRotatef(180,1,0,0); glutSolidCone(coreRad,coreRad*0.5f,30,10); glPopMatrix(); setWarmLED(); glutSolidTorus(0.15f,coreRad*1.1f,10,30); glPopMatrix(); resetGLState_Int(); }

void EcoWingInterior::drawSceneObjects(bool isReflection) {
    drawLivingStaircase();
    drawFloorsAndMezzanine(true);
    drawFloorEnergyGrid();

    drawExpansionJoints();
    drawTensionCables();
    drawInfoKiosk(width*0.2f,length*0.3f,45.0f,isReflection);
    drawInfoKiosk(width*0.8f,length*0.5f,-30.0f,isReflection);

    drawOrganicSeating();
    drawArchitecturalTurbine();

    // ✅ منصات الزن الخشبية (Zen Platforms)
    drawZenPlatform(width*0.75f,0.15f,length*0.2f);
    drawZenPlatform(width*0.25f,0.15f,length*0.6f);

    drawRainOfLight();

    drawGreenWall(0.0f,length-0.5f,width,5.0f,true);
    drawGreenWall(width-0.5f,length*0.5f,length*0.3f,6.0f,false);
}

void EcoWingInterior::draw() {
    glEnable(GL_STENCIL_TEST);
    glStencilFunc(GL_ALWAYS,1,1);
    glStencilOp(GL_KEEP,GL_KEEP,GL_REPLACE);
    glDisable(GL_DEPTH_TEST);
    glColorMask(GL_FALSE,GL_FALSE,GL_FALSE,GL_FALSE);

    float floorH=0.15f;
    glBegin(GL_QUADS);
    glVertex3f(0,floorH,0);
    glVertex3f(0,floorH,length);
    glVertex3f(width,floorH,length);
    glVertex3f(width,floorH,0);
    glEnd();

    glEnable(GL_DEPTH_TEST);
    glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_TRUE);
    glStencilFunc(GL_EQUAL,1,1);
    glStencilOp(GL_KEEP,GL_KEEP,GL_KEEP);

    glPushMatrix();
    glTranslatef(0,floorH*2.0f,0);
    glScalef(1.0f,-1.0f,1.0f);
    glTranslatef(0,0,0);
    glCullFace(GL_FRONT);
    drawSceneObjects(true);
    glCullFace(GL_BACK);
    glPopMatrix();

    glDisable(GL_STENCIL_TEST);

    setConcreteFloor(true);
    glBegin(GL_QUADS); glNormal3f(0,1,0); glVertex3f(0,floorH,0); glVertex3f(0,floorH,length); glVertex3f(width,floorH,length); glVertex3f(width,floorH,0); glEnd();

    drawSceneObjects(false);

    drawVolumetricLightBeams(); // الأشعة المخففة
    drawDustMotes();
}