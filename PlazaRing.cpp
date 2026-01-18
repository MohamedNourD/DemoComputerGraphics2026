#include "PlazaRing.h"
#include "GroundLevels.h"
#include "Material.h"
#include <GL/freeglut.h>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

PlazaRing::PlazaRing(): innerRadius(14.5f),outerRadius(22.0f),segments(72) {}

void PlazaRing::draw() {
    // 1. Plaza Surface
    Material::apply(MAT_CONCRETE);
    float yPlaza=GroundLevel::PLAZA;

    glBegin(GL_QUAD_STRIP);
    for(int i=0; i<=segments; ++i){
        float angle=(float)i*(2.0f*(float)M_PI)/(float)segments;
        float c=cosf(angle);
        float s=sinf(angle);

        glNormal3f(0.0f,1.0f,0.0f);
        glVertex3f(innerRadius*c,yPlaza,innerRadius*s);
        glVertex3f(outerRadius*c,yPlaza,outerRadius*s);
    }
    glEnd();

    // 2. The Edge (Curb Definition) - NEW
    // A dark, solid boundary acting as the physical edge
    Material::apply(MAT_DARK_ACCENT);
    float yEdge=GroundLevel::EDGE;
    float edgeWidth=0.5f;

    glBegin(GL_QUAD_STRIP);
    for(int i=0; i<=segments; ++i){
        float angle=(float)i*(2.0f*(float)M_PI)/(float)segments;
        float c=cosf(angle);
        float s=sinf(angle);

        glNormal3f(0.0f,1.0f,0.0f);
        // Draw slightly inside the outer radius to frame the plaza
        glVertex3f((outerRadius-edgeWidth)*c,yEdge,(outerRadius-edgeWidth)*s);
        glVertex3f(outerRadius*c,yEdge,outerRadius*s);
    }
    glEnd();

    // 3. The Marking (Paint) - OVERLAY
    // Thin white line sitting exactly on top of the dark edge for contrast
    Material::apply(MAT_MARKING);
    float yMark=GroundLevel::MARKING;
    float markWidth=0.2f; // Thinner than the edge

    glBegin(GL_QUAD_STRIP);
    for(int i=0; i<=segments; ++i){
        float angle=(float)i*(2.0f*(float)M_PI)/(float)segments;
        float c=cosf(angle);
        float s=sinf(angle);
        glNormal3f(0.0f,1.0f,0.0f);
        glVertex3f((outerRadius-markWidth)*c,yMark,(outerRadius-markWidth)*s);
        glVertex3f(outerRadius*c,yMark,outerRadius*s);
    }
    glEnd();
}