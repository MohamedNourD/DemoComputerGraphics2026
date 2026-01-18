#include "ChargingStation.h"
#include <cmath>

ChargingStation::ChargingStation() {}

void ChargingStation::draw(float x,float z,float rotation) {
    glPushMatrix();
    glTranslatef(x,0.0f,z);
    glRotatef(rotation,0.0f,1.0f,0.0f);

    drawConcreteIsland();

    glPushMatrix();
    glTranslatef(0.0f,0.2f,0.0f);
    drawChargingUnit();
    drawInterface();
    drawCables();
    glPopMatrix();

    drawCanopy();
    drawBollards();

    glPopMatrix();

    // ================== ÇáÍá ÇáÌĞÑí ==================
    // 1. ÅÚÇÏÉ Çááæä ááÃÈíÖ
    glColor3f(1.0f,1.0f,1.0f);

    // 2. ÅØİÇÁ ÇáÊæåÌ (Emission) äåÇÆíÇğ
    GLfloat noEmission[]={0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_EMISSION,noEmission);

    // 3. ÅÚÇÏÉ ÎÕÇÆÕ ÇáãÇÏÉ ÇáÇİÊÑÇÖíÉ
    GLfloat defaultAmbient[]={0.2f,0.2f,0.2f,1.0f};
    GLfloat defaultDiffuse[]={0.8f,0.8f,0.8f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT,defaultAmbient);
    glMaterialfv(GL_FRONT,GL_DIFFUSE,defaultDiffuse);
    // ===============================================
}

// -------------------------------------------------------------
// ÇáÊİÇÕíá ÇáÌÏíÏÉ (Phase 2 Implementations)
// -------------------------------------------------------------

void ChargingStation::drawInterface() {
    // ÇáÔÇÔÉ ÇáãÊæåÌÉ
    setMaterialEmissiveCyan();
    glPushMatrix();
    // ÇáãæŞÚ: Úáì ÇáæÇÌåÉ ÇáÓæÏÇÁ ááæÍÏÉ
    glTranslatef(0.0f,2.0f,0.35f); // ÇÑÊİÇÚ ãÓÊæì ÇáäÙÑ
    glScalef(0.4f,0.25f,0.02f);    // ÔÇÔÉ ÚÑíÖÉ
    glutSolidCube(1.0f);
    glPopMatrix();

    // ÔÑíØ ÍÇáÉ ÇáÔÍä (LED Strip) ÚãæÏí
    glPushMatrix();
    glTranslatef(0.35f,2.0f,0.32f); // Úáì ÇáÌÇäÈ ÇáÃíãä ááæÇÌåÉ
    glScalef(0.02f,0.8f,0.02f);
    glutSolidCube(1.0f);
    glPopMatrix();
}

void ChargingStation::drawCables() {
    setMaterialCableBlack();
    glLineWidth(3.0f); // ÌÚá ÇáÎØ ÓãíßÇğ áíÈÏæ ßÃäå ßÇÈá

    // ßÇÈá Ãíãä æßÇÈá ÃíÓÑ
    float sideOffset[]={0.45f,-0.45f};

    for(int i=0; i<2; i++){
        glPushMatrix();
        glTranslatef(sideOffset[i],1.5f,0.0f); // äŞØÉ ÎÑæÌ ÇáßÇÈá ãä ÌÇäÈ ÇáæÍÏÉ

        glBegin(GL_LINE_STRIP);
        // ÑÓã ãäÍäì ÈíÒííå ÈÓíØ íÏæíÇğ (Simulated Gravity)
        // íÈÏÃ ãä ÇáÌÇäÈ¡ íäÒá ááÃÓİá¡ Ëã íÚæÏ ááãŞÈÓ Çáæåãí
        for(float t=0; t<=1.0f; t+=0.1f){
            float cx=(i==0)?0.2f:-0.2f; // ÇäÍäÇÁ ááÎÇÑÌ
            float cy=-sin(t*3.14f)*0.8f;  // ÇäÍäÇÁ ááÃÓİá ÈİÚá ÇáÌÇĞÈíÉ
            float cz=t*0.2f;                // ÊŞÏã ÈÓíØ ááÃãÇã
            glVertex3f(cx*t,cy,cz);
        }
        glEnd();

        // ÑÓã "ÇáãŞÈÓ" (Gun) İí äåÇíÉ ÇáßÇÈá
        glPushMatrix();
        glTranslatef((i==0)?0.2f:-0.2f,0.0f,0.2f); // äåÇíÉ ÇáßÇÈá
        glutSolidCube(0.15f); // ãÌÑÏ ãßÚÈ ÕÛíÑ íãËá ÇáãŞÈÓ
        glPopMatrix();

        glPopMatrix();
    }
    glLineWidth(1.0f); // ÅÚÇÏÉ ÇáÚÑÖ ÇáØÈíÚí
}

void ChargingStation::drawBollards() {
    setMaterialSafetyYellow();

    // ÚãæÏÇä ááÍãÇíÉ ÃãÇã ÇáÌÒíÑÉ ÇáÎÑÓÇäíÉ
    // ÇáÌÒíÑÉ ÚÑÖåÇ 3.0 æÚãŞåÇ 1.5. äÖÚ ÇáÃÚãÏÉ ÚäÏ ÇáÒæÇíÇ ÇáÃãÇãíÉ
    float bx[]={-1.2f,1.2f};

    for(int i=0; i<2; i++){
        glPushMatrix();
        glTranslatef(bx[i],0.0f,1.0f); // ÃãÇã ÇáãÍØÉ
        glRotatef(-90.0f,1.0f,0.0f,0.0f); // ÊÏæíÑ ÇáÃÓØæÇäÉ áÊÕÈÍ ÚãæÏíÉ
        glutSolidCone(0.15f,0.8f,10,2);   // Ôßá ãÎÑæØí/ÃÓØæÇäí ááÍãÇíÉ
        glPopMatrix();
    }
}

