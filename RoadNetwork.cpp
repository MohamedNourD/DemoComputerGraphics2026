#include "RoadNetwork.h"
#include "GroundLevels.h"
#include <GL/freeglut.h>

RoadNetwork::RoadNetwork() {}

void RoadNetwork::draw() {
    glDisable(GL_TEXTURE_2D);
    drawLoop();
    drawMarkings();
}

void RoadNetwork::setAsphaltMaterial() {
    GLfloat matAmbient[]={0.15f,0.15f,0.15f,1.0f};
    GLfloat matDiffuse[]={0.15f,0.15f,0.15f,1.0f};
    GLfloat matSpecular[]={0.0f,0.0f,0.0f,1.0f};
    GLfloat matShininess=0.0f;

    glMaterialfv(GL_FRONT,GL_AMBIENT,matAmbient);
    glMaterialfv(GL_FRONT,GL_DIFFUSE,matDiffuse);
    glMaterialfv(GL_FRONT,GL_SPECULAR,matSpecular);
    glMaterialf(GL_FRONT,GL_SHININESS,matShininess);

    glColor3f(0.15f,0.15f,0.15f);
}

void RoadNetwork::setMarkingMaterial() {
    GLfloat matAmbient[]={0.9f,0.9f,0.9f,1.0f};
    GLfloat matDiffuse[]={0.9f,0.9f,0.9f,1.0f};
    GLfloat matSpecular[]={0.0f,0.0f,0.0f,1.0f};
    GLfloat matShininess=0.0f;

    glMaterialfv(GL_FRONT,GL_AMBIENT,matAmbient);
    glMaterialfv(GL_FRONT,GL_DIFFUSE,matDiffuse);
    glMaterialfv(GL_FRONT,GL_SPECULAR,matSpecular);
    glMaterialf(GL_FRONT,GL_SHININESS,matShininess);

    glColor3f(0.9f,0.9f,0.9f);
}

void RoadNetwork::drawLoop() {
    setAsphaltMaterial();

    float yLevel=GroundLevel::ROAD;

    // UPDATED: Widened dimensions to clear the buildings
    float innerDim=110.0f;
    float outerDim=130.0f;

    glBegin(GL_QUADS);
    glNormal3f(0.0f,1.0f,0.0f);

    glVertex3f(-outerDim,yLevel,-outerDim);
    glVertex3f(outerDim,yLevel,-outerDim);
    glVertex3f(outerDim,yLevel,-innerDim);
    glVertex3f(-outerDim,yLevel,-innerDim);

    glVertex3f(-outerDim,yLevel,innerDim);
    glVertex3f(outerDim,yLevel,innerDim);
    glVertex3f(outerDim,yLevel,outerDim);
    glVertex3f(-outerDim,yLevel,outerDim);

    glVertex3f(-outerDim,yLevel,-innerDim);
    glVertex3f(-innerDim,yLevel,-innerDim);
    glVertex3f(-innerDim,yLevel,innerDim);
    glVertex3f(-outerDim,yLevel,innerDim);

    glVertex3f(innerDim,yLevel,-innerDim);
    glVertex3f(outerDim,yLevel,-innerDim);
    glVertex3f(outerDim,yLevel,innerDim);
    glVertex3f(innerDim,yLevel,innerDim);
    glEnd();
}

void RoadNetwork::drawMarkings() {
    setMarkingMaterial();

    float yLevel=GroundLevel::ROAD+0.001f;

    // UPDATED: Center line adjusted to new road width ((110+130)/2 = 120)
    float centerLine=120.0f;

    float markLen=4.0f;
    float gapLen=4.0f;
    float width=0.5f;

    glBegin(GL_QUADS);
    glNormal3f(0.0f,1.0f,0.0f);

    for(float x=-centerLine; x<centerLine; x+=(markLen+gapLen)){
        glVertex3f(x,yLevel,-centerLine-width);
        glVertex3f(x+markLen,yLevel,-centerLine-width);
        glVertex3f(x+markLen,yLevel,-centerLine+width);
        glVertex3f(x,yLevel,-centerLine+width);

        glVertex3f(x,yLevel,centerLine-width);
        glVertex3f(x+markLen,yLevel,centerLine-width);
        glVertex3f(x+markLen,yLevel,centerLine+width);
        glVertex3f(x,yLevel,centerLine+width);
    }

    for(float z=-centerLine; z<centerLine; z+=(markLen+gapLen)){
        glVertex3f(-centerLine-width,yLevel,z);
        glVertex3f(-centerLine+width,yLevel,z);
        glVertex3f(-centerLine+width,yLevel,z+markLen);
        glVertex3f(-centerLine-width,yLevel,z+markLen);

        glVertex3f(centerLine-width,yLevel,z);
        glVertex3f(centerLine+width,yLevel,z);
        glVertex3f(centerLine+width,yLevel,z+markLen);
        glVertex3f(centerLine-width,yLevel,z+markLen);
    }
    glEnd();
}