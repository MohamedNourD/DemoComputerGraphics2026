#include "EntranceGate.h"
#include "Material.h"
#include <GL/freeglut.h>

EntranceGate::EntranceGate() {}

void EntranceGate::draw() {
    glPushMatrix();
    glTranslatef(0.0f,0.0f,35.0f);

    // Pylons
    Material::apply(MAT_CONCRETE);
    float pW=3.0f,pH=9.0f,pD=3.0f;

    glPushMatrix();
    glTranslatef(-8.0f,pH/2.0f,0.0f);
    glScalef(pW,pH,pD);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(8.0f,pH/2.0f,0.0f);
    glScalef(pW,pH,pD);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Lintel
    Material::apply(MAT_METAL);
    float lW=22.0f,lH=2.0f,lD=4.0f;
    glPushMatrix();
    glTranslatef(0.0f,pH+lH/2.0f,0.0f);
    glScalef(lW,lH,lD);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPopMatrix();
}