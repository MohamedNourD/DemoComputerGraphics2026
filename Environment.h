#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include <GL/freeglut.h>
#include <string>

class Environment{
private:
    float size;
    GLuint skyTexture;    // ‰”ÌÃ «·”„«¡
    GLuint groundTexture; // ‰”ÌÃ «·√—÷Ì…

    // œ«·… „”«⁄œ… · Õ„Ì· «·’Ê—
    GLuint loadTexture(const char* filename);

public:
    Environment(float worldSize);
    ~Environment();

    // œ«·… «· ÂÌ∆… ( ” œ⁄Ï „—… Ê«Õœ… · Õ„Ì· «·’Ê—)
    void initTextures(const char* skyImageName,const char* groundImageName);

    // œÊ«· «·—”„
    void drawSky(float x,float z);     // —”„ «·ﬁ»… «·”„«ÊÌ…
    void drawGround(float width,float length); // —”„ «·√—÷Ì…
};

#endif