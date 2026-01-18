#include "LuxuryWingInterior.h"
#include "DisplayPodium.h"
#include <GL/freeglut.h>
#include <cmath>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static const float SLAB_THICKNESS=0.6f;
static const float MEZZ_START_RATIO=0.5f;


void enableRoyalAtmosphereLocal() {
    GLfloat moodAmb[]={0.2f,0.2f,0.22f,1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,moodAmb);

    GLfloat sunDiff[]={0.85f,0.8f,0.7f,1.0f};
    GLfloat sunSpec[]={1.0f,1.0f,1.0f,1.0f};
    glLightfv(GL_LIGHT0,GL_DIFFUSE,sunDiff);
    glLightfv(GL_LIGHT0,GL_SPECULAR,sunSpec);
}

void setupSpotlightLocal(int lightID,float x,float y,float z) {
    glEnable(lightID);
    GLfloat spotColor[]={1.6f,1.6f,1.5f,1.0f};
    GLfloat spotAmb[]={0.0f,0.0f,0.0f,1.0f};
    GLfloat lightPos[]={x,y+7.0f,z,1.0f};
    GLfloat spotDir[]={0.0f,-1.0f,0.0f};

    glLightfv(lightID,GL_DIFFUSE,spotColor);
    glLightfv(lightID,GL_SPECULAR,spotColor);
    glLightfv(lightID,GL_AMBIENT,spotAmb);
    glLightfv(lightID,GL_POSITION,lightPos);
    glLightfv(lightID,GL_SPOT_DIRECTION,spotDir);

    glLightf(lightID,GL_SPOT_CUTOFF,30.0f);
    glLightf(lightID,GL_SPOT_EXPONENT,20.0f);
    glLightf(lightID,GL_CONSTANT_ATTENUATION,1.0f);
    glLightf(lightID,GL_LINEAR_ATTENUATION,0.002f);
    glLightf(lightID,GL_QUADRATIC_ATTENUATION,0.0f);
}

void resetLightingLocal() {
    GLfloat globalAmb[]={0.4f,0.4f,0.4f,1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,globalAmb);
    GLfloat sunDiff[]={0.9f,0.9f,0.9f,1.0f};
    glLightfv(GL_LIGHT0,GL_DIFFUSE,sunDiff);
    for(int i=1; i<=7; i++) glDisable(GL_LIGHT0+i);
}


LuxuryWingInterior::LuxuryWingInterior(float w,float l,float h,float fH)
    : width(w),length(l),height(h),floorHeight(fH) {
}

LuxuryWingInterior::~LuxuryWingInterior() {}

float LuxuryWingInterior::getBalconyZ(float x) {
    float baseZ=length*MEZZ_START_RATIO;
    float normalizedX=x/width;
    float curve=(float)sin(normalizedX*M_PI)*3.0f;
    return baseZ+curve;
}


void LuxuryWingInterior::drawClayGround() {

    GLfloat baseAmb[]={0.15f,0.14f,0.13f,1.0f};
    GLfloat baseDiff[]={0.25f,0.24f,0.23f,1.0f};
    GLfloat baseSpec[]={0.3f,0.3f,0.3f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT,baseAmb); glMaterialfv(GL_FRONT,GL_DIFFUSE,baseDiff);
    glMaterialfv(GL_FRONT,GL_SPECULAR,baseSpec); glMaterialf(GL_FRONT,GL_SHININESS,30.0f);
    glBegin(GL_QUADS); glNormal3f(0,1,0);
    glVertex3f(0,0.1f,0); glVertex3f(0,0.1f,length);
    glVertex3f(width,0.1f,length); glVertex3f(width,0.1f,0);
    glEnd();

    // Ceremonial Axis (Polished Ivory)
    float axisWidth=width*0.35f;
    float axisX_Start=(width-axisWidth)/2.0f; float axisX_End=(width+axisWidth)/2.0f;
    GLfloat axisAmb[]={0.8f,0.78f,0.75f,1.0f}; GLfloat axisDiff[]={0.85f,0.83f,0.80f,1.0f};
    GLfloat axisSpec[]={0.9f,0.9f,0.9f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT,axisAmb); glMaterialfv(GL_FRONT,GL_DIFFUSE,axisDiff);
    glMaterialfv(GL_FRONT,GL_SPECULAR,axisSpec); glMaterialf(GL_FRONT,GL_SHININESS,90.0f);
    glBegin(GL_QUADS); glNormal3f(0,1,0);
    glVertex3f(axisX_Start,0.11f,0); glVertex3f(axisX_Start,0.11f,length);
    glVertex3f(axisX_End,0.11f,length); glVertex3f(axisX_End,0.11f,0);
    glEnd();
}


