#include "ParkingZones.h"
#include "GroundLevels.h" 
#include <GL/freeglut.h>
#include <cmath>

// ==========================================
// ثوابت القياسات
// ==========================================
const float SLOT_WIDTH=5.0f;
const float SLOT_DEPTH=9.0f;
const float DRIVEWAY_WIDTH=12.0f;
const int SLOTS_PER_ROW=8;
ParkingZones::ParkingZones() {
    charger=new ChargingStation();
    serviceBldg=new ServiceBuilding(); // إنشاء المبنى
}

ParkingZones::~ParkingZones() {
    if(charger){ delete charger; charger=nullptr; }
    if(serviceBldg){ delete serviceBldg; serviceBldg=nullptr; }
}

// ==========================================
// Main Draw Function
// ==========================================

void ParkingZones::draw() {
    glDisable(GL_TEXTURE_2D);

    // مركز المواقف يبعد 150 عن المركز
    float distFromCenter=150.0f;
    float clusterDepth=(SLOT_DEPTH*2)+DRIVEWAY_WIDTH; // 30.0
    float clusterWidth=SLOTS_PER_ROW*SLOT_WIDTH;        // 40.0

    // 1. رسم الأرضيات والخطوط (كما هي)
    setPadMaterial();
    drawClusterPad(0.0f,-distFromCenter,clusterWidth,clusterDepth); // North
    drawClusterPad(0.0f,distFromCenter,clusterWidth,clusterDepth);  // South
    drawClusterPad(distFromCenter,0.0f,clusterDepth,clusterWidth);  // East
    drawClusterPad(-distFromCenter,0.0f,clusterDepth,clusterWidth); // West

    setLineMaterial();
    drawClusterLines(0.0f,-distFromCenter,clusterWidth,clusterDepth,false);
    drawClusterLines(0.0f,distFromCenter,clusterWidth,clusterDepth,false);
    drawClusterLines(distFromCenter,0.0f,clusterDepth,clusterWidth,true);
    drawClusterLines(-distFromCenter,0.0f,clusterDepth,clusterWidth,true);

    // -------------------------------------------------------------
    // التعديل الجديد: المحطات والمباني في الشرق والغرب
    // -------------------------------------------------------------

    // إعدادات الموقع
    // المواقف الشرقية والغربية عمودية، لذا السيارات تصطف على طول محور Z
    // صف الـ VIP هو الصف الأقرب للمركز (الداخلي)

    // --- المنطقة الشرقية (East) ---
    // المركز X = 150.
    // الصف الداخلي (VIP) يكون عند: 150 - (نصف العمق 15) + (نصف عمق الموقف 4.5) = 139.5
    float eastVipX=139.5f;

    // المبنى نضعه خلف المواقف (أبعد عن المركز) ليكون خلفية للمشهد
    // الموقع X للمبنى = 150 + 25 = 175
    float eastBldgX=175.0f;

    if(charger&&serviceBldg){
        // 1. توزيع الشواحن (East)
        // نوزعها على طول Z (من -15 إلى 15)
        for(float z=-15.0f; z<=15.0f; z+=10.0f){
            charger->draw(eastVipX,z,-90.0f); // دوران -90 لتواجه الغرب (المركز)
        }

        // 2. رسم المبنى (East)
        // نضعه في منتصف Z، ونوجهه ليقابل المواقف
        serviceBldg->draw(eastBldgX,0.0f,-90.0f);
    }

    // --- المنطقة الغربية (West) ---
    // المركز X = -150.
    // الصف الداخلي (VIP): -150 + 15 - 4.5 = -139.5
    float westVipX=-139.5f;
    float westBldgX=-175.0f;

    if(charger&&serviceBldg){
        // 1. توزيع الشواحن (West)
        for(float z=-15.0f; z<=15.0f; z+=10.0f){
            charger->draw(westVipX,z,90.0f); // دوران 90 لتواجه الشرق (المركز)
        }

        // 2. رسم المبنى (West)
        serviceBldg->draw(westBldgX,0.0f,90.0f);
    }
}

