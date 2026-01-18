#include "CityBackground.h"
#include <cmath>
#include <ctime>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

CityBackground::CityBackground() {
    srand(static_cast<unsigned int>(time(0)));

    cityList=glGenLists(1);
    glNewList(cityList,GL_COMPILE);

    // 1. ÑÓã ÇáÌÈÇá ÇáÎáİíÉ ÃæáÇğ (ÇáÃÈÚÏ)
    drawMountains();

    // 2. ÑÓã ÊÎØíØ ÇáãÏíäÉ
    generateCityLayout();

    glEndList();
}

CityBackground::~CityBackground() {
    glDeleteLists(cityList,1);
}

void CityBackground::draw() {
    // ÖÈÇÈ äåÇÑí Îİíİ ÌÏÇğ İí ÇáÃİŞ
    glEnable(GL_FOG);
    GLfloat fogColor[]={0.7f,0.8f,0.9f,1.0f}; // ÓãÇæí ÈÇåÊ
    glFogfv(GL_FOG_COLOR,fogColor);
    glFogi(GL_FOG_MODE,GL_LINEAR);
    glFogf(GL_FOG_START,500.0f);  // íÈÏÃ ÇáÖÈÇÈ
    glFogf(GL_FOG_END,1600.0f);   // ŞãäÇ ÈÒíÇÏÉ ÇáãÏì áÑÄíÉ ÇáÌÈÇá

    glCallList(cityList);

    glDisable(GL_FOG);
}

// ÏÇáÉ ãÓÇÚÏÉ ááÍÕæá Úáì ÇÑÊİÇÚ ÇáÌÈá İí ÒÇæíÉ ãÚíäÉ
// äÏãÌ ÚÏÉ ãæÌÇÊ ÌíÈíÉ (Sine Waves) ááÍÕæá Úáì Ôßá ØÈíÚí ÛíÑ ãäÊÙã
float getMountainHeight(float angle) {
    float h=0.0f;
    // ÇáãæÌÉ ÇáÃÓÇÓíÉ (Ôßá ÇáÌÈÇá ÇáÚÇã)
    h+=sin(angle*5.0f)*60.0f;
    // ãæÌÉ ÇáÊİÇÕíá (ÊÚÑÌÇÊ ÇáÕÎæÑ)
    h+=sin(angle*13.0f)*20.0f;
    // ãæÌÉ ÚÔæÇÆíÉ ÕÛíÑÉ
    h+=sin(angle*31.0f)*5.0f;

    // ÑİÚ ÇáÌÈÇá áÊßæä ÏÇÆãÇğ İæŞ ÇáÃÑÖ æãÑÊİÚÉ
    return h+100.0f;
}

void CityBackground::drawMountains() {
    float innerRadius=900.0f;  // ÊÈÏÃ ÇáÌÈÇá ÈÚÏ ÍÏæÏ ÇáãÏíäÉ
    float outerRadius=1500.0f; // ÊãÊÏ ááÈÚíÏ
    int segments=180;          // ÏŞÉ ÇáÑÓã

    glBegin(GL_TRIANGLE_STRIP);

    for(int i=0; i<=segments; i++){
        float angle=(float)i/segments*2.0f*M_PI;
        float x=cos(angle);
        float z=sin(angle);

        float height=getMountainHeight(angle);

        // --- ÇáäŞØÉ ÇáÚáæíÉ (ŞãÉ ÇáÌÈá) ---
        // ÊÍÏíÏ Çááæä ÈäÇÁğ Úáì ÇáÇÑÊİÇÚ (Gradient)
        if(height>140.0f){
            glColor3f(0.95f,0.98f,1.0f); // ŞãÉ ËáÌíÉ ÈíÖÇÁ/ÒÑŞÇÁ
        } else if(height>100.0f){
            glColor3f(0.5f,0.45f,0.4f);  // ÑãÇÏí ÕÎÑí Èäí
        } else{
            glColor3f(0.3f,0.35f,0.25f); // ÃÎÖÑ ÏÇßä (ÓİÍ ÇáÌÈá)
        }

        // ÑÓã ŞãÉ ÇáÌÈá (äÓÍÈåÇ ááÏÇÎá ŞáíáÇğ áÊÈÏæ ãÇÆáÉ)
        glVertex3f(x*(innerRadius+100.0f),height,z*(innerRadius+100.0f));

        // --- ÇáäŞØÉ ÇáÓİáíÉ (ŞÇÚÏÉ ÇáÌÈá ÇáÈÚíÏÉ) ---
        // áæä ÇáÖÈÇÈ Ãæ ÇáÃÑÖíÉ ÇáÈÚíÏÉ áÏãÌåÇ ãÚ ÇáÃİŞ
        glColor3f(0.6f,0.7f,0.8f);
        glVertex3f(x*outerRadius,-5.0f,z*outerRadius);
    }

    glEnd();
}

