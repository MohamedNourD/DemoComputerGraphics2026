#ifndef PLAZA_RING_H
#define PLAZA_RING_H

class PlazaRing{
private:
    float innerRadius;
    float outerRadius;
    int segments;

public:
    PlazaRing();
    void draw();
};

#endif
