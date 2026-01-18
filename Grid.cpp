#include "Grid.h" // Direct include requested
#include <GL/freeglut.h>

void Grid::draw(int size,float step) {
    glDisable(GL_LIGHTING);

    glBegin(GL_LINES);
    glColor3f(0.5f,0.5f,0.5f);

    for(int i=-size; i<=size; ++i){
        float x=i*step;
        glVertex3f(x,0.0f,(float)-size*step);
        glVertex3f(x,0.0f,(float)size*step);
    }

    for(int i=-size; i<=size; ++i){
        float z=i*step;
        glVertex3f((float)-size*step,0.0f,z);
        glVertex3f((float)size*step,0.0f,z);
    }
    glEnd();

    // Axis
    glBegin(GL_LINES);
    glColor3f(1.0f,0.0f,0.0f); glVertex3f(0.0f,0.0f,0.0f); glVertex3f(1.0f,0.0f,0.0f);
    glColor3f(0.0f,1.0f,0.0f); glVertex3f(0.0f,0.0f,0.0f); glVertex3f(0.0f,1.0f,0.0f);
    glColor3f(0.0f,0.0f,1.0f); glVertex3f(0.0f,0.0f,0.0f); glVertex3f(0.0f,0.0f,1.0f);
    glEnd();
}