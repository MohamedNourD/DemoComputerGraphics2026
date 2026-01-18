#include "Rotunda.h"
#include "Material.h"
#include <GL/freeglut.h>
#include <cmath>
#include <algorithm>
#include <vector>
#include "UrbanTitan.h"
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

float normalizeAng(float a) {
    while(a>M_PI) a-=2.0f*M_PI;
    while(a<-M_PI) a+=2.0f*M_PI;
    return a;
}

Rotunda::Rotunda(float r,float h,float thick)
    : radiusOuter(r),radiusInner(r-thick),height(h),segments(180)
{
    rCore=radiusInner*0.25f;
    rCirculation=radiusInner*0.85f;
    rThreshold=radiusInner;
    platformRotation=0.0f;

    interiorDesign=new RotundaInterior(radiusInner);
    lightingSystem=new RotundaLighting(radiusOuter,height);
}

Rotunda::~Rotunda() {
    if(interiorDesign){
        delete interiorDesign;
        interiorDesign=nullptr;
    }
    if(lightingSystem){
        delete lightingSystem;
        lightingSystem=nullptr;
    }
}

bool Rotunda::isDoorwayAngle(float angle) {
    float rad=(float)M_PI/180.0f;
    float doorWidth=0.28f;
    float mainDoorWidth=0.45f;

    float angMain=0.0f;
    float angSport=60.0f*rad;
    float angUrban=-60.0f*rad;
    float angEco=120.0f*rad;
    float angLuxury=-120.0f*rad;

    if(std::abs(angle-angMain)<mainDoorWidth) return true;
    if(std::abs(normalizeAng(angle-angSport))<doorWidth) return true;
    if(std::abs(normalizeAng(angle-angUrban))<doorWidth) return true;
    if(std::abs(normalizeAng(angle-angEco))<doorWidth) return true;
    if(std::abs(normalizeAng(angle-angLuxury))<doorWidth) return true;

    return false;
}


bool Rotunda::checkCollision(float x,float z) {
    float dist=sqrt(x*x+z*z);
    float angle=atan2(x,z);

    if(dist<rThreshold-0.5f){
        return false;
    }

    if(isDoorwayAngle(angle)){
        return false; 
    }

    return true;
}

void Rotunda::setupInteriorLighting() {
    GLfloat lightPos[]={0.0f,height-2.0f,0.0f,1.0f};
    GLfloat lightAmb[]={0.3f,0.3f,0.3f,1.0f};
    GLfloat lightDiff[]={0.9f,0.85f,0.8f,1.0f};
    GLfloat lightSpec[]={1.0f,1.0f,1.0f,1.0f};
    GLfloat spotDir[]={0.0f,-1.0f,0.0f};

    glEnable(GL_LIGHT1);
    glLightfv(GL_LIGHT1,GL_POSITION,lightPos);
    glLightfv(GL_LIGHT1,GL_AMBIENT,lightAmb);
    glLightfv(GL_LIGHT1,GL_DIFFUSE,lightDiff);
    glLightfv(GL_LIGHT1,GL_SPECULAR,lightSpec);
    glLightf(GL_LIGHT1,GL_SPOT_CUTOFF,60.0f);
    glLightf(GL_LIGHT1,GL_SPOT_EXPONENT,10.0f);
    glLightfv(GL_LIGHT1,GL_SPOT_DIRECTION,spotDir);
}

void Rotunda::drawCentralPlatform() {
    
    float step=2.0f*M_PI/segments;
    float Y_BASE=0.04f;

    Material::apply(MAT_FLOOR_MATTE);
    glColor3f(0.6f,0.6f,0.65f);

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f,1.0f,0.0f);
    glVertex3f(0.0f,Y_BASE,0.0f);
    for(int i=0; i<=segments; ++i){
        float a=i*step;
        glVertex3f(rCore*sin(a),Y_BASE,rCore*cos(a));
    }
    glEnd();
}

void Rotunda::drawInternalFloor() {
    float Y_BASE=0.04f;
    float Y_OVERLAY=0.1f;

    float step=2.0f*M_PI/segments;
    float rad=(float)M_PI/180.0f;

    float angSport=60.0f*rad,angUrban=-60.0f*rad;
    float angEco=120.0f*rad,angLuxury=-120.0f*rad,angMain=0.0f;
    float rayWidthWing=0.22f,rayWidthMain=0.40f;

    Material::apply(MAT_FLOOR_MATTE);
    glColor3f(0.6f,0.6f,0.65f);

    glBegin(GL_QUADS);
    glNormal3f(0.0f,1.0f,0.0f);
    for(int i=0; i<segments; ++i){
        float a1=i*step;
        float a2=(i+1)*step;
        float sin1=sin(a1),cos1=cos(a1),sin2=sin(a2),cos2=cos(a2);
        glVertex3f(rCore*sin1,Y_BASE,rCore*cos1);
        glVertex3f(rCore*sin2,Y_BASE,rCore*cos2);
        glVertex3f(rThreshold*sin2,Y_BASE,rThreshold*cos2);
        glVertex3f(rThreshold*sin1,Y_BASE,rThreshold*cos1);
    }
    glEnd();

    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-2.0f,-2.0f);

    glBegin(GL_QUADS);
    glNormal3f(0.0f,1.0f,0.0f);
    for(int i=0; i<segments; ++i){
        float a1=i*step;
        float a2=(i+1)*step;
        float mid=normalizeAng((a1+a2)/2.0f);
        bool isPath=false;
        if(std::abs(mid-angMain)<rayWidthMain) isPath=true;
        if(std::abs(normalizeAng(mid-angSport))<rayWidthWing) isPath=true;
        if(std::abs(normalizeAng(mid-angUrban))<rayWidthWing) isPath=true;
        if(std::abs(normalizeAng(mid-angEco))<rayWidthWing) isPath=true;
        if(std::abs(normalizeAng(mid-angLuxury))<rayWidthWing) isPath=true;

        if(isPath){
            Material::apply(MAT_METAL);
            glColor3f(0.75f,0.75f,0.8f);
            float sin1=sin(a1),cos1=cos(a1),sin2=sin(a2),cos2=cos(a2);
            glVertex3f(rCore*sin1,Y_OVERLAY,rCore*cos1);
            glVertex3f(rCore*sin2,Y_OVERLAY,rCore*cos2);
            glVertex3f(rThreshold*sin2,Y_OVERLAY,rThreshold*cos2);
            glVertex3f(rThreshold*sin1,Y_OVERLAY,rThreshold*cos1);
        }
    }
    glEnd();
    glDisable(GL_POLYGON_OFFSET_FILL);
}

void Rotunda::drawBalustrades() {
    
}

void Rotunda::drawStructuralWalls(float baseH) {
    float step=2.0f*M_PI/segments;
    float rad=(float)M_PI/180.0f;
    float angSport=60.0f*rad,angUrban=-60.0f*rad,angEco=120.0f*rad,angLuxury=-120.0f*rad,angMain=0.0f;
    float wingGap=0.22f,mainGap=0.40f;

    for(int i=0; i<segments; ++i){
        float a1=i*step,a2=(i+1)*step,mid=normalizeAng((a1+a2)/2.0f);
        if(std::abs(mid-angMain)<mainGap) continue;
        if(std::abs(normalizeAng(mid-angSport))<wingGap||std::abs(normalizeAng(mid-angUrban))<wingGap||
            std::abs(normalizeAng(mid-angEco))<wingGap||std::abs(normalizeAng(mid-angLuxury))<wingGap) continue;

        float dSport=std::abs(normalizeAng(mid-angSport)),dUrban=std::abs(normalizeAng(mid-angUrban));
        float dLux=std::abs(normalizeAng(mid-angLuxury)),dEco=std::abs(normalizeAng(mid-angEco));
        float minD=std::min({dSport,dUrban,dLux,dEco});

        float r,g,b;
        bool isWingZone=(minD<0.4f);
        if(minD==dSport&&isWingZone){ r=0.8f; g=0.1f; b=0.1f; } else if(minD==dUrban&&isWingZone){ r=0.3f; g=0.3f; b=0.35f; } else if(minD==dLux&&isWingZone){ r=0.85f; g=0.65f; b=0.13f; } else if(minD==dEco&&isWingZone){ r=0.9f; g=0.9f; b=0.9f; } else{ r=0.6f; g=0.6f; b=0.65f; }

        // رسم الزجاج فقط
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        Material::apply(MAT_ROTUNDA_GLASS);
        glColor4f(r*0.5f,g*0.5f,b*0.6f,0.25f);

        float gRad=radiusOuter-0.25f;
        float aMid=(a1+a2)/2.0f;

        glBegin(GL_QUADS);
        glNormal3f(sin(mid),0.0f,cos(mid));
        glVertex3f(gRad*sin(a1),baseH,gRad*cos(a1));
        glVertex3f(gRad*sin(aMid),baseH,gRad*cos(aMid));
        glVertex3f(gRad*sin(aMid),height,gRad*cos(aMid));
        glVertex3f(gRad*sin(a1),height,gRad*cos(a1));
        glVertex3f(gRad*sin(aMid),baseH,gRad*cos(aMid));
        glVertex3f(gRad*sin(a2),baseH,gRad*cos(a2));
        glVertex3f(gRad*sin(a2),height,gRad*cos(a2));
        glVertex3f(gRad*sin(aMid),height,gRad*cos(aMid));
        glEnd();

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
    }
}

void Rotunda::drawMainEntrance(float gapRad,float baseH) {
    float gapLinearW=radiusOuter*sin(gapRad)*2.0f;
    float frameThick=1.5f; float frameDepth=3.5f; float portalHeight=height-2.5f;

    glPushMatrix();
    glTranslatef(0.0f,0.0f,radiusOuter);
    Material::apply(MAT_DARK_ACCENT); glColor3f(0.2f,0.2f,0.22f);
    glPushMatrix(); glTranslatef(-gapLinearW/2.0f-frameThick/2.0f,portalHeight/2.0f,-frameDepth/2.0f+1.0f);
    glScalef(frameThick,portalHeight,frameDepth); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(gapLinearW/2.0f+frameThick/2.0f,portalHeight/2.0f,-frameDepth/2.0f+1.0f);
    glScalef(frameThick,portalHeight,frameDepth); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f,portalHeight+frameThick/2.0f,-frameDepth/2.0f+1.0f);
    glScalef(gapLinearW+2*frameThick+0.8f,frameThick*1.5f,frameDepth+0.5f); glutSolidCube(1.0f); glPopMatrix();

    Material::apply(MAT_METAL); glColor3f(0.85f,0.85f,0.9f);
    glPushMatrix(); glTranslatef(0.0f,portalHeight-1.5f,5.0f);
    glScalef(gapLinearW*1.6f,0.4f,10.0f); glutSolidCube(1.0f); glPopMatrix();

    glLineWidth(2.5f); glBegin(GL_LINES); glColor3f(0.1f,0.1f,0.1f);
    glVertex3f(-gapLinearW/2.0f,height,0.0f); glVertex3f(-gapLinearW*0.7f,portalHeight-1.5f,9.0f);
    glVertex3f(gapLinearW/2.0f,height,0.0f); glVertex3f(gapLinearW*0.7f,portalHeight-1.5f,9.0f);
    glEnd();
    glPopMatrix();
}

void Rotunda::drawCelestialRoof(float baseH) {
    float rOculus=radiusInner*0.35f;
    float roofPeakH=baseH+3.5f;
    float step=2.0f*M_PI/segments;
    float rad=(float)M_PI/180.0f;
    float angSport=60.0f*rad,angUrban=-60.0f*rad,angEco=120.0f*rad,angLuxury=-120.0f*rad;
    float wingInfluence=0.18f;

    Material::apply(MAT_DARK_ACCENT); glColor3f(0.2f,0.2f,0.25f);
    float oculusThick=0.5f;
    glBegin(GL_QUADS);
    for(int i=0; i<segments; ++i){
        float a1=i*step,a2=(i+1)*step;
        glNormal3f(0.0f,1.0f,0.0f);
        glVertex3f(rOculus*sin(a1),roofPeakH,rOculus*cos(a1));
        glVertex3f(rOculus*sin(a2),roofPeakH,rOculus*cos(a2));
        glVertex3f((rOculus+oculusThick)*sin(a2),roofPeakH,(rOculus+oculusThick)*cos(a2));
        glVertex3f((rOculus+oculusThick)*sin(a1),roofPeakH,(rOculus+oculusThick)*cos(a1));
    }
    glEnd();

    for(int i=0; i<segments; ++i){
        float a1=i*step; float a2=(i+1)*step;
        float mid=normalizeAng((a1+a2)/2.0f);
        float dSport=std::abs(normalizeAng(mid-angSport)),dUrban=std::abs(normalizeAng(mid-angUrban));
        float dLux=std::abs(normalizeAng(mid-angLuxury)),dEco=std::abs(normalizeAng(mid-angEco));
        float minD=std::min({dSport,dUrban,dLux,dEco});
        bool isPrimaryRib=(minD<wingInfluence);

        float r,g,b;
        if(minD==dSport&&isPrimaryRib){ r=0.8f; g=0.1f; b=0.1f; } else if(minD==dUrban&&isPrimaryRib){ r=0.3f; g=0.3f; b=0.35f; } else if(minD==dLux&&isPrimaryRib){ r=0.85f; g=0.65f; b=0.13f; } else if(minD==dEco&&isPrimaryRib){ r=0.9f; g=0.9f; b=0.9f; } else{ r=0.6f; g=0.6f; b=0.65f; }

        float ribThick=isPrimaryRib?0.25f:0.06f;
        Material::apply(MAT_METAL); glColor3f(r,g,b);
        float ribOffset=0.05f;
        float ca1=a1-ribThick/radiusOuter; float ca2=a1+ribThick/radiusOuter;
        glBegin(GL_QUADS); glNormal3f(sin(a1),0.2f,cos(a1));
        glVertex3f(radiusOuter*sin(ca1),baseH+ribOffset,radiusOuter*cos(ca1));
        glVertex3f(radiusOuter*sin(ca2),baseH+ribOffset,radiusOuter*cos(ca2));
        glVertex3f((rOculus+oculusThick)*sin(ca2),roofPeakH+ribOffset,(rOculus+oculusThick)*cos(ca2));
        glVertex3f((rOculus+oculusThick)*sin(ca1),roofPeakH+ribOffset,(rOculus+oculusThick)*cos(ca1));
        glEnd();

        glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_FALSE);
        Material::apply(MAT_ROTUNDA_GLASS);
        float alphaOuter=0.45f; float alphaInner=0.18f;
        glBegin(GL_QUADS); glNormal3f(sin(mid),0.3f,cos(mid));
        glColor4f(r*0.4f,g*0.4f,b*0.5f,alphaOuter);
        glVertex3f(radiusOuter*sin(a1),baseH,radiusOuter*cos(a1));
        glVertex3f(radiusOuter*sin(a2),baseH,radiusOuter*cos(a2));
        glColor4f(r*0.6f,g*0.6f,b*0.7f,alphaInner);
        glVertex3f((rOculus+oculusThick)*sin(a2),roofPeakH,(rOculus+oculusThick)*cos(a2));
        glVertex3f((rOculus+oculusThick)*sin(a1),roofPeakH,(rOculus+oculusThick)*cos(a1));
        glEnd(); glDepthMask(GL_TRUE); glDisable(GL_BLEND);
    }
}

void Rotunda::drawCrownRing(float baseH,float topH) {
    float step=2.0f*M_PI/segments;
    Material::apply(MAT_METAL); glColor3f(0.9f,0.9f,0.95f);
    float floatH=baseH; float floatTop=topH; float floatRad=radiusOuter+0.6f;

    glBegin(GL_QUADS);
    for(int i=0; i<segments; i+=2){
        float a1=i*step; float a2=(i+1)*step;
        glNormal3f(sin(a1),0.0f,cos(a1));
        glVertex3f(floatRad*sin(a1),floatH,floatRad*cos(a1));
        glVertex3f(floatRad*sin(a2),floatH,floatRad*cos(a2));
        glVertex3f(floatRad*sin(a2),floatTop,floatRad*cos(a2));
        glVertex3f(floatRad*sin(a1),floatTop,floatRad*cos(a1));
    }
    glEnd();
}
void Rotunda::drawRotatingPlatform() {
    float platformRadius=rCore*2.0f;   // أكبر قليلاً
    float platformHeight=0.25f;
    float baseY=0.48f;

    glPushMatrix();
    glTranslatef(0.0f,baseY,0.0f);

    // جسم الصحن الدائري
    Material::apply(MAT_METAL);
    glColor3f(0.9f,0.9f,0.95f);

    glPushMatrix();
    glRotatef(-90.0f,1,0,0); // cylinder upright
    glutSolidCylinder(platformRadius,platformHeight,96,1);
    glPopMatrix();

    //// حافة خارجية أنيقة
    //Material::apply(MAT_DARK_ACCENT);
    //glColor3f(0.15f,0.15f,0.18f);
    //glTranslatef(0.0f,platformHeight,0.0f);
    //glutSolidTorus(0.04f,platformRadius,24,96);

    glPopMatrix();
}


void Rotunda::draw() {
    float baseH=1.0f;
    float step=2.0f*M_PI/segments;
    float mainGap=0.40f;
    platformRotation+=0.15f;
    if(platformRotation>360.0f) platformRotation-=360.0f;

    if(lightingSystem){
        lightingSystem->setupLights();
    }
   
    drawCentralPlatform(); 
    drawInternalFloor();
    drawBalustrades();

    Material::apply(MAT_DARK_ACCENT); glColor3f(0.15f,0.15f,0.15f);
    glBegin(GL_QUADS);
    for(int i=0; i<segments; ++i){
        float a1=i*step,a2=(i+1)*step,mid=normalizeAng((a1+a2)/2.0f);
        if(std::abs(mid)<0.35f) continue;
        glNormal3f(sin(a1),0.0f,cos(a1));
        glVertex3f(radiusOuter*sin(a1),0.0f,radiusOuter*cos(a1));
        glVertex3f(radiusOuter*sin(a2),0.0f,radiusOuter*cos(a2));
        glVertex3f(radiusOuter*sin(a2),baseH,radiusOuter*cos(a2));
        glVertex3f(radiusOuter*sin(a1),baseH,radiusOuter*cos(a1));
        glNormal3f(0.0f,1.0f,0.0f);
        glVertex3f(radiusOuter*sin(a1),baseH,radiusOuter*cos(a1));
        glVertex3f(radiusOuter*sin(a2),baseH,radiusOuter*cos(a2));
        glVertex3f(radiusInner*sin(a2),baseH,radiusInner*cos(a2));
        glVertex3f(radiusInner*sin(a1),baseH,radiusInner*cos(a1));
    }
    glEnd();

    drawStructuralWalls(baseH);
    drawMainEntrance(mainGap,baseH);

    drawCelestialRoof(height);
    drawCrownRing(height,height+2.5f);

if(interiorDesign){
    glPushMatrix();

    // 1. مركز القاعة
    glTranslatef(0.0f, 0.15f, 0.0f);

    // 2. دوران المنصة
    glRotatef(platformRotation, 0, 1, 0);

    // 3. رسم المنصة نفسها
    drawRotatingPlatform();

    glTranslatef(0.0f,0.45f,0.0f);

    glScalef(1.5f,1.5f,1.5f);


    setupInteriorLighting();

    interiorDesign->getCar().draw(0.0f,0.0f,0.0f,0.0f);


    glPopMatrix();
}


}