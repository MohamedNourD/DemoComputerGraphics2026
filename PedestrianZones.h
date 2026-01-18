#ifndef PEDESTRIAN_ZONES_H
#define PEDESTRIAN_ZONES_H

class PedestrianZones {
public:
    PedestrianZones();
    void draw();

private:
    void drawWalkways();
    void setPavementMaterial();
};

#endif