// الدوال المساعدة
void ParkingZones::drawClusterPad(float centerX,float centerZ,float w,float d) {
    float yLevel=GroundLevel::ROAD;
    float halfW=w/2.0f+1.0f;
    float halfD=d/2.0f+1.0f;

    glBegin(GL_QUADS);
    glNormal3f(0.0f,1.0f,0.0f);
    glVertex3f(centerX-halfW,yLevel,centerZ-halfD);
    glVertex3f(centerX+halfW,yLevel,centerZ-halfD);
    glVertex3f(centerX+halfW,yLevel,centerZ+halfD);
    glVertex3f(centerX-halfW,yLevel,centerZ+halfD);
    glEnd();
}

void ParkingZones::drawClusterLines(float centerX,float centerZ,float w,float d,bool isVertical) {
    float yLevel=GroundLevel::ROAD+0.02f;
    float lineThick=0.2f;

    glBegin(GL_QUADS);
    glNormal3f(0.0f,1.0f,0.0f);

    if(!isVertical){
        float startX=centerX-(w/2.0f);
        float row1_Z=centerZ-(d/2.0f);
        float row2_Z=centerZ+(d/2.0f)-SLOT_DEPTH;

        for(int i=0; i<=SLOTS_PER_ROW; i++){
            float currentX=startX+(i*SLOT_WIDTH);
            glVertex3f(currentX,yLevel,row1_Z);
            glVertex3f(currentX+lineThick,yLevel,row1_Z);
            glVertex3f(currentX+lineThick,yLevel,row1_Z+SLOT_DEPTH);
            glVertex3f(currentX,yLevel,row1_Z+SLOT_DEPTH);

            glVertex3f(currentX,yLevel,row2_Z);
            glVertex3f(currentX+lineThick,yLevel,row2_Z);
            glVertex3f(currentX+lineThick,yLevel,row2_Z+SLOT_DEPTH);
            glVertex3f(currentX,yLevel,row2_Z+SLOT_DEPTH);
        }
    } else{
        float startZ=centerZ-(d/2.0f);
        float row1_X=centerX-(w/2.0f);
        float row2_X=centerX+(w/2.0f)-SLOT_DEPTH;

        for(int i=0; i<=SLOTS_PER_ROW; i++){
            float currentZ=startZ+(i*SLOT_WIDTH);
            glVertex3f(row1_X,yLevel,currentZ);
            glVertex3f(row1_X+SLOT_DEPTH,yLevel,currentZ);
            glVertex3f(row1_X+SLOT_DEPTH,yLevel,currentZ+lineThick);
            glVertex3f(row1_X,yLevel,currentZ+lineThick);

            glVertex3f(row2_X,yLevel,currentZ);
            glVertex3f(row2_X+SLOT_DEPTH,yLevel,currentZ);
            glVertex3f(row2_X+SLOT_DEPTH,yLevel,currentZ+lineThick);
            glVertex3f(row2_X,yLevel,currentZ+lineThick);
        }
    }
    glEnd();
}

void ParkingZones::setPadMaterial() {
    GLfloat matAmbient[]={0.2f,0.2f,0.2f,1.0f};
    GLfloat matDiffuse[]={0.2f,0.2f,0.2f,1.0f};
    GLfloat matSpecular[]={0.1f,0.1f,0.1f,1.0f};
    GLfloat matShininess=10.0f;
    glMaterialfv(GL_FRONT,GL_AMBIENT,matAmbient);
    glMaterialfv(GL_FRONT,GL_DIFFUSE,matDiffuse);
    glMaterialfv(GL_FRONT,GL_SPECULAR,matSpecular);
    glMaterialf(GL_FRONT,GL_SHININESS,matShininess);
    glColor3f(0.2f,0.2f,0.2f);
}

void ParkingZones::setLineMaterial() {
    GLfloat matAmbient[]={0.9f,0.9f,0.9f,1.0f};
    GLfloat matDiffuse[]={0.9f,0.9f,0.9f,1.0f};
    GLfloat matSpecular[]={0.0f,0.0f,0.0f,1.0f};
    GLfloat matShininess=0.0f;
    glMaterialfv(GL_FRONT,GL_AMBIENT,matAmbient);
    glMaterialfv(GL_FRONT,GL_DIFFUSE,matDiffuse);
    glMaterialfv(GL_FRONT,GL_SPECULAR,matSpecular);
    glMaterialf(GL_FRONT,GL_SHININESS,matShininess);
    glColor3f(0.9f,0.9f,0.9f);
}