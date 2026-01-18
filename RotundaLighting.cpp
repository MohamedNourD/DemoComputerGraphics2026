#include "RotundaLighting.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

RotundaLighting::RotundaLighting(float r,float h): radius(r),height(h) {}

void RotundaLighting::setEmissiveMaterial(float r,float g,float b,float intensity) {
    GLfloat mat_emission[]={r*intensity,g*intensity,b*intensity,1.0f};
    GLfloat mat_null[]={0.0f,0.0f,0.0f,1.0f};

    // äÌÚá ÇáãÇÏÉ ãÔÚÉ (ßÃäåÇ áãÈÉ äíæä)
    glMaterialfv(GL_FRONT,GL_EMISSION,mat_emission);
    // äáÛí ÊÃËÑåÇ ÈÇáÖæÁ ÇáÎÇÑÌí áÊÈŞì ÓÇØÚÉ
    glMaterialfv(GL_FRONT,GL_DIFFUSE,mat_null);
    glMaterialfv(GL_FRONT,GL_SPECULAR,mat_null);
}

void RotundaLighting::resetMaterial() {
    GLfloat mat_emission[]={0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_EMISSION,mat_emission);
}

void RotundaLighting::setupLights() {
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE); // ãåã ÌÏÇğ áÊÕÍíÍ ÇáÅÖÇÁÉ ãÚ ÇáÊÍÌíã

    // --- Phase A: Ambient Envelope ---
    // ÅÖÇÁÉ ãÍíØíÉ ÎİíİÉ ÌÏÇğ ÒÑŞÇÁ-ÑãÇÏíÉ
    GLfloat global_ambient[]={0.2f,0.2f,0.25f,1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,global_ambient);

    // --- Phase D: Celestial Roof Light (The Oculus) ---
    // ÓÈæÊ áÇíÊ Şæí íäÒá ãä İÊÍÉ ÇáÓŞİ
    glEnable(GL_LIGHT0);
    GLfloat light0_pos[]={0.0f,height-2.0f,0.0f,1.0f}; // ÊÍÊ ÇáÓŞİ ŞáíáÇğ
    GLfloat light0_diff[]={0.95f,0.95f,1.0f,1.0f}; // ÃÈíÖ ÈÇÑÏ
    GLfloat light0_spec[]={1.0f,1.0f,1.0f,1.0f};
    GLfloat spot_dir[]={0.0f,-1.0f,0.0f}; // ááÃÓİá ÊãÇãÇğ

    glLightfv(GL_LIGHT0,GL_POSITION,light0_pos);
    glLightfv(GL_LIGHT0,GL_DIFFUSE,light0_diff);
    glLightfv(GL_LIGHT0,GL_SPECULAR,light0_spec);

    glLightf(GL_LIGHT0,GL_SPOT_CUTOFF,55.0f); // ÒÇæíÉ æÇÓÚÉ ÊÛØí ÇáãÑßÒ
    glLightf(GL_LIGHT0,GL_SPOT_EXPONENT,10.0f); // ÊÑßíÒ äÇÚã
    glLightfv(GL_LIGHT0,GL_SPOT_DIRECTION,spot_dir);

    // --- Phase B: Structural Accent Glow (Uplighting Simulation) ---
    // ÖæÁ äŞØí İí ÇáãÑßÒ íÚØí ÅíÍÇÁ ÈÃä ÇáÃÚãÏÉ ÊÖíÁ ÇáãßÇä
    glEnable(GL_LIGHT1);
    GLfloat light1_pos[]={0.0f,8.0f,0.0f,1.0f}; // ãÚáŞ İí ÇáåæÇÁ
    GLfloat light1_diff[]={0.6f,0.55f,0.5f,1.0f}; // ÃÈíÖ ÏÇİÆ

    glLightfv(GL_LIGHT1,GL_POSITION,light1_pos);
    glLightfv(GL_LIGHT1,GL_DIFFUSE,light1_diff);
    // áÇ íæÌÏ Specular Şæí áåĞÇ ÇáÖæÁ áíßæä äÇÚãÇğ

    // ÊÎİíİ ÍÏÉ ÇáÖæÁ ãÚ ÇáãÓÇİÉ (Attenuation)
    glLightf(GL_LIGHT1,GL_LINEAR_ATTENUATION,0.02f);
}