void LuxuryWingInterior::drawLuminousChasm() {
    float chasmWidth=0.5f;
    float chasmStartZ=length*0.1f;
    float chasmEndZ=length*0.9f;
    float chasmLength=chasmEndZ-chasmStartZ;
    float centerX=width*0.5f;
    float floorLevel=0.11f;
    float recessDepth=0.15f;
    float bottomLevel=floorLevel-recessDepth;

    glPushMatrix();
    glTranslatef(centerX,0.0f,chasmStartZ+chasmLength/2.0f);

    GLfloat champagneEmit[]={1.0f,0.85f,0.5f,1.0f};
    GLfloat darkDiff[]={0.1f,0.1f,0.1f,1.0f};
    glMaterialfv(GL_FRONT,GL_EMISSION,champagneEmit);
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,darkDiff);

    glBegin(GL_QUADS); glNormal3f(0,1,0);
    glVertex3f(-chasmWidth/2,bottomLevel,chasmLength/2);
    glVertex3f(chasmWidth/2,bottomLevel,chasmLength/2);
    glVertex3f(chasmWidth/2,bottomLevel,-chasmLength/2);
    glVertex3f(-chasmWidth/2,bottomLevel,-chasmLength/2);
    glEnd();

    GLfloat noEmit[]={0.0f,0.0f,0.0f,1.0f}; glMaterialfv(GL_FRONT,GL_EMISSION,noEmit);

    // B. Recessed Walls
    GLfloat darkMetalDiff[]={0.2f,0.15f,0.1f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,darkMetalDiff);
    glMaterialf(GL_FRONT,GL_SHININESS,20.0f);

    glBegin(GL_QUADS);
    glNormal3f(1,0,0);
    glVertex3f(-chasmWidth/2,bottomLevel,-chasmLength/2); glVertex3f(-chasmWidth/2,bottomLevel,chasmLength/2);
    glVertex3f(-chasmWidth/2,floorLevel,chasmLength/2);   glVertex3f(-chasmWidth/2,floorLevel,-chasmLength/2);
    glNormal3f(-1,0,0);
    glVertex3f(chasmWidth/2,floorLevel,-chasmLength/2);  glVertex3f(chasmWidth/2,floorLevel,chasmLength/2);
    glVertex3f(chasmWidth/2,bottomLevel,chasmLength/2);  glVertex3f(chasmWidth/2,bottomLevel,-chasmLength/2);
    glNormal3f(0,0,1);
    glVertex3f(-chasmWidth/2,floorLevel,-chasmLength/2); glVertex3f(chasmWidth/2,floorLevel,-chasmLength/2);
    glVertex3f(chasmWidth/2,bottomLevel,-chasmLength/2); glVertex3f(-chasmWidth/2,bottomLevel,-chasmLength/2);
    glNormal3f(0,0,-1);
    glVertex3f(-chasmWidth/2,bottomLevel,chasmLength/2); glVertex3f(chasmWidth/2,bottomLevel,chasmLength/2);
    glVertex3f(chasmWidth/2,floorLevel,chasmLength/2);   glVertex3f(-chasmWidth/2,floorLevel,chasmLength/2);
    glEnd();

    // C. Gold Trim
    GLfloat goldSpec[]={1.0f,0.9f,0.5f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,goldSpec); glMaterialfv(GL_FRONT,GL_SPECULAR,goldSpec);
    glMaterialf(GL_FRONT,GL_SHININESS,100.0f);

    float trimWidth=0.03f; float trimLevel=floorLevel+0.001f;
    glBegin(GL_QUADS); glNormal3f(0,1,0);
    glVertex3f(-chasmWidth/2-trimWidth,trimLevel,-chasmLength/2); glVertex3f(-chasmWidth/2,trimLevel,-chasmLength/2);
    glVertex3f(-chasmWidth/2,trimLevel,chasmLength/2);   glVertex3f(-chasmWidth/2-trimWidth,trimLevel,chasmLength/2);
    glVertex3f(chasmWidth/2,trimLevel,-chasmLength/2);    glVertex3f(chasmWidth/2+trimWidth,trimLevel,-chasmLength/2);
    glVertex3f(chasmWidth/2+trimWidth,trimLevel,chasmLength/2);  glVertex3f(chasmWidth/2,trimLevel,chasmLength/2);
    glVertex3f(-chasmWidth/2-trimWidth,trimLevel,-chasmLength/2-trimWidth); glVertex3f(chasmWidth/2+trimWidth,trimLevel,-chasmLength/2-trimWidth);
    glVertex3f(chasmWidth/2+trimWidth,trimLevel,-chasmLength/2);   glVertex3f(-chasmWidth/2-trimWidth,trimLevel,-chasmLength/2);
    glVertex3f(-chasmWidth/2-trimWidth,trimLevel,chasmLength/2); glVertex3f(chasmWidth/2+trimWidth,trimLevel,chasmLength/2);
    glVertex3f(chasmWidth/2+trimWidth,trimLevel,chasmLength/2+trimWidth);   glVertex3f(-chasmWidth/2-trimWidth,trimLevel,chasmLength/2+trimWidth);
    glEnd();

    glPopMatrix();
}

