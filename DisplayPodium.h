#ifndef DISPLAY_PODIUM_H
#define DISPLAY_PODIUM_H

#include <GL/freeglut.h>

class DisplayPodium{
public:
    // ÑÓã ãäÕÉ ËÇÈÊÉ İÇÎÑÉ
    // x, y, z: ãÑßÒ ÇáŞÇÚÏÉ
    // w: ÇáÚÑÖ¡ l: ÇáØæá¡ h: ÇáÇÑÊİÇÚ
    static void drawFixed(float x,float y,float z,float w,float l,float h);
};

#endif