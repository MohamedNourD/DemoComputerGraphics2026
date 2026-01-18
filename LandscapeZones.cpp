#include "LandscapeZones.h"
#include "GroundLevels.h"
#include <GL/freeglut.h>

LandscapeZones::LandscapeZones() {}

void LandscapeZones::draw() {
    glDisable(GL_TEXTURE_2D);
    drawGreenery();
}

void LandscapeZones::setGrassMaterial() {
    // Neutral, calm green (0.4, 0.55, 0.4)
    // Not too bright, matte finish
    GLfloat matAmbient[] = { 0.4f, 0.55f, 0.4f, 1.0f };
    GLfloat matDiffuse[] = { 0.4f, 0.55f, 0.4f, 1.0f };
    GLfloat matSpecular[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    GLfloat matShininess = 0.0f;

    glMaterialfv(GL_FRONT, GL_AMBIENT, matAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, matDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, matSpecular);
    glMaterialf(GL_FRONT, GL_SHININESS, matShininess);

    glColor3f(0.4f, 0.55f, 0.4f);
}

void LandscapeZones::drawGreenery() {
    setGrassMaterial();

    float yLevel = GroundLevel::LANDSCAPE; // 0.05f
    
    // Bounds
    float outerLimit = 104.0f; // Just inside the perimeter sidewalk (110 - 6)
    float innerLimit = 25.0f;  // Just outside the Plaza
    
    // We fill the 4 large quadrants defined by the main walkways
    // Walkway width is 8.0, so start filling at +/- 5.0 to leave a small gap
    float pathGap = 5.0f;

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);

    // Quadrant 1: North-East (+X, -Z)
    glVertex3f(pathGap, yLevel, -outerLimit);
    glVertex3f(outerLimit, yLevel, -outerLimit);
    glVertex3f(outerLimit, yLevel, -pathGap);
    glVertex3f(pathGap, yLevel, -pathGap);

    // Cut out the inner plaza corner? 
    // Simplified: Just draw the main rects. The wings sit ON TOP of this, which is fine.
    // The strict layering ensures the buildings (Y > 0.1) draw over this green (Y=0.05).
    
    // Quadrant 2: South-East (+X, +Z)
    glVertex3f(pathGap, yLevel, pathGap);
    glVertex3f(outerLimit, yLevel, pathGap);
    glVertex3f(outerLimit, yLevel, outerLimit);
    glVertex3f(pathGap, yLevel, outerLimit);

    // Quadrant 3: South-West (-X, +Z)
    glVertex3f(-outerLimit, yLevel, pathGap);
    glVertex3f(-pathGap, yLevel, pathGap);
    glVertex3f(-pathGap, yLevel, outerLimit);
    glVertex3f(-outerLimit, yLevel, outerLimit);

    // Quadrant 4: North-West (-X, -Z)
    glVertex3f(-outerLimit, yLevel, -outerLimit);
    glVertex3f(-pathGap, yLevel, -outerLimit);
    glVertex3f(-pathGap, yLevel, -pathGap);
    glVertex3f(-outerLimit, yLevel, -pathGap);

    glEnd();
}