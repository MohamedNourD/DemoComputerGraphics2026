#ifndef HIGHWAY_TRAFFIC_H
#define HIGHWAY_TRAFFIC_H

#include <GL/freeglut.h>
#include <vector>

// åíßá áÈíÇäÇÊ ÇáÓíÇÑÉ ÇáæÇÍÏÉ
struct TrafficCar{
    float angle;       // ãæŞÚ ÇáÓíÇÑÉ Úáì ÇáÏÇÆÑÉ (ÒÇæíÉ)
    float speed;       // ÓÑÚÉ ÇáÏæÑÇä
    float radius;      // ÇáãÓÇÑ (ÏÇÎáí Ãã ÎÇÑÌí)
    float height;      // ÇÑÊİÇÚ ÇáØÑíŞ
    float r,g,b;     // áæä ÇáÓíÇÑÉ
    bool clockwise;    // ÇÊÌÇå ÇáÍÑßÉ
};

class HighwayTraffic{
public:
    HighwayTraffic();
    void update();
    void draw();

private:
    std::vector<TrafficCar> cars;

    // ÅÚÏÇÏ ÇáÓíÇÑÇÊ
    void initCars();

    // ÑÓã ÓíÇÑÉ æÇÍÏÉ
    void drawSimpleCar(float r,float g,float b,bool frontLights);
};

#endif