void LuxuryWingInterior::drawClayMezzanine() {
    GLfloat ivoryAmb[]={0.7f,0.68f,0.65f,1.0f}; GLfloat ivoryDiff[]={0.8f,0.78f,0.75f,1.0f};
    GLfloat matteSpec[]={0.05f,0.05f,0.05f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT,ivoryAmb); glMaterialfv(GL_FRONT,GL_DIFFUSE,ivoryDiff);
    glMaterialfv(GL_FRONT,GL_SPECULAR,matteSpec); glMaterialf(GL_FRONT,GL_SHININESS,10.0f);

    int segments=60; float stepX=width/segments;

    glBegin(GL_QUAD_STRIP); glNormal3f(0,1,0);
    for(int i=0; i<=segments; i++){
        float x=i*stepX; float zEdge=getBalconyZ(x);
        glVertex3f(x,floorHeight,zEdge); glVertex3f(x,floorHeight,length);
    } glEnd();

    glBegin(GL_QUAD_STRIP); glNormal3f(0,-1,0);
    for(int i=0; i<=segments; i++){
        float x=i*stepX; float zEdge=getBalconyZ(x);
        glVertex3f(x,floorHeight-SLAB_THICKNESS,length); glVertex3f(x,floorHeight-SLAB_THICKNESS,zEdge);
    } glEnd();

    GLfloat goldDiff[]={0.6f,0.5f,0.2f,1.0f}; GLfloat goldSpec[]={0.9f,0.8f,0.4f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,goldDiff); glMaterialfv(GL_FRONT,GL_SPECULAR,goldSpec); glMaterialf(GL_FRONT,GL_SHININESS,80.0f);
    glBegin(GL_QUAD_STRIP);
    for(int i=0; i<=segments; i++){
        float x=i*stepX; float zEdge=getBalconyZ(x);
        glNormal3f(0,0,-1);
        glVertex3f(x,floorHeight,zEdge); glVertex3f(x,floorHeight-SLAB_THICKNESS,zEdge);
    } glEnd();

    // Islamic Railing Logic
    float railHeight=1.1f; float stairWX=3.5f;
    float stairStartX=width*0.8f-stairWX/2.0f; float stairEndX=width*0.8f+stairWX/2.0f;

    glPushAttrib(GL_ENABLE_BIT|GL_DEPTH_BUFFER_BIT); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_FALSE);
    GLfloat smokedGlass[]={0.1f,0.1f,0.15f,0.35f}; GLfloat glassSpec[]={1.0f,1.0f,1.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,smokedGlass); glMaterialfv(GL_FRONT,GL_SPECULAR,glassSpec); glMaterialf(GL_FRONT,GL_SHININESS,110.0f);
    glBegin(GL_QUADS); glNormal3f(0,0,-1);
    for(int i=0; i<segments; i++){
        float x1=i*stepX; float x2=(i+1)*stepX;
        if(x1>=stairStartX&&x2<=stairEndX) continue;
        float zEdge1=getBalconyZ(x1); float zEdge2=getBalconyZ(x2);
        glVertex3f(x1,floorHeight,zEdge1); glVertex3f(x2,floorHeight,zEdge2);
        glVertex3f(x2,floorHeight+railHeight,zEdge2); glVertex3f(x1,floorHeight+railHeight,zEdge1);
    } glEnd();
    glDisable(GL_BLEND); glDepthMask(GL_TRUE);

    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,goldDiff);
    glBegin(GL_QUAD_STRIP);
    for(int i=0; i<=segments; i++){
        float x=i*stepX;
        if(x>stairStartX&&x<stairEndX){ glEnd(); glBegin(GL_QUAD_STRIP); glNormal3f(0,1,0); continue; }
        float zEdge=getBalconyZ(x);
        glVertex3f(x,floorHeight+railHeight,zEdge-0.05f); glVertex3f(x,floorHeight+railHeight,zEdge+0.05f);
    } glEnd();

    glLineWidth(2.0f); glBegin(GL_LINES);
    for(int i=0; i<segments; i++){
        float x1=i*stepX; float x2=(i+1)*stepX;
        if(x1>=stairStartX&&x2<=stairEndX) continue;
        float z1=getBalconyZ(x1); float z2=getBalconyZ(x2);
        if(i%3==0){ glVertex3f(x1,floorHeight,z1); glVertex3f(x1,floorHeight+railHeight,z1); }
        glVertex3f(x1,floorHeight,z1); glVertex3f(x2,floorHeight+railHeight,z2);
        glVertex3f(x1,floorHeight+railHeight,z1); glVertex3f(x2,floorHeight,z2);
        glVertex3f(x1,floorHeight+railHeight/2.0f,z1); glVertex3f(x2,floorHeight+railHeight/2.0f,z2);
    } glEnd();
    glPopAttrib();
}


