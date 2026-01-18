#ifndef CITY_BACKGROUND_H
#define CITY_BACKGROUND_H

#include <GL/freeglut.h>
#include <vector>

class CityBackground{
public:
    CityBackground();
    ~CityBackground();
    void draw();

private:
    GLuint cityList;

    // ÅÚÏÇÏÇÊ ÇáãÏíäÉ ÇáÌÏíÏÉ (ÇáÃßËÑ åÏæÁÇğ)
    const float GRID_SIZE=1500.0f;    // ãÓÇÍÉ ÃæÓÚ
    const float BLOCK_SIZE=90.0f;     // ãÓÇİÉ ÃßÈÑ Èíä ÇáãÈÇäí
    const float EXCLUSION_RADIUS=500.0f; // ãäØŞÉ İÑÇÛ ßÈíÑÉ ÌÏÇğ Íæá ÇáãÚÑÖ

    // ÏæÇá ÇáÈäÇÁ
    void generateCityLayout();
    // ÏÇáÉ ÑÓã ÇáãÈäì ÇáÍÏíË (ÇáãÊÏÑÌ)
    void drawModernBuilding(float x,float z,float w,float h,float d);
    void drawMountains();
    // ÏæÇá ãÓÇÚÏÉ
    float randomFloat(float min,float max);
};

#endif