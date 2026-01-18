#ifndef ROAD_NETWORK_H
#define ROAD_NETWORK_H

class RoadNetwork{
public:
    RoadNetwork();
    void draw();

private:
    void drawLoop();
    void drawMarkings();
    void setAsphaltMaterial();
    void setMarkingMaterial();
};

#endif