void LuxuryWingInterior::drawFloorInlays() {
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT);
    GLfloat goldDiff[]={0.5f,0.4f,0.1f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,goldDiff); glMaterialf(GL_FRONT,GL_SHININESS,50.0f);
    float y=0.102f; float lineWidth=0.05f;
    glBegin(GL_QUADS); glNormal3f(0,1,0);
    glVertex3f(width*0.1f,y,2.0f);      glVertex3f(width*0.1f+lineWidth,y,2.0f);
    glVertex3f(width*0.1f+lineWidth,y,length*0.9f); glVertex3f(width*0.1f,y,length*0.9f);
    glVertex3f(width*0.9f,y,2.0f);      glVertex3f(width*0.9f+lineWidth,y,2.0f);
    glVertex3f(width*0.9f+lineWidth,y,length*0.9f); glVertex3f(width*0.9f,y,length*0.9f);
    glEnd();
    glPopAttrib();
}


void LuxuryWingInterior::drawSculpturalTree(float x,float z) {
    glPushMatrix(); glTranslatef(x,0.0f,z);
    GLfloat potAmb[]={0.1f,0.1f,0.1f,1.0f}; GLfloat potDiff[]={0.15f,0.15f,0.15f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,potDiff); glMaterialf(GL_FRONT,GL_SHININESS,10.0f);
    glPushMatrix(); glRotatef(-90,1,0,0); glutSolidCylinder(1.5f,0.8f,30,1); glPopMatrix();
    GLfloat woodDiff[]={0.2f,0.1f,0.05f,1.0f}; glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,woodDiff);
    glPushMatrix(); glTranslatef(0.0f,0.8f,0.0f);
    for(int i=0; i<5; i++){
        glPushMatrix(); glRotatef(i*15.0f,0,1,0); glRotatef(i*5.0f,1,0,0);
        glTranslatef(0.0f,i*0.6f,0.0f); glScalef(0.4f-(i*0.05f),1.0f,0.4f-(i*0.05f)); glutSolidDodecahedron(); glPopMatrix();
    } glPopMatrix();
    GLfloat leafDiff[]={0.0f,0.3f,0.1f,1.0f}; glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,leafDiff);
    float leafClusters[5][3]={{0.5f,3.5f,0.5f},{-0.6f,3.2f,0.4f},{0.2f,3.8f,-0.7f},{-0.4f,2.8f,-0.5f},{0.0f,4.2f,0.0f}};
    for(int k=0; k<5; k++){
        glPushMatrix(); glTranslatef(leafClusters[k][0],leafClusters[k][1],leafClusters[k][2]);
        glScalef(1.2f,0.8f,1.2f); glRotatef(k*72.0f,0,1,0); glutSolidIcosahedron(); glPopMatrix();
    } glPopMatrix();
}


