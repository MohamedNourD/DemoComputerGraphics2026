#include "PlazaLayout.h"
#include "Material.h" // تأكد من المسار
#include <GL/freeglut.h>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
static const float Y_PLAZA_BASE=0.08f;
static const float Y_PLAZA_MARK=0.085f;
static const float Y_FORECOURT=0.10f;

PlazaLayout::PlazaLayout() {}

void PlazaLayout::draw() {
    drawRing();
    drawPaths();
    drawForecourt();
}

void PlazaLayout::drawRing() {
    float innerRadius=14.5f;
    float outerRadius=22.0f;
    int segments=72;

    // 1. Plaza Surface (Concrete)
    Material::apply(MAT_CONCRETE);
    // 🔥 FIX: لون رمادي فاتح للساحة
    glColor3f(0.7f,0.7f,0.75f);

    glBegin(GL_QUAD_STRIP);
    for(int i=0; i<=segments; ++i){
        float angle=(float)i*(2.0f*(float)M_PI)/(float)segments;
        float c=cosf(angle);
        float s=sinf(angle);

        glNormal3f(0.0f,1.0f,0.0f);
        glVertex3f(innerRadius*c,Y_PLAZA_BASE,innerRadius*s);
        glVertex3f(outerRadius*c,Y_PLAZA_BASE,outerRadius*s);
    }
    glEnd();

    // 2. The Edge (Dark Curb)
    Material::apply(MAT_DARK_ACCENT);
    glColor3f(0.2f,0.2f,0.2f);

    float edgeWidth=0.5f;
    glBegin(GL_QUAD_STRIP);
    for(int i=0; i<=segments; ++i){
        float angle=(float)i*(2.0f*(float)M_PI)/(float)segments;
        float c=cosf(angle);
        float s=sinf(angle);

        glNormal3f(0.0f,1.0f,0.0f);
        glVertex3f((outerRadius-edgeWidth)*c,Y_PLAZA_MARK,(outerRadius-edgeWidth)*s);
        glVertex3f(outerRadius*c,Y_PLAZA_MARK,outerRadius*s);
    }
    glEnd();
}

void PlazaLayout::drawPaths() {
    // الزوايا الخاصة بالأجنحة
    float angles[]={60.0f,-60.0f,120.0f,-120.0f};
    float lengths[]={8.0f,8.0f,14.0f,14.0f};
    float wStart=9.0f;
    float wEnd=6.0f;

    for(int i=0; i<4; i++){
        glPushMatrix();
        glRotatef(angles[i],0.0f,1.0f,0.0f);
        glTranslatef(0.0f,0.0f,21.5f); // Start from outer ring

        // 1. Path Body
        Material::apply(MAT_CONCRETE);
        glColor3f(0.7f,0.7f,0.75f); // Match Plaza Color

        glBegin(GL_QUADS);
        glNormal3f(0.0f,1.0f,0.0f);
        glVertex3f(-wStart/2.0f,Y_PLAZA_BASE,0.0f);
        glVertex3f(wStart/2.0f,Y_PLAZA_BASE,0.0f);
        glVertex3f(wEnd/2.0f,Y_PLAZA_BASE,lengths[i]);
        glVertex3f(-wEnd/2.0f,Y_PLAZA_BASE,lengths[i]);
        glEnd();

        // 2. Guide Line (White Strip)
        Material::apply(MAT_MARKING);
        glColor3f(1.0f,1.0f,1.0f);

        float markW=0.4f;
        glBegin(GL_QUADS);
        glNormal3f(0.0f,1.0f,0.0f);
        glVertex3f(-markW/2.0f,Y_PLAZA_MARK,0.0f);
        glVertex3f(markW/2.0f,Y_PLAZA_MARK,0.0f);
        glVertex3f(markW/2.0f,Y_PLAZA_MARK,lengths[i]);
        glVertex3f(-markW/2.0f,Y_PLAZA_MARK,lengths[i]);
        glEnd();

        glPopMatrix();
    }
}

void PlazaLayout::drawForecourt() {
    // 1. Forecourt Slab (Slightly raised entrance)
    Material::apply(MAT_CONCRETE);
    glColor3f(0.75f,0.75f,0.8f); // Slightly lighter/cleaner

    float width=18.0f;
    float startZ=18.0f;
    float endZ=38.0f;

    glBegin(GL_QUADS);
    glNormal3f(0.0f,1.0f,0.0f);
    glVertex3f(-width/2.0f,Y_FORECOURT,startZ);
    glVertex3f(width/2.0f,Y_FORECOURT,startZ);
    glVertex3f(width/2.0f,Y_FORECOURT,endZ);
    glVertex3f(-width/2.0f,Y_FORECOURT,endZ);
    glEnd();
}