#include "AccessRoads.h"
#include "GroundLevels.h"
#include "Material.h"
#include <GL/freeglut.h>

AccessRoads::AccessRoads() {
    // FIXED: Initialize member variable here
    yLevel=GroundLevel::ROAD;
}

void AccessRoads::draw() {
    Material::apply(MAT_ROAD);

    // Use the initialized member variable

    glBegin(GL_QUADS);
    glNormal3f(0.0f,1.0f,0.0f);

    // Main Entrance
    float entryWidth=18.0f;
    float entryZStart=125.0f;
    float entryZEnd=50.0f;
    glVertex3f(-entryWidth/2.0f,yLevel,entryZStart);
    glVertex3f(entryWidth/2.0f,yLevel,entryZStart);
    glVertex3f(entryWidth/2.0f,yLevel,entryZEnd);
    glVertex3f(-entryWidth/2.0f,yLevel,entryZEnd);

    // Service Access
    float serviceWidth=12.0f;
    float serviceZStart=-125.0f;
    float serviceZEnd=-70.0f;
    glVertex3f(-serviceWidth/2.0f,yLevel,serviceZStart);
    glVertex3f(serviceWidth/2.0f,yLevel,serviceZStart);
    glVertex3f(serviceWidth/2.0f,yLevel,serviceZEnd);
    glVertex3f(-serviceWidth/2.0f,yLevel,serviceZEnd);

    glEnd();
}