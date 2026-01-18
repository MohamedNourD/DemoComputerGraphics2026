#ifndef OUTDOOR_SHOWCASE_H
#define OUTDOOR_SHOWCASE_H

#include <GL/freeglut.h>
#include <string>
#include <iostream>

class OutdoorShowcase{
public:
    OutdoorShowcase();
    ~OutdoorShowcase();

    void loadBillboardsTextures(const std::string& path1,const std::string& path2);
    void update();
    void draw();

private:
    GLuint texID1;
    GLuint texID2;

    // œ«·… —”„ «·„‰’… «·≈⁄·«„Ì… «·ÃœÌœ…
    void drawModernMediaStand(float x,float z,float angle,int texIndex);

    // œ«·… „”«⁄œ… · Õ„Ì· «·’Ê—
    GLuint loadSingleTexture(const std::string& filename);

    // œ«·… „”«⁄œ… ··„Ê«œ
    void setMatDarkGlossy();
    void setMatScreen();
};

#endif