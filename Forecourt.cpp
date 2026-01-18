#include "Forecourt.h"
#include "GroundLevels.h" 
#include "Material.h"
#include <GL/freeglut.h>

Forecourt::Forecourt() {}

void Forecourt::draw() {
    // Main Entrance Slab: Concrete
    Material::apply(MAT_CONCRETE);

    // STRICT: Highest ground layer
    float yLevel=GroundLevel::FORECOURT;

    float width=18.0f;
    float startZ=18.0f;
    float endZ=38.0f;

    glBegin(GL_QUADS);
    glNormal3f(0.0f,1.0f,0.0f);

    glVertex3f(-width/2.0f,yLevel,startZ);
    glVertex3f(width/2.0f,yLevel,startZ);
    glVertex3f(width/2.0f,yLevel,endZ);
    glVertex3f(-width/2.0f,yLevel,endZ);

    glEnd();
}