#ifndef PARKING_ZONES_H
#define PARKING_ZONES_H

// ÊÖãíä ßáÇÓ ãÍØÉ ÇáÔÍä ÇáÌÏíÏ
#include "ChargingStation.h"
#include "ServiceBuilding.h"        
class ParkingZones{
public:
    ParkingZones();
    ~ParkingZones(); // Destructor ãåã áÊäÙíİ ÇáĞÇßÑÉ
    void draw();

private:
    // ãÄÔÑ áßÇÆä ãÍØÉ ÇáÔÍä
    ChargingStation* charger;
	ServiceBuilding* serviceBldg;
    // ÏæÇá ÅÚÏÇÏ ÇáãæÇÏ
    void setPadMaterial();
    void setLineMaterial();

    // ÏæÇá ãÓÇÚÏÉ áÑÓã ÇáãÌãÚÇÊ
    void drawClusterPad(float centerX,float centerZ,float width,float depth);
    void drawClusterLines(float centerX,float centerZ,float width,float depth,bool isVertical);
};

#endif