#ifndef LIGHTING_MANAGER_H
#define LIGHTING_MANAGER_H

#include <GL/freeglut.h>

class LightingManager{
public:
    // ÊİÚíá Ìæ ÇáÈæÊíß (ÊÎİíİ ÇáÅÖÇÁÉ ÇáÚÇãÉ)
    static void enableRoyalAtmosphere();

    // ÅÚÏÇÏ ßÔÇİ (Spotlight) İæŞ ãäÕÉ ãÚíäÉ
    // lightID: GL_LIGHT1 to GL_LIGHT7
    static void setupSpotlight(int lightID,float x,float y,float z);

    // ÇÓÊÚÇÏÉ ÇáÅÖÇÁÉ ÇáØÈíÚíÉ ÚäÏ ÇáÎÑæÌ
    static void resetLighting();
};

#endif