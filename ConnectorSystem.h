#ifndef CONNECTOR_SYSTEM_H
#define CONNECTOR_SYSTEM_H

class FrontConnector;
class BackConnector;

class ConnectorSystem{
private:
    FrontConnector* frontRight;
    FrontConnector* frontLeft;
    BackConnector* backRight;
    BackConnector* backLeft;

public:
    ConnectorSystem();
    ~ConnectorSystem();

    void draw();
};

#endif