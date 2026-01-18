#include "PrimaryRoadLoop.h"
#include "GroundLevels.h"
#include "Material.h"
#include <GL/freeglut.h>

PrimaryRoadLoop::PrimaryRoadLoop() {
    innerDim=159.0f;
    roadWidth=40.0f;
}

void PrimaryRoadLoop::draw() {
    // 1. Main Asphalt Surface
    Material::apply(MAT_ROAD);
    float outerDim=innerDim+roadWidth;
    float yLevel=GroundLevel::ROAD;

    glBegin(GL_QUADS);
    glNormal3f(0.0f,1.0f,0.0f);
    // North
    glVertex3f(-outerDim,yLevel,-outerDim); glVertex3f(outerDim,yLevel,-outerDim);
    glVertex3f(outerDim,yLevel,-innerDim); glVertex3f(-outerDim,yLevel,-innerDim);
    // South
    glVertex3f(-outerDim,yLevel,innerDim);  glVertex3f(outerDim,yLevel,innerDim);
    glVertex3f(outerDim,yLevel,outerDim);  glVertex3f(-outerDim,yLevel,outerDim);
    // East
    glVertex3f(innerDim,yLevel,-innerDim); glVertex3f(outerDim,yLevel,-innerDim);
    glVertex3f(outerDim,yLevel,innerDim); glVertex3f(innerDim,yLevel,innerDim);
    // West
    glVertex3f(-outerDim,yLevel,-innerDim); glVertex3f(-innerDim,yLevel,-innerDim);
    glVertex3f(-innerDim,yLevel,innerDim); glVertex3f(-outerDim,yLevel,innerDim);
    glEnd();

    // 2. Edge Definition (Road Borders) - NEW
    Material::apply(MAT_DARK_ACCENT);
    float yEdge=GroundLevel::EDGE;
    float eW=0.4f; // Edge width

    glBegin(GL_QUADS);
    glNormal3f(0.0f,1.0f,0.0f);

    // -- Outer Border Loop --
    // North Outer Edge
    glVertex3f(-outerDim,yEdge,-outerDim);       glVertex3f(outerDim,yEdge,-outerDim);
    glVertex3f(outerDim,yEdge,-outerDim+eW);  glVertex3f(-outerDim,yEdge,-outerDim+eW);
    // South Outer Edge
    glVertex3f(-outerDim,yEdge,outerDim-eW);   glVertex3f(outerDim,yEdge,outerDim-eW);
    glVertex3f(outerDim,yEdge,outerDim);        glVertex3f(-outerDim,yEdge,outerDim);
    // East Outer Edge
    glVertex3f(outerDim-eW,yEdge,-outerDim);  glVertex3f(outerDim,yEdge,-outerDim);
    glVertex3f(outerDim,yEdge,outerDim);        glVertex3f(outerDim-eW,yEdge,outerDim);
    // West Outer Edge
    glVertex3f(-outerDim,yEdge,-outerDim);       glVertex3f(-outerDim+eW,yEdge,-outerDim);
    glVertex3f(-outerDim+eW,yEdge,outerDim);   glVertex3f(-outerDim,yEdge,outerDim);

    // -- Inner Border Loop --
    // North Inner Edge
    glVertex3f(-outerDim,yEdge,-innerDim-eW);  glVertex3f(outerDim,yEdge,-innerDim-eW);
    glVertex3f(outerDim,yEdge,-innerDim);       glVertex3f(-outerDim,yEdge,-innerDim);
    // South Inner Edge
    glVertex3f(-outerDim,yEdge,innerDim);        glVertex3f(outerDim,yEdge,innerDim);
    glVertex3f(outerDim,yEdge,innerDim+eW);   glVertex3f(-outerDim,yEdge,innerDim+eW);
    // East Inner Edge
    glVertex3f(innerDim,yEdge,-innerDim);       glVertex3f(innerDim+eW,yEdge,-innerDim);
    glVertex3f(innerDim+eW,yEdge,innerDim);   glVertex3f(innerDim,yEdge,innerDim);
    // West Inner Edge
    glVertex3f(-innerDim-eW,yEdge,-innerDim);  glVertex3f(-innerDim,yEdge,-innerDim);
    glVertex3f(-innerDim,yEdge,innerDim);        glVertex3f(-innerDim-eW,yEdge,innerDim);

    glEnd();
}