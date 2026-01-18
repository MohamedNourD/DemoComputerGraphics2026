#ifndef FRONT_CONNECTOR_H
#define FRONT_CONNECTOR_H

#include "ConnectorBase.h"

class FrontConnector: public ConnectorBase{
public:
    // angle: +60 or -60
    FrontConnector(float angle);
};

#endif