void LuxuryWingInterior::drawFloatingChandelier() {
    float centerX=width*0.5f; float centerZ=length*0.35f; float startY=height-2.0f;
    GLfloat goldDiff[]={0.6f,0.5f,0.1f,1.0f}; GLfloat lightEmit[]={0.4f,0.35f,0.1f,1.0f};
    auto drawRing=[&](float y,float radius,float thickness){
        glPushMatrix(); glTranslatef(centerX,y,centerZ); glRotatef(90,1,0,0);
        glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,goldDiff); glMaterialfv(GL_FRONT,GL_EMISSION,lightEmit);
        glutSolidTorus(thickness,radius,20,50);
        GLfloat noEmit[]={0.0f,0.0f,0.0f,1.0f}; glMaterialfv(GL_FRONT,GL_EMISSION,noEmit); glPopMatrix();
        glPushMatrix(); glDisable(GL_LIGHTING); glColor3f(0.1f,0.1f,0.1f); glLineWidth(1.0f);
        glBegin(GL_LINES); for(int i=0; i<3; i++){
            float angle=i*(360.0f/3.0f)*(float)(M_PI/180.0f);
            float rX=cos(angle)*radius; float rZ=sin(angle)*radius;
            glVertex3f(centerX+rX,y,centerZ+rZ); glVertex3f(centerX+rX,height,centerZ+rZ);
        } glEnd(); glEnable(GL_LIGHTING); glPopMatrix();
        };
    drawRing(startY-1.0f,3.5f,0.15f); drawRing(startY-2.5f,2.5f,0.12f); drawRing(startY-4.0f,1.5f,0.1f);
}


void LuxuryWingInterior::drawDigitalWaterfall() {
    float wallZ=length-0.5f; float startX=width*0.2f; float endX=width*0.8f;
    glPushMatrix(); glTranslatef(0,0,wallZ);
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT);
    glDisable(GL_LIGHTING); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    for(int i=0; i<80; i++){
        float t=(float)i/80.0f; float x=startX+t*(endX-startX);
        float randomHeight=(float)sin(i*13.5f)*0.5f+0.5f;
        float yTop=height; float yBottom=height-(randomHeight*height*0.8f);
        glColor4f(0.8f,0.7f,0.5f,0.4f); glVertex3f(x,yTop,0);
        glColor4f(0.4f,0.3f,0.1f,0.0f); glVertex3f(x,yBottom,0);
    } glEnd();
    glPopAttrib(); glPopMatrix();
}


void LuxuryWingInterior::drawVIPLounge() {
    float seatingX=width*0.5f; float seatingZ=length*0.85f;
    auto drawSofa=[](float x,float z,float angle){
        glPushMatrix(); glTranslatef(x,0.0f,z); glRotatef(angle,0,1,0);
        GLfloat velvetDiff[]={0.15f,0.15f,0.18f,1.0f}; glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,velvetDiff);
        glMaterialf(GL_FRONT,GL_SHININESS,10.0f);
        glPushMatrix(); glTranslatef(0,0.7f,0); glScalef(2.5f,0.4f,1.0f); glutSolidCube(1.0f); glPopMatrix();
        glPushMatrix(); glTranslatef(0,1.0f,-0.4f); glScalef(2.5f,1.0f,0.2f); glutSolidCube(1.0f); glPopMatrix();
        GLfloat bronzeDiff[]={0.4f,0.3f,0.2f,1.0f}; glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,bronzeDiff);
        float legX=1.1f; float legZ=0.4f;
        for(int i=-1; i<=1; i+=2){
            for(int j=-1; j<=1; j+=2){
                glPushMatrix(); glTranslatef(i*legX,0.25f,j*legZ); glScalef(0.05f,0.5f,0.05f); glutSolidCube(1.0f); glPopMatrix();
            }
        } glPopMatrix();
        };
    auto drawCoffeeTable=[](float x,float z){
        glPushMatrix(); glTranslatef(x,0.0f,z);
        GLfloat bronzeDiff[]={0.4f,0.3f,0.2f,1.0f}; glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,bronzeDiff);
        glPushMatrix(); glTranslatef(0,0.2f,0); glScalef(0.8f,0.4f,0.8f); glutWireCube(1.0f); glPopMatrix();
        glEnable(GL_BLEND); glDepthMask(GL_FALSE);
        GLfloat glassDiff[]={0.1f,0.1f,0.1f,0.5f}; glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,glassDiff);
        glPushMatrix(); glTranslatef(0,0.42f,0); glScalef(1.2f,0.05f,1.2f); glutSolidCube(1.0f); glPopMatrix();
        glDisable(GL_BLEND); glDepthMask(GL_TRUE); glPopMatrix();
        };
    glPushMatrix(); glTranslatef(0,floorHeight,0);
    drawSofa(seatingX+2.0f,seatingZ,-90.0f); drawSofa(seatingX-2.0f,seatingZ,90.0f); drawCoffeeTable(seatingX,seatingZ);
    glPopMatrix();
}


