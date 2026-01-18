#include "CeremonialAxis.h"
#include "Material.h"
#include <GL/freeglut.h>

CeremonialAxis::CeremonialAxis() {}

void CeremonialAxis::draw() {
    drawPath();
    drawStaircase();
}

void CeremonialAxis::drawPath() {
    Material::apply(MAT_CONCRETE);
    glColor3f(0.85f,0.82f,0.80f);

    float width=10.0f;
    // Start far out (+Z) and come towards center
    float startZ=50.0f;
    float endZ=32.0f; // Stop before stairs

    glBegin(GL_QUADS);
    glNormal3f(0.0f,1.0f,0.0f);
    glVertex3f(-width/2,0.2f,startZ);
    glVertex3f(width/2,0.2f,startZ);
    glVertex3f(width/2,0.2f,endZ);
    glVertex3f(-width/2,0.2f,endZ);
    glEnd();
}

void CeremonialAxis::drawStaircase() {
    // Bridges from Path (32) into Rotunda (Radius 28)
    // We enter at Z axis (Angle 0)

    float startZ=32.0f;
    float endZ=25.0f; // Enter inside the core
    float startY=0.2f;
    float endY=2.0f; // Rise up
    float width=10.0f;

    int steps=12;
    float stepLen=(startZ-endZ)/steps;
    float stepRise=(endY-startY)/steps;

    Material::apply(MAT_DARK_ACCENT);
    glColor3f(0.2f,0.2f,0.2f);

    for(int i=0; i<steps; ++i){
        float zBack=startZ-(i*stepLen);
        float zFront=startZ-((i+1)*stepLen);
        float yBottom=startY+(i*stepRise);
        float yTop=startY+((i+1)*stepRise);

        // Tread
        glBegin(GL_QUADS);
        glNormal3f(0.0f,1.0f,0.0f);
        glVertex3f(-width/2,yTop,zBack);
        glVertex3f(width/2,yTop,zBack);
        glVertex3f(width/2,yTop,zFront);
        glVertex3f(-width/2,yTop,zFront);
        glEnd();

        // Riser
        glBegin(GL_QUADS);
        glNormal3f(0.0f,0.0f,1.0f);
        glVertex3f(-width/2,yBottom,zFront); // Fix normals for risers facing +Z
        glVertex3f(width/2,yBottom,zFront);
        glVertex3f(width/2,yTop,zFront);
        glVertex3f(-width/2,yTop,zFront);
        glEnd();
    }
}