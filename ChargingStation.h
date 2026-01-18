#ifndef CHARGING_STATION_H
#define CHARGING_STATION_H

#include <GL/freeglut.h>

class ChargingStation{
public:
    ChargingStation();
    void draw(float x,float z,float rotation);

private:
    // --- «·„ﬂÊ‰«  «·ÂÌﬂ·Ì… („—Õ·… 1) ---
    void drawConcreteIsland();
    void drawChargingUnit();
    void drawCanopy();

    // --- «· ›«’Ì· «·ÃœÌœ… („—Õ·… 2) ---
    void drawCables();      // ﬂ«»·«  «·‘Õ‰ «·„· ›…
    void drawInterface();   // «·‘«‘… «·„ ÊÂÃ… Ê«·√“—«—
    void drawBollards();    // √⁄„œ… «·Õ„«Ì… «·’›—«¡

    // --- «·„Ê«œ ---
    void setMaterialConcrete();
    void setMaterialWhiteMetal();
    void setMaterialDarkPlastic();
    void setMaterialBlueGlass();

    // „Ê«œ ÃœÌœ…
    void setMaterialCableBlack();   // „ÿ«ÿ √”Êœ ··ﬂ«»·« 
    void setMaterialEmissiveCyan(); //  ÊÂÃ «·‘«‘…
    void setMaterialSafetyYellow(); // √’›— ›«ﬁ⁄ ··Õ„«Ì…
};

#endif