void RotundaLighting::drawStructuralGlows() {
    // ÑÓã ÃÔÑØÉ ÖæÆíÉ Úáì ÇáÃÚãÏÉ ÇáÏÇÎáíÉ (Structural Fins)
    // äÓÊÎÏã äİÓ ÇáãäØŞ ÇáåäÏÓí ááÜ RotundaInterior

    float rFin=radius-2.0f; // ãæŞÚ ÇáÒÚÇäİ ÇáÏÇÎáíÉ ÊŞÑíÈÇğ (rInner)
    float stripWidth=0.15f;
    float stripHeight=height*0.8f; // áÇ ÊÕá ááÓŞİ ÊãÇãÇğ

    setEmissiveMaterial(0.8f,0.9f,1.0f,0.8f); // ÊæåÌ ÓãÇæí Îİíİ

    int numFins=8; // äİÓ ÚÏÏ ÇáÒÚÇäİ İí ÇáÊÕãíã ÇáÏÇÎáí
    for(int i=0; i<numFins; ++i){
        float angle=i*(2.0f*M_PI/numFins);
        angle+=((float)M_PI/4.0f); // ãÍÇĞÇÉ ãÚ ÇáÒÚÇäİ ÇáãæÌæÏÉ

        glPushMatrix();
        glRotatef(angle*180.0f/(float)M_PI,0,1,0);
        glTranslatef(0,0,radius*0.35f); // äÕİ ŞØÑ ÇáİÑÇÛ ÇáãÑßÒí (rVoid)

        // ÑÓã ÔÑíØ ÖæÆí ÑÃÓí Úáì æÌå ÇáÒÚäİÉ ÇáÏÇÎáí
        glBegin(GL_QUADS);
        // äÑİÚåÇ ŞáíáÇğ Úä ÇáÒÚäİÉ áÊÌäÈ Z-Fighting
        float offset=0.21f; // ÚÑÖ ÇáÒÚäİÉ ßÇä 0.2 ÊŞÑíÈÇğ

        glNormal3f(0,0,1); // Normal facing center
        glVertex3f(-stripWidth,0.5f,offset);
        glVertex3f(stripWidth,0.5f,offset);
        glVertex3f(stripWidth,stripHeight,offset);
        glVertex3f(-stripWidth,stripHeight,offset);
        glEnd();

        glPopMatrix();
    }

    resetMaterial();
}

void RotundaLighting::drawWayfindingStrips() {
    // --- Phase C: Floor Wayfinding ---
    // ÎØæØ ãÖíÆÉ Úáì ÇáÃÑÖ ÊÏá Úáì ÇáãÏÇÎá

    setEmissiveMaterial(1.0f,0.9f,0.8f,1.0f); // ÊæåÌ ĞåÈí ÏÇİÆ

    // äÓÊÎÏã Y ãÑÊİÚ ŞáíáÇğ ÌÏÇğ Úä ØÈŞÉ ÇáãÓÇÑÇÊ áÊÌäÈ ÇáÊÏÇÎá
    // Base=0.02, Overlay=0.08, LightStrip=0.085
    float Y_LIGHT=0.085f;
    float startR=radius*0.25f+1.0f; // ÈÚÏ ÇáãäÕÉ ÇáãÑßÒíÉ
    float endR=radius*0.85f; // ŞÈá ÇáÒÌÇÌ

    for(int i=0; i<4; ++i){
        float angle=i*((float)M_PI/2.0f); // 0, 90, 180, 270 (Cardinals)

        glPushMatrix();
        glRotatef(angle*180.0f/(float)M_PI,0,1,0);

        glBegin(GL_QUADS);
        glNormal3f(0,1,0);
        // ÔÑíØ ÑİíÚ ÌÏÇğ
        glVertex3f(-0.1f,Y_LIGHT,startR);
        glVertex3f(0.1f,Y_LIGHT,startR);
        glVertex3f(0.1f,Y_LIGHT,endR);
        glVertex3f(-0.1f,Y_LIGHT,endR);
        glEnd();

        glPopMatrix();
    }

    resetMaterial();
}