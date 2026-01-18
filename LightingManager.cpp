#include "LightingManager.h"

void LightingManager::enableRoyalAtmosphere() {
    // 1. «·≈÷«¡… «·⁄«„… (Ambient) - Ã⁄·‰«Â« ﬁÊÌ… Êœ«›∆…
    // Â–« ÂÊ «·”—: ·«  ” Œœ„ ﬁÌ„« ’€Ì—…. «—›⁄Â« ·‰—Ï «· ›«’Ì·.
    // ·Ê‰ (»ÌÃ/–Â»Ì ›« Õ) Ì„·√ «·„ﬂ«‰
    GLfloat warmAmb[]={0.5f,0.45f,0.4f,1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,warmAmb);

    // 2. ÷Ê¡ «·‘„”/«·ﬁ„— (Directional)
    // ﬁÊÌ Êœ«›∆ ·ÌŸÂ— «·–Â»
    GLfloat sunDiff[]={0.8f,0.75f,0.7f,1.0f};
    GLfloat sunSpec[]={1.0f,1.0f,1.0f,1.0f};
    glLightfv(GL_LIGHT0,GL_DIFFUSE,sunDiff);
    glLightfv(GL_LIGHT0,GL_SPECULAR,sunSpec);
}

void LightingManager::setupSpotlight(int lightID,float x,float y,float z) {
    glEnable(lightID);

    // 3. «·ﬂ‘«›«  (Spotlights) - ”ÿÊ⁄ ⁄«·Ì
    // ﬁÌ„ √ﬂ»— „‰ 1.0 ·“Ì«œ… «·”ÿÊ⁄ (Over-bright)
    GLfloat spotColor[]={1.5f,1.4f,1.2f,1.0f};
    GLfloat spotAmb[]={0.2f,0.2f,0.2f,1.0f};

    GLfloat lightPos[]={x,y+6.0f,z,1.0f};
    GLfloat spotDir[]={0.0f,-1.0f,0.0f};

    glLightfv(lightID,GL_DIFFUSE,spotColor);
    glLightfv(lightID,GL_SPECULAR,spotColor);
    glLightfv(lightID,GL_AMBIENT,spotAmb);
    glLightfv(lightID,GL_POSITION,lightPos);
    glLightfv(lightID,GL_SPOT_DIRECTION,spotDir);

    // 4.  Ê”Ì⁄ «·“«ÊÌ… Ê ﬁ·Ì· «· ·«‘Ì
    // “«ÊÌ… Ê«”⁄… (45) · ÷Ì¡ «·„‰’… Ê„« ÕÊ·Â«
    glLightf(lightID,GL_SPOT_CUTOFF,45.0f);
    glLightf(lightID,GL_SPOT_EXPONENT,5.0f); // ÕÊ«› ‰«⁄„… Ãœ«

    //  ﬁ·Ì· «· ·«‘Ì ·Ì’· «·÷Ê¡ ··√—÷ »ﬁÊ…
    glLightf(lightID,GL_CONSTANT_ATTENUATION,1.0f);
    glLightf(lightID,GL_LINEAR_ATTENUATION,0.005f); //  ·«‘Ì »ÿÌ¡ Ãœ«
    glLightf(lightID,GL_QUADRATIC_ATTENUATION,0.0f);
}

void LightingManager::resetLighting() {
    GLfloat globalAmb[]={0.4f,0.4f,0.4f,1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,globalAmb);
    GLfloat sunDiff[]={0.9f,0.9f,0.9f,1.0f};
    glLightfv(GL_LIGHT0,GL_DIFFUSE,sunDiff);
    for(int i=1; i<=7; i++) glDisable(GL_LIGHT0+i);
}