void LuxuryWingInterior::drawSculpturalStair() {
    float stairW=3.5f; float stairL=9.0f; float numSteps=22.0f;
    float startX=width*0.8f; float startZ=length*MEZZ_START_RATIO; float endZ=startZ-stairL;
    float stepHeight=floorHeight/numSteps; float stepDepth=stairL/numSteps; float treadThick=0.08f;

    // Zen Garden
    glPushMatrix(); float gardenW=stairW*1.2f; float gardenL=stairL*0.8f;
    glTranslatef(startX,0.02f,endZ+gardenL/2.0f);
    GLfloat pebbleAmb[]={0.9f,0.9f,0.95f,1.0f}; GLfloat pebbleDiff[]={0.8f,0.8f,0.85f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT,pebbleAmb); glMaterialfv(GL_FRONT,GL_DIFFUSE,pebbleDiff); glMaterialf(GL_FRONT,GL_SHININESS,5.0f);
    glBegin(GL_QUADS); glNormal3f(0,1,0); glVertex3f(-gardenW/2,0,gardenL/2); glVertex3f(gardenW/2,0,gardenL/2);
    glVertex3f(gardenW/2,0,-gardenL/2); glVertex3f(-gardenW/2,0,-gardenL/2); glEnd();
    GLfloat rockGold[]={0.6f,0.5f,0.2f,1.0f}; glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,rockGold); glMaterialfv(GL_FRONT,GL_SPECULAR,rockGold);
    glPushMatrix(); glTranslatef(0.5f,0.3f,1.0f); glRotatef(45,1,1,0); glScalef(0.4f,0.5f,0.4f); glutSolidDodecahedron(); glPopMatrix();
    glPushMatrix(); glTranslatef(-0.6f,0.2f,-0.5f); glRotatef(20,0,1,1); glScalef(0.3f,0.3f,0.3f); glutSolidDodecahedron(); glPopMatrix();
    glPopMatrix();

    // Steps
    GLfloat woodDiff[]={0.25f,0.15f,0.05f,1.0f};
    for(int i=0; i<(int)numSteps; i++){
        float y=(i+1)*stepHeight; float z=endZ+(i*stepDepth);
        glPushMatrix(); glTranslatef(startX,y,z);
        glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,woodDiff); glMaterialf(GL_FRONT,GL_SHININESS,20.0f);
        glScalef(stairW,treadThick,stepDepth); glutSolidCube(1.0f); glPopMatrix();
        glPushMatrix(); glTranslatef(startX,y-treadThick/2.0f-0.01f,z+stepDepth/2.0f-0.05f);
        GLfloat ledGlow[]={0.8f,0.6f,0.3f,1.0f}; glMaterialfv(GL_FRONT,GL_EMISSION,ledGlow);
        glScalef(stairW*0.9f,0.01f,0.02f); glBegin(GL_QUADS); glVertex3f(-0.5f,0,0.5f); glVertex3f(0.5f,0,0.5f); glVertex3f(0.5f,0,-0.5f); glVertex3f(-0.5f,0,-0.5f); glEnd();
        GLfloat noEmit[]={0.0f,0.0f,0.0f,1.0f}; glMaterialfv(GL_FRONT,GL_EMISSION,noEmit); glPopMatrix();
    }

    // Spine
    glPushMatrix(); GLfloat spineColor[]={0.4f,0.3f,0.1f,1.0f}; glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,spineColor);
    glTranslatef(startX,floorHeight/2.0f,startZ-stairL/2.0f); float angle=atan2(floorHeight,stairL)*180.0f/(float)M_PI;
    glRotatef(-angle,1.0f,0.0f,0.0f); glScalef(0.4f,0.3f,sqrtf(stairL*stairL+floorHeight*floorHeight)); glutSolidCube(1.0f); glPopMatrix();

    // Islamic Railing
    glPushAttrib(GL_ENABLE_BIT|GL_DEPTH_BUFFER_BIT); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_FALSE);
    GLfloat smokedGlass[]={0.1f,0.1f,0.15f,0.4f}; glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,smokedGlass); glMaterialf(GL_FRONT,GL_SHININESS,110.0f);
    float railH=1.1f; float offsets[]={-stairW/2.0f,stairW/2.0f}; int segmentSize=4;
    for(int k=0; k<2; k++){
        for(int i=0; i<(int)numSteps; i+=segmentSize){
            int endI=std::min(i+segmentSize-1,(int)numSteps);
            glBegin(GL_QUAD_STRIP); glNormal3f((k==0)?-1.0f:1.0f,0,0);
            for(int j=i; j<=endI; j++){
                float y=j*stepHeight; float z=endZ+(j*stepDepth);
                glVertex3f(startX+offsets[k],y+treadThick,z); glVertex3f(startX+offsets[k],y+treadThick+railH,z);
            } glEnd();
        }
    } glPopAttrib();

    GLfloat goldDiff[]={0.6f,0.5f,0.2f,1.0f}; glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,goldDiff); glLineWidth(2.0f);
    for(int k=0; k<2; k++){
        for(int i=0; i<(int)numSteps; i+=segmentSize){
            int endI=std::min(i+segmentSize-1,(int)numSteps);
            glBegin(GL_LINE_STRIP); for(int j=i; j<=endI; j++){
                float y=j*stepHeight; float z=endZ+(j*stepDepth);
                glVertex3f(startX+offsets[k],y+treadThick+railH,z);
            } glEnd();
            glBegin(GL_LINES); for(int j=i; j<endI-1; j+=2){
                float y1=j*stepHeight; float z1=endZ+(j*stepDepth); float y2=(j+2)*stepHeight; float z2=endZ+((j+2)*stepDepth);
                glVertex3f(startX+offsets[k],y1+treadThick,z1); glVertex3f(startX+offsets[k],y2+treadThick+railH,z2);
                glVertex3f(startX+offsets[k],y1+treadThick+railH,z1); glVertex3f(startX+offsets[k],y2+treadThick,z2);
            } glEnd();
        }
    }
}


