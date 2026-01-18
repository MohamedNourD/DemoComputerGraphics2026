#ifndef BACK_CONNECTOR_H
#define BACK_CONNECTOR_H

#include "ConnectorBase.h"

class BackConnector: public ConnectorBase{
public:
    // angle: +120 or -120
    BackConnector(float angle);
};

#endif