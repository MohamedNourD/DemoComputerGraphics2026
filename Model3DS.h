#ifndef MODEL3DS_H
#define MODEL3DS_H

#include <vector>
#include <string>
#include <GL/freeglut.h>
#include <cmath>
#include <cfloat> // للقيم القصوى

class Model3DS{
private:
    struct Vertex{
        float x,y,z;
    };

    struct Face{
        unsigned short a,b,c;
    };

    std::vector<Vertex> vertices;
    std::vector<Face> faces;

    long fileLength;

    void ReadChunk(FILE* f);
    void ReadVertexChunk(FILE* f,int length);
    void ReadFaceChunk(FILE* f,int length);
    void SkipChunk(FILE* f,int length);

    // ✅ دالة جديدة لتصحيح موقع المجسم
    void CenterModel();

public:
    Model3DS();
    ~Model3DS();

    bool Load(const char* filename);
    void Draw();
};

#endif