#include "DisplayPodium.h"
#include <cmath>

void DisplayPodium::drawFixed(float x,float y,float z,float w,float l,float h) {
    glPushMatrix();
    glTranslatef(x,y,z);

    float hw=w/2.0f; float hl=l/2.0f;
    float baseScale=0.6f; float hoverHeight=0.05f;

    // «·Â«·… (–Â»Ì… ‰«⁄„…)
    GLfloat haloColor[]={0.8f,0.7f,0.5f,1.0f};
    glMaterialfv(GL_FRONT,GL_EMISSION,haloColor);
    glBegin(GL_QUADS); glNormal3f(0,1,0);
    glVertex3f(-hw*0.8f,0.02f,hl*0.8f); glVertex3f(hw*0.8f,0.02f,hl*0.8f);
    glVertex3f(hw*0.8f,0.02f,-hl*0.8f); glVertex3f(-hw*0.8f,0.02f,-hl*0.8f);
    glEnd();
    GLfloat noEmit[]={0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_EMISSION,noEmit);

    // «·ﬁ«⁄œ…
    GLfloat matDark[]={0.2f,0.2f,0.2f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,matDark);
    glPushMatrix();
    glScalef(w*baseScale,hoverHeight,l*baseScale);
    glTranslatef(0,0.5f,0);
    // —”„ «·ﬁ«⁄œ… ÌœÊÌ«
    glBegin(GL_QUADS);
    glVertex3f(-0.5f,0.5f,0.5f); glVertex3f(0.5f,0.5f,0.5f); glVertex3f(0.5f,-0.5f,0.5f); glVertex3f(-0.5f,-0.5f,0.5f);
    glVertex3f(-0.5f,0.5f,-0.5f); glVertex3f(0.5f,0.5f,-0.5f); glVertex3f(0.5f,-0.5f,-0.5f); glVertex3f(-0.5f,-0.5f,-0.5f);
    glVertex3f(-0.5f,0.5f,-0.5f); glVertex3f(-0.5f,0.5f,0.5f); glVertex3f(-0.5f,-0.5f,0.5f); glVertex3f(-0.5f,-0.5f,-0.5f);
    glVertex3f(0.5f,0.5f,-0.5f); glVertex3f(0.5f,0.5f,0.5f); glVertex3f(0.5f,-0.5f,0.5f); glVertex3f(0.5f,-0.5f,-0.5f);
    glEnd();
    glPopMatrix();

    // «·”ÿÕ (White Stone)
    glTranslatef(0.0f,hoverHeight,0.0f);
    float slabThick=h-hoverHeight;

    // √»Ì÷ ›«Œ— ··”ÿÕ
    GLfloat matTopDiff[]={0.9f,0.9f,0.92f,1.0f};
    GLfloat matTopSpec[]={0.8f,0.8f,0.8f,1.0f};
    glMaterialfv(GL_FRONT,GL_DIFFUSE,matTopDiff);
    glMaterialfv(GL_FRONT,GL_SPECULAR,matTopSpec);
    glMaterialf(GL_FRONT,GL_SHININESS,80.0f);

    glBegin(GL_QUADS);
    glNormal3f(0,1,0); // Top
    glVertex3f(-hw,slabThick,hl); glVertex3f(hw,slabThick,hl);
    glVertex3f(hw,slabThick,-hl); glVertex3f(-hw,slabThick,-hl);

    // «·ÃÊ«‰» (–Â»Ì…)
    GLfloat goldSide[]={0.7f,0.6f,0.2f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,goldSide);

    glNormal3f(0,0,1);
    glVertex3f(-hw,0,hl); glVertex3f(hw,0,hl); glVertex3f(hw,slabThick,hl); glVertex3f(-hw,slabThick,hl);
    glNormal3f(0,0,-1);
    glVertex3f(-hw,0,-hl); glVertex3f(hw,0,-hl); glVertex3f(hw,slabThick,-hl); glVertex3f(-hw,slabThick,-hl);
    glNormal3f(-1,0,0);
    glVertex3f(-hw,0,-hl); glVertex3f(-hw,0,hl); glVertex3f(-hw,slabThick,hl); glVertex3f(-hw,slabThick,-hl);
    glNormal3f(1,0,0);
    glVertex3f(hw,0,-hl); glVertex3f(hw,0,hl); glVertex3f(hw,slabThick,hl); glVertex3f(hw,slabThick,-hl);
    glEnd();

    glPopMatrix();
}