// -------------------------------------------------------------
// ÇáåíÇßá ÇáÃÓÇÓíÉ (ßãÇ åí ãä ÇáãÑÍáÉ 1 ãÚ ÊÍÓíäÇÊ ØİíİÉ)
// -------------------------------------------------------------

void ChargingStation::drawConcreteIsland() {
    setMaterialConcrete();
    glPushMatrix();
    glTranslatef(0.0f,0.1f,0.0f);
    glScalef(3.0f,0.2f,1.5f);
    glutSolidCube(1.0f);
    glPopMatrix();
}

void ChargingStation::drawChargingUnit() {
    setMaterialWhiteMetal();
    glPushMatrix();
    glTranslatef(0.0f,1.25f,0.0f);
    glScalef(0.8f,2.5f,0.6f);
    glutSolidCube(1.0f);
    glPopMatrix();

    setMaterialDarkPlastic();
    glPushMatrix();
    glTranslatef(0.0f,1.5f,0.31f);
    glScalef(0.7f,1.2f,0.05f); // áæÍÉ ÓæÏÇÁ ÃÚÑÖ ŞáíáÇğ
    glutSolidCube(1.0f);
    glPopMatrix();

    // ÇáÚãæÏ ÇáÎáİí
    setMaterialWhiteMetal();
    glPushMatrix();
    glTranslatef(0.0f,4.0f,-0.2f);
    glScalef(0.6f,8.0f,0.4f);
    glutSolidCube(1.0f);
    glPopMatrix();
}

void ChargingStation::drawCanopy() {
    setMaterialWhiteMetal();
    glPushMatrix();
    glTranslatef(0.0f,7.8f,2.0f);

    glPushMatrix();
    glScalef(0.5f,0.3f,5.0f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPushMatrix();
    glScalef(10.0f,0.2f,4.0f);
    glutSolidCube(1.0f);
    glPopMatrix();
    glPopMatrix();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    setMaterialBlueGlass();
    glPushMatrix();
    glTranslatef(0.0f,8.0f,2.0f);
    glScalef(9.8f,0.05f,3.8f);
    glutSolidCube(1.0f);
    glPopMatrix();
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

// -------------------------------------------------------------
// ÊÚÑíİÇÊ ÇáãæÇÏ (Materials)
// -------------------------------------------------------------

void ChargingStation::setMaterialEmissiveCyan() {
    GLfloat matDiff[]={0.0f,1.0f,1.0f,1.0f};
    // ÊæåÌ Şæí
    GLfloat matEmit[]={0.0f,0.8f,0.8f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,matDiff);
    glMaterialfv(GL_FRONT,GL_EMISSION,matEmit); // ÊİÚíá ÇáÊæåÌ
    glColor3f(0.0f,1.0f,1.0f);
}

void ChargingStation::setMaterialSafetyYellow() {
    GLfloat matDiff[]={1.0f,0.8f,0.0f,1.0f};
    GLfloat noEmit[]={0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,matDiff);
    glMaterialfv(GL_FRONT,GL_EMISSION,noEmit); // ÅØİÇÁ ÇáÊæåÌ ÇáÓÇÈŞ
    glColor3f(1.0f,0.8f,0.0f);
}

void ChargingStation::setMaterialCableBlack() {
    GLfloat matDiff[]={0.1f,0.1f,0.1f,1.0f};
    GLfloat noEmit[]={0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,matDiff);
    glMaterialfv(GL_FRONT,GL_EMISSION,noEmit);
    glColor3f(0.0f,0.0f,0.0f);
}

// ... (ÇáãæÇÏ ÇáŞÏíãÉ ßãÇ åí¡ ÊÃßÏ İŞØ ãä ÅÖÇİÉ ÓØÑ ÅØİÇÁ ÇáÜ Emission áåÇ)
void ChargingStation::setMaterialConcrete() {
    GLfloat matDiff[]={0.4f,0.4f,0.4f,1.0f};
    GLfloat noEmit[]={0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,matDiff);
    glMaterialfv(GL_FRONT,GL_EMISSION,noEmit);
    glColor3f(0.4f,0.4f,0.4f);
}

void ChargingStation::setMaterialWhiteMetal() {
    GLfloat matDiff[]={0.9f,0.9f,0.9f,1.0f};
    GLfloat noEmit[]={0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,matDiff);
    glMaterialfv(GL_FRONT,GL_EMISSION,noEmit);
    glColor3f(0.9f,0.9f,0.9f);
}

void ChargingStation::setMaterialDarkPlastic() {
    GLfloat matDiff[]={0.1f,0.1f,0.1f,1.0f};
    GLfloat noEmit[]={0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,matDiff);
    glMaterialfv(GL_FRONT,GL_EMISSION,noEmit);
    glColor3f(0.1f,0.1f,0.1f);
}

void ChargingStation::setMaterialBlueGlass() {
    GLfloat matDiff[]={0.0f,0.2f,0.6f,0.5f};
    GLfloat noEmit[]={0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,matDiff);
    glMaterialfv(GL_FRONT,GL_EMISSION,noEmit);
    glColor4f(0.0f,0.2f,0.6f,0.5f);
}