#include "PedestrianZones.h"
#include "GroundLevels.h"
#include <GL/freeglut.h>

PedestrianZones::PedestrianZones() {}

void PedestrianZones::draw() {
    glDisable(GL_TEXTURE_2D);
    drawWalkways();
}

void PedestrianZones::setPavementMaterial() {
    // Light Concrete / Stone Tone (0.7, 0.7, 0.7)
    // Matte finish, distinct from dark asphalt
    GLfloat matAmbient[]={0.7f,0.7f,0.7f,1.0f};
    GLfloat matDiffuse[]={0.7f,0.7f,0.7f,1.0f};
    GLfloat matSpecular[]={0.0f,0.0f,0.0f,1.0f};
    GLfloat matShininess=0.0f;

    glMaterialfv(GL_FRONT,GL_AMBIENT,matAmbient);
    glMaterialfv(GL_FRONT,GL_DIFFUSE,matDiffuse);
    glMaterialfv(GL_FRONT,GL_SPECULAR,matSpecular);
    glMaterialf(GL_FRONT,GL_SHININESS,matShininess);

    glColor3f(0.7f,0.7f,0.7f);
}

void PedestrianZones::drawWalkways() {
    setPavementMaterial();

    float yLevel=GroundLevel::PATH; // 0.07f

    // 1. Connection from Parking to Plaza (4 Cardinal Directions)
    // Road inner edge is at 110.0f. Plaza outer radius is approx 22.0f.
    // We draw straight paths from the road edge towards the center.

    float startDist=110.0f; // Road Edge
    float endDist=24.0f;    // Just outside Plaza Ring
    float pathWidth=8.0f;   // Wide main walkway

    glBegin(GL_QUADS);
    glNormal3f(0.0f,1.0f,0.0f);

    // North (+Z)
    glVertex3f(-pathWidth/2.0f,yLevel,startDist);
    glVertex3f(pathWidth/2.0f,yLevel,startDist);
    glVertex3f(pathWidth/2.0f,yLevel,endDist);
    glVertex3f(-pathWidth/2.0f,yLevel,endDist);

    // South (-Z)
    glVertex3f(-pathWidth/2.0f,yLevel,-startDist);
    glVertex3f(pathWidth/2.0f,yLevel,-startDist);
    glVertex3f(pathWidth/2.0f,yLevel,-endDist);
    glVertex3f(-pathWidth/2.0f,yLevel,-endDist);

    // East (+X)
    glVertex3f(startDist,yLevel,-pathWidth/2.0f);
    glVertex3f(startDist,yLevel,pathWidth/2.0f);
    glVertex3f(endDist,yLevel,pathWidth/2.0f);
    glVertex3f(endDist,yLevel,-pathWidth/2.0f);

    // West (-X)
    glVertex3f(-startDist,yLevel,-pathWidth/2.0f);
    glVertex3f(-startDist,yLevel,pathWidth/2.0f);
    glVertex3f(-endDist,yLevel,pathWidth/2.0f);
    glVertex3f(-endDist,yLevel,-pathWidth/2.0f);

    // 2. Perimeter Walkway (Inner Ring alongside Road)
    // A sidewalk running parallel to the road loop
    float sideWalkWidth=6.0f;
    float outer=110.0f;
    float inner=outer-sideWalkWidth;

    // North Strip
    glVertex3f(-outer,yLevel,-outer);
    glVertex3f(outer,yLevel,-outer);
    glVertex3f(outer,yLevel,-inner);
    glVertex3f(-outer,yLevel,-inner);

    // South Strip
    glVertex3f(-outer,yLevel,inner);
    glVertex3f(outer,yLevel,inner);
    glVertex3f(outer,yLevel,outer);
    glVertex3f(-outer,yLevel,outer);

    // East Strip (between N/S strips)
    glVertex3f(inner,yLevel,-inner);
    glVertex3f(outer,yLevel,-inner);
    glVertex3f(outer,yLevel,inner);
    glVertex3f(inner,yLevel,inner);

    // West Strip
    glVertex3f(-outer,yLevel,-inner);
    glVertex3f(-inner,yLevel,-inner);
    glVertex3f(-inner,yLevel,inner);
    glVertex3f(-outer,yLevel,inner);

    glEnd();
}