void CityBackground::generateCityLayout() {
    // 1. ÇáÃÑÖíÉ ÇáÃÓÇÓíÉ (ÏÇÎá ÍáŞÉ ÇáÌÈÇá)
    glPushMatrix();
    // áæä ÇáÃÑÖíÉ (ÃÎÖÑ íãíá ááÈäí ŞáíáÇğ áíÊäÇÓÈ ãÚ ÇáÌÈÇá)
    glColor3f(0.32f,0.42f,0.32f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f,1.0f,0.0f);
    glVertex3f(-GRID_SIZE,-0.6f,-GRID_SIZE);
    glVertex3f(GRID_SIZE,-0.6f,-GRID_SIZE);
    glVertex3f(GRID_SIZE,-0.6f,GRID_SIZE);
    glVertex3f(-GRID_SIZE,-0.6f,GRID_SIZE);
    glEnd();
    glPopMatrix();

    // 2. ÊæÒíÚ ÇáãÈÇäí
    for(float x=-GRID_SIZE; x<=GRID_SIZE; x+=BLOCK_SIZE){
        for(float z=-GRID_SIZE; z<=GRID_SIZE; z+=BLOCK_SIZE){

            float dist=sqrt(x*x+z*z);

            if(dist<EXCLUSION_RADIUS) continue;

            float offsetX=randomFloat(-10.0f,10.0f);
            float offsetZ=randomFloat(-10.0f,10.0f);

            float w=randomFloat(25.0f,40.0f);
            float d=randomFloat(25.0f,40.0f);

            // ÌÚáäÇ ÇáãÈÇäí ÃŞÕÑ ŞáíáÇğ áßí áÇ ÊÛØí Úáì ÇáÌÈÇá ÇáÔÇåŞÉ
            float h=randomFloat(15.0f,45.0f);

            drawModernBuilding(x+offsetX,z+offsetZ,w,h,d);
        }
    }
}

void CityBackground::drawModernBuilding(float x,float z,float w,float h,float d) {
    glPushMatrix();
    glTranslatef(x,0.0f,z);

    glRotatef(randomFloat(-5.0f,5.0f),0.0f,1.0f,0.0f);

    float tone=randomFloat(0.85f,0.98f);
    GLfloat wallColor[]={tone,tone,tone,1.0f};

    GLfloat noEmit[]={0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,wallColor);
    glMaterialfv(GL_FRONT,GL_EMISSION,noEmit);
    glColor3fv(wallColor);

    // --- ÇáÊÕãíã ÇáãÊÏÑÌ ---
    glPushMatrix();
    glTranslatef(0.0f,(h*0.6f)/2.0f,0.0f);
    glScalef(w,h*0.6f,d);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f,(h*0.6f)+(h*0.4f)/2.0f,0.0f);
    glScalef(w*0.8f,h*0.4f,d*0.8f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // --- ÇáäæÇİĞ ---
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

    GLfloat glassColor[]={0.1f,0.2f,0.35f,0.7f};
    glMaterialfv(GL_FRONT,GL_AMBIENT_AND_DIFFUSE,glassColor);
    glColor4fv(glassColor);

    glPushMatrix();
    glTranslatef(0.0f,h*0.3f,0.0f);
    glScalef(w+0.2f,h*0.25f,d+0.2f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f,h*0.8f,0.0f);
    glScalef(w*0.8f+0.2f,h*0.2f,d*0.8f+0.2f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glDisable(GL_BLEND);

    // --- ÇáÓØÍ ---
    glColor3f(0.2f,0.2f,0.2f);
    glPushMatrix();
    glTranslatef(0.0f,h,0.0f);
    glScalef(w*0.8f+0.5f,0.5f,d*0.8f+0.5f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPopMatrix();
}

float CityBackground::randomFloat(float min,float max) {
    return min+static_cast<float>(rand())/(static_cast<float>(RAND_MAX/(max-min)));
}