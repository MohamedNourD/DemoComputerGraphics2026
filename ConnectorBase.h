#ifndef CONNECTOR_BASE_H
#define CONNECTOR_BASE_H

class ConnectorBase{
protected:
    // Dimensions
    float width;
    float height;
    float length;

    // Transform
    float startDist;
    float rotationY;

public:
    // Constructor
    ConnectorBase(float w,float h,float l,float startD,float rot);
    virtual ~ConnectorBase() {}

    // Core render function
    virtual void draw();
};

#endif