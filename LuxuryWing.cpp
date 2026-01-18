#include "LuxuryWing.h"
#include "LuxuryWingInterior.h"
#include <GL/freeglut.h>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif



void setShellGold() {
    GLfloat amb[]={0.3f,0.25f,0.1f,1.0f};
    GLfloat diff[]={0.9f,0.8f,0.2f,1.0f};
    GLfloat spec[]={1.0f,1.0f,0.8f,1.0f};
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT,amb);
    glMaterialfv(GL_FRONT_AND_BACK,GL_DIFFUSE,diff);
    glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR,spec);
    glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,120.0f);
}

void setShellGlass() {
    GLfloat amb[]={0.2f,0.3f,0.4f,0.4f};
    GLfloat diff[]={0.2f,0.3f,0.5f,0.4f};
    GLfloat spec[]={1.0f,1.0f,1.0f,1.0f};
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT,amb);
    glMaterialfv(GL_FRONT_AND_BACK,GL_DIFFUSE,diff);
    glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR,spec);
    glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,100.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
}

void setConcreteBase() {
    GLfloat amb[]={0.6f,0.6f,0.6f,1.0f};
    GLfloat diff[]={0.9f,0.9f,0.9f,1.0f};
    GLfloat spec[]={0.1f,0.1f,0.1f,1.0f};
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT,amb);
    glMaterialfv(GL_FRONT_AND_BACK,GL_DIFFUSE,diff);
    glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR,spec);
    glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,10.0f);
}


LuxuryWing::LuxuryWing()
    : WingBase(35.4f,69.4f,19.0f,
        (float)(sin(-120.0f*M_PI/180.0)*30.0f),
        (float)(cos(-120.0f*M_PI/180.0)*30.0f),
        -120.0f,2)
{
    interior=new LuxuryWingInterior(width,length,height,7.5f);
    hasCustomShell=true;
    renderShellOnly=true;
}

LuxuryWing::~LuxuryWing() {
    if(interior) delete interior;
}

void LuxuryWing::toggleLuxuryTheme() {}

float LuxuryWing::getWaveHeight(float x,float z) {
    float zRatio=z/length;
    float longArch=(float)sin(zRatio*M_PI)*4.0f;
    float xRatio=x/width;
    float crossWave=(float)cos(xRatio*M_PI*1.5f+(z*0.1f))*1.5f;
    return (height+longArch+crossWave)*1.05f;
}

void LuxuryWing::drawDynamicColumns() {
    setShellGold();
    float colWidth=1.2f;
    float colSpacing=8.0f;

    for(float z=0.0f; z<=length; z+=colSpacing){
        float hLeft=getWaveHeight(0.0f,z);
        glPushMatrix();
        glTranslatef(0.0f,0.0f,z);
        glScalef(colWidth,hLeft,colWidth);
        glTranslatef(0.0f,0.5f,0.0f);
        glutSolidCube(1.0f);
        glPopMatrix();

        float hRight=getWaveHeight(width,z);
        glPushMatrix();
        glTranslatef(width,0.0f,z);
        glScalef(colWidth,hRight,colWidth);
        glTranslatef(0.0f,0.5f,0.0f);
        glutSolidCube(1.0f);
        glPopMatrix();
    }
}

