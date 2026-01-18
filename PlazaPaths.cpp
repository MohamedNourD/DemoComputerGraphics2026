#include "PlazaPaths.h"
#include "GroundLevels.h" // Critical for Layering
#include "Material.h"
#include <GL/freeglut.h>

PlazaPaths::PlazaPaths() {}

void PlazaPaths::drawRadialPath(float angleDeg,float length,float w0,float w1) {
    glPushMatrix();
    glRotatef(angleDeg,0.0f,1.0f,0.0f);

    float yPath=GroundLevel::PATH;

    glTranslatef(0.0f,0.0f,21.5f);

    Material::apply(MAT_CONCRETE); // Lighter concrete for paths

    glBegin(GL_QUADS);
    glNormal3f(0.0f,1.0f,0.0f);
    glVertex3f(-w0/2.0f,yPath,0.0f);
    glVertex3f(w0/2.0f,yPath,0.0f);
    glVertex3f(w1/2.0f,yPath,length);
    glVertex3f(-w1/2.0f,yPath,length);
    glEnd();

    // A thin strip down the center
    float yMark=GroundLevel::MARKING;
    float markW=0.4f; // Very thin, human scale

    Material::apply(MAT_MARKING); // Bright/White

    glBegin(GL_QUADS);
    glNormal3f(0.0f,1.0f,0.0f);
    glVertex3f(-markW/2.0f,yMark,0.0f);
    glVertex3f(markW/2.0f,yMark,0.0f);
    glVertex3f(markW/2.0f,yMark,length);
    glVertex3f(-markW/2.0f,yMark,length);
    glEnd();

    glPopMatrix();
}

void PlazaPaths::draw() {
    // Draw paths connecting Rotunda to the 4 Wings
    // Angles aligned with your specific wing layout
    drawRadialPath(60.0f,8.0f,9.0f,6.0f);
    drawRadialPath(-60.0f,8.0f,9.0f,6.0f);
    drawRadialPath(120.0f,14.0f,9.0f,6.0f);
    drawRadialPath(-120.0f,14.0f,9.0f,6.0f);
}