void LuxuryWingInterior::draw() {
    glEnable(GL_NORMALIZE);
    enableRoyalAtmosphereLocal();

    drawClayGround();
    // 🆕 The New Luminous Chasm (replaces pool)
    drawLuminousChasm();

    drawClayMezzanine();
    drawSculpturalStair();
    drawFloorInlays();

    float treeX=width*0.2f; float treeZ=length*0.4f;
    drawSculpturalTree(treeX,treeZ);
    drawVIPLounge();
    drawFloatingChandelier();
    drawDigitalWaterfall();

    float pW=4.5f; float pL=7.0f; float pH=0.20f;
    float zFront=length*0.2f; float zBack=length*0.8f;
    float xLeft=width*0.15f; float xRight=width*0.85f;

    setupSpotlightLocal(GL_LIGHT1,xLeft,0.1f,zFront); DisplayPodium::drawFixed(xLeft,0.1f,zFront,pW,pL,pH);
    setupSpotlightLocal(GL_LIGHT2,xRight,0.1f,zFront); DisplayPodium::drawFixed(xRight,0.1f,zFront,pW,pL,pH);
    setupSpotlightLocal(GL_LIGHT3,xLeft,0.1f,zBack); DisplayPodium::drawFixed(xLeft,0.1f,zBack,pW,pL,pH);
    setupSpotlightLocal(GL_LIGHT4,xRight,0.1f,zBack); DisplayPodium::drawFixed(xRight,0.1f,zBack,pW,pL,pH);

    float mezzLeftX=width*0.2f; float zMezz=length*0.85f;
    setupSpotlightLocal(GL_LIGHT6,mezzLeftX,floorHeight,zMezz); DisplayPodium::drawFixed(mezzLeftX,floorHeight,zMezz,pW,pL,pH);
    float mezzRightX=width*0.8f;
    setupSpotlightLocal(GL_LIGHT7,mezzRightX,floorHeight,zMezz); DisplayPodium::drawFixed(mezzRightX,floorHeight,zMezz,pW,pL,pH);

    resetLightingLocal();
    glDisable(GL_NORMALIZE);
}