void LuxuryWing::drawSingleShellRoof() {
    float startX=-ROOF_OVERHANG_X;
    float endX=width+ROOF_OVERHANG_X;
    float startZ=-ROOF_OVERHANG_Z;
    float endZ=length+ROOF_OVERHANG_Z;

    setShellGold();
    int numRibs=12;
    float ribSpacing=(width+2*ROOF_OVERHANG_X)/(numRibs-1);
    float ribThickness=0.4f;

    for(int i=0; i<numRibs; i++){
        float currentX=startX+i*ribSpacing;
        glBegin(GL_QUAD_STRIP);
        for(int j=0; j<=ROOF_SEGMENTS_Z; j++){
            float z=startZ+j*(endZ-startZ)/ROOF_SEGMENTS_Z;
            float y1=getWaveHeight(currentX-ribThickness/2,z);
            float y2=getWaveHeight(currentX+ribThickness/2,z);
            float slopeZ=(float)cos((z/length)*M_PI);
            glNormal3f(0.0f,1.0f,-slopeZ*0.5f);
            glVertex3f(currentX-ribThickness/2,y1,z);
            glVertex3f(currentX+ribThickness/2,y2,z);
        }
        glEnd();
    }

    setShellGlass();
    for(int i=0; i<numRibs-1; i++){
        float x1=startX+i*ribSpacing+ribThickness/2;
        float x2=startX+(i+1)*ribSpacing-ribThickness/2;
        glBegin(GL_QUAD_STRIP);
        for(int j=0; j<=ROOF_SEGMENTS_Z; j++){
            float z=startZ+j*(endZ-startZ)/ROOF_SEGMENTS_Z;
            float y1=getWaveHeight(x1,z);
            float y2=getWaveHeight(x2,z);
            float waveSlopeX=(float)cos((x1/width)*M_PI)*0.5f;
            float waveSlopeZ=(float)cos((z/length)*M_PI)*0.5f;
            glNormal3f(-waveSlopeX,1.0f,-waveSlopeZ);
            glVertex3f(x1,y1,z);
            glVertex3f(x2,y2,z);
        }
        glEnd();
    }
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void LuxuryWing::drawGlassWalls() {
    float baseH=1.2f;
    float panelW=4.0f;

    auto drawSideWall=[&](float xPos,float normalX){
        for(float z=0; z<length; z+=panelW){
            float zEnd=(z+panelW>length)?length:z+panelW;
            float hStart=getWaveHeight(xPos,z);
            float hEnd=getWaveHeight(xPos,zEnd);

            setConcreteBase();
            glBegin(GL_QUADS);
            glNormal3f(normalX,0,0);
            glVertex3f(xPos,0,z);        glVertex3f(xPos,0,zEnd);
            glVertex3f(xPos,baseH,zEnd); glVertex3f(xPos,baseH,z);
            glEnd();

            glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_FALSE);
            int vSegments=20;
            for(int i=0; i<vSegments; i++){
                float t1=(float)i/vSegments;
                float t2=(float)(i+1)/vSegments;
                float y1_start=baseH+t1*(hStart-baseH);
                float y2_start=baseH+t2*(hStart-baseH);
                float y1_end=baseH+t1*(hEnd-baseH);
                float y2_end=baseH+t2*(hEnd-baseH);

                float alpha;
                float specIntensity=1.0f;

                if(t1<0.3f){
                    alpha=0.6f-(t1*1.0f);
                    if(alpha<0.15f) alpha=0.15f;
                } else if(t1<0.75f){
                    alpha=0.12f;
                } else{
                    alpha=0.12f+((t1-0.75f)*1.2f);
                    specIntensity=1.0f;
                }

                GLfloat glassAmb[]={0.1f,0.15f,0.2f,alpha};
                GLfloat glassDiff[]={0.1f,0.15f,0.25f,alpha};
                GLfloat glassSpec[]={specIntensity,specIntensity,specIntensity,1.0f};

                glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT,glassAmb);
                glMaterialfv(GL_FRONT_AND_BACK,GL_DIFFUSE,glassDiff);
                glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR,glassSpec);
                glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,100.0f);

                glBegin(GL_QUADS); glNormal3f(normalX,0,0);
                glVertex3f(xPos,y1_start,z);
                glVertex3f(xPos,y1_end,zEnd);
                glVertex3f(xPos,y2_end,zEnd);
                glVertex3f(xPos,y2_start,z);
                glEnd();
            }
            glDepthMask(GL_TRUE); glDisable(GL_BLEND);
        }
        };

    drawSideWall(0.2f,1.0f);
    drawSideWall(width-0.2f,-1.0f);
}

void LuxuryWing::drawRoof() {}


void LuxuryWing::draw() {
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glPushMatrix();


    glTranslatef(posX,0.0f,posZ);
    glRotatef(rotationY,0.0f,1.0f,0.0f);

    
    glScalef(0.96f,0.96f,0.96f);

    glTranslatef(-width/2.0f,0.0f,0.0f);

    glDisable(GL_COLOR_MATERIAL);
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);
    glEnable(GL_DEPTH_TEST);
    glColor3f(1.0f,1.0f,1.0f);

    GLfloat shellSunPos[]={20.0f,100.0f,20.0f,1.0f};
    GLfloat shellSunDiff[]={1.0f,1.0f,0.9f,1.0f};
    GLfloat shellSunSpec[]={1.0f,1.0f,1.0f,1.0f};
    GLfloat shellAmb[]={0.4f,0.4f,0.45f,1.0f};

    glLightfv(GL_LIGHT0,GL_POSITION,shellSunPos);
    glLightfv(GL_LIGHT0,GL_DIFFUSE,shellSunDiff);
    glLightfv(GL_LIGHT0,GL_SPECULAR,shellSunSpec);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,shellAmb);
    glEnable(GL_LIGHT0);


    float zFightingOffset=0.05f;

    setConcreteBase();
    glBegin(GL_QUADS); glNormal3f(0,1,0);
    glVertex3f(-2.0f,zFightingOffset,-2.0f);
    glVertex3f(-2.0f,zFightingOffset,length+2.0f);
    glVertex3f(width+2.0f,zFightingOffset,length+2.0f);
    glVertex3f(width+2.0f,zFightingOffset,-2.0f);
    glEnd();

    drawDynamicColumns();
    drawSingleShellRoof();
    drawGlassWalls();

    
    if(interior){

        glPushMatrix();
        glTranslatef(0.0f,zFightingOffset,0.0f);
        interior->draw();
        glPopMatrix();
    }

    glPopMatrix();
    glPopAttrib();
}