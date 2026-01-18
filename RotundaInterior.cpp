#include "RotundaInterior.h"
#include "Material.h"
#include <GL/freeglut.h>
#include <cmath>

#include "UrbanTitan.h" 
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
RotundaInterior::RotundaInterior(float radius)
    : mainRadius(radius),
    myCar(0,0,0,0.6f,0.0f,0.0f) {
    rVoid=radius*0.35f;
    rPathInner=rVoid+0.5f;
    rPathOuter=radius*0.80f;
    rAnchor=radius*0.75f;
}
Car& RotundaInterior::getCar() {
    return myCar;
}
void RotundaInterior::drawVoidBoundary() {
    Material::apply(MAT_DARK_ACCENT);
    float step=2.0f*M_PI/72.0f;

    // —›⁄‰«Â« · ’»Õ 12 ”„
    float Y_INTERIOR=0.12f;

    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-3.0f,-3.0f); // √Ê·ÊÌ… ﬁ’ÊÏ

    glBegin(GL_QUAD_STRIP);
    for(int i=0; i<=72; ++i){
        float angle=i*step;
        glNormal3f(0.0f,1.0f,0.0f);
        glVertex3f((rVoid-0.3f)*sin(angle),Y_INTERIOR,(rVoid-0.3f)*cos(angle));
        glVertex3f((rVoid+0.3f)*sin(angle),Y_INTERIOR,(rVoid+0.3f)*cos(angle));
    }
    glEnd();
    glDisable(GL_POLYGON_OFFSET_FILL);
}

void RotundaInterior::drawVerticalFins() {
    Material::apply(MAT_METAL);
    float finHeight=8.0f;
    float finWidth=0.4f;
    int numFins=8;

    for(int i=0; i<numFins; ++i){
        float angle=i*(2.0f*M_PI/numFins);
        angle+=((float)M_PI/4.0f);

        glPushMatrix();
        glRotatef(angle*180.0f/(float)M_PI,0,1,0);
        glTranslatef(0,0,rVoid);

        glPushMatrix();
        glScalef(finWidth,finHeight,finWidth*0.2f);
        glTranslatef(0,0.5f,0);
        glutSolidCube(1.0f);
        glPopMatrix();

        glPopMatrix();
    }
}

void RotundaInterior::drawOrientationAnchors() {
    Material::apply(MAT_CONCRETE);

    for(int i=0; i<4; ++i){
        float angle=i*((float)M_PI/2.0f);

        glPushMatrix();
        glRotatef(angle*180.0f/(float)M_PI,0,1,0);
        glTranslatef(0,0,rAnchor);

        glPushMatrix();
        glScalef(6.0f,0.25f,4.0f);
        glTranslatef(0,0.5f,0);
        glutSolidCube(1.0f);
        glPopMatrix();

        Material::apply(MAT_METAL);
        glPushMatrix();
        glScalef(6.2f,0.15f,4.2f);
        glTranslatef(0,0.5f,0);
        glutSolidCube(1.0f);
        glPopMatrix();

        glPopMatrix();
    }
}

void RotundaInterior::drawCirculationRing() {
    Material::apply(MAT_METAL);
    float step=2.0f*M_PI/72.0f;
    glLineWidth(2.0f);

    float Y_LINES=0.15f;

    glBegin(GL_LINES);
    for(int i=0; i<72; ++i){
        float angle=i*step;
        glVertex3f(rPathInner*sin(angle),Y_LINES,rPathInner*cos(angle));
        glVertex3f(rPathInner*sin(angle+step),Y_LINES,rPathInner*cos(angle+step));

        glVertex3f(rPathOuter*sin(angle),Y_LINES,rPathOuter*cos(angle));
        glVertex3f(rPathOuter*sin(angle+step),Y_LINES,rPathOuter*cos(angle+step));
    }
    glEnd();
}


void RotundaInterior::draw() {
    drawVoidBoundary();
    drawVerticalFins();
    drawOrientationAnchors();
  //  drawCirculationRing();
}