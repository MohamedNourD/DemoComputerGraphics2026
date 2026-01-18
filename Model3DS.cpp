#include "Model3DS.h"
#include <cstdio>
#include <iostream>

using namespace std;

Model3DS::Model3DS(): fileLength(0) {}

Model3DS::~Model3DS() {
    vertices.clear();
    faces.clear();
}

// الدالة السحرية لإصلاح الموقع
void Model3DS::CenterModel() {
    if(vertices.empty()) return;

    // 1. حساب حدود المجسم (Min/Max)
    float minX=FLT_MAX,minY=FLT_MAX,minZ=FLT_MAX;
    float maxX=-FLT_MAX,maxY=-FLT_MAX,maxZ=-FLT_MAX;

    for(const auto& v:vertices){
        if(v.x<minX) minX=v.x;
        if(v.x>maxX) maxX=v.x;
        if(v.y<minY) minY=v.y;
        if(v.y>maxY) maxY=v.y;
        if(v.z<minZ) minZ=v.z;
        if(v.z>maxZ) maxZ=v.z;
    }

    // 2. حساب المركز الحالي
    float centerX=(minX+maxX)/2.0f;
    float centerY=(minY+maxY)/2.0f;
    float centerZ=(minZ+maxZ)/2.0f;

    // 3. إزاحة كل النقاط لتصبح في (0,0,0)
    for(auto& v:vertices){
        v.x-=centerX;
        v.y-=centerY; // أو اجعلها -= minY لتضع القاعدة على الأرض
        v.z-=centerZ;
    }

    // طباعة حجم المجسم للمساعدة في اختيار الـ Scale المناسب
    float sizeX=maxX-minX;
    float sizeY=maxY-minY;
    float sizeZ=maxZ-minZ;
    printf("Model Dimensions: X=%.2f, Y=%.2f, Z=%.2f\n",sizeX,sizeY,sizeZ);
}

void Model3DS::Draw() {
    // ... (نفس كود الرسم السابق تماماً) ...
    glBegin(GL_TRIANGLES);
    for(const auto& face:faces){
        if(face.a>=vertices.size()||face.b>=vertices.size()||face.c>=vertices.size()) continue;

        Vertex v1=vertices[face.a];
        Vertex v2=vertices[face.b];
        Vertex v3=vertices[face.c];

        // حساب النورمال
        float ux=v2.x-v1.x,uy=v2.y-v1.y,uz=v2.z-v1.z;
        float vx=v3.x-v1.x,vy=v3.y-v1.y,vz=v3.z-v1.z;
        float nx=uy*vz-uz*vy;
        float ny=uz*vx-ux*vz;
        float nz=ux*vy-uy*vx;

        float len=sqrt(nx*nx+ny*ny+nz*nz);
        if(len>0){ nx/=len; ny/=len; nz/=len; }

        glNormal3f(nx,ny,nz);
        glVertex3f(v1.x,v1.y,v1.z);
        glVertex3f(v2.x,v2.y,v2.z);
        glVertex3f(v3.x,v3.y,v3.z);
    }
    glEnd();
}

bool Model3DS::Load(const char* filename) {
    FILE* f;
    fopen_s(&f,filename,"rb");
    if(!f) return false;

    fseek(f,0,SEEK_END);
    fileLength=ftell(f);
    fseek(f,0,SEEK_SET);

    while(ftell(f)<fileLength){
        ReadChunk(f);
    }

    fclose(f);

    // ✅ استدعاء التوسط بعد انتهاء القراءة
    CenterModel();

    return true;
}

// ... (باقي دوال القراءة ReadChunk, ReadVertexChunk... انسخها من الكود السابق كما هي) ...
void Model3DS::ReadChunk(FILE* f) {
    unsigned short chunkID;
    unsigned int chunkLength;
    if(fread(&chunkID,2,1,f)<1) return;
    if(fread(&chunkLength,4,1,f)<1) return;

    switch(chunkID){
    case 0x4D4D:
    case 0x3D3D:
    case 0x4000:
        break;
    case 0x4100:
        break;
    case 0x4110:
        ReadVertexChunk(f,chunkLength-6);
        break;
    case 0x4120:
        ReadFaceChunk(f,chunkLength-6);
        break;
    default:
        SkipChunk(f,chunkLength-6);
    }
}

void Model3DS::SkipChunk(FILE* f,int length) {
    fseek(f,length,SEEK_CUR);
}

void Model3DS::ReadVertexChunk(FILE* f,int length) {
    unsigned short numVerts;
    fread(&numVerts,2,1,f);
    for(int i=0; i<numVerts; i++){
        Vertex v;
        fread(&v.x,4,1,f);
        fread(&v.y,4,1,f);
        fread(&v.z,4,1,f);
        vertices.push_back(v);
    }
}

void Model3DS::ReadFaceChunk(FILE* f,int length) {
    unsigned short numFaces;
    fread(&numFaces,2,1,f);
    for(int i=0; i<numFaces; i++){
        Face face;
        unsigned short flags;
        fread(&face.a,2,1,f);
        fread(&face.b,2,1,f);
        fread(&face.c,2,1,f);
        fread(&flags,2,1,f);
        faces.push_back(face);
    }
}