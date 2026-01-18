//#include "ConnectorBase.h"
//#include "Material.h" 
//#include <GL/freeglut.h>
//#include <cmath>
//
//ConnectorBase::ConnectorBase(float w,float h,float l,float startD,float rot)
//    : width(w),height(h),length(l),startDist(startD),rotationY(rot)
//{
//}
//
//void ConnectorBase::draw() {
//    glPushMatrix();
//    glRotatef(rotationY,0.0f,1.0f,0.0f);
//    glTranslatef(0.0f,0.0f,startDist);
//
//    // 1. ضمان عدم وجود تكستشر يؤثر على الألوان
//    glDisable(GL_TEXTURE_2D);
//
//    // Logic to distinguish Back (Monumental) from Front (Standard)
//    bool isMonumental=(length>15.0f);
//
//    // Dimensions & Parameters
//    float floorThickness=0.25f;
//    float wallThickness=0.6f;
//    float soffitThick=0.3f;
//    float gapThick=0.2f;
//    float capThick=0.3f;
//    float totalRoofThick=soffitThick+gapThick+capThick;
//    float baseOverhang=0.2f;
//    float capOverhang=0.7f;
//
//    float colSpacing=4.0f;
//    float colWidth=isMonumental?0.55f:0.45f;
//    float colDepth=0.25f;
//
//    float portalDepth=isMonumental?1.4f:1.0f;
//    float portalThick=isMonumental?(wallThickness+0.5f):(wallThickness+0.3f);
//
//    float overlapStart=0.8f;
//    float overlapEnd=0.8f;
//    float zStart=-overlapStart;
//    float zEnd=length+overlapEnd;
//
//    // --- 1. FLOOR SLAB ---
//    Material::apply(MAT_DARK_ACCENT);
//    // 🔥 FIX: لون الأرضية (رمادي غامق)
//    glColor3f(0.2f,0.2f,0.2f);
//
//    glBegin(GL_QUADS);
//    glNormal3f(0.0f,1.0f,0.0f);
//    glVertex3f(-width/2.0f,floorThickness,zStart);
//    glVertex3f(width/2.0f,floorThickness,zStart);
//    glVertex3f(width/2.0f,floorThickness,zEnd);
//    glVertex3f(-width/2.0f,floorThickness,zEnd);
//
//    // Sides
//    glNormal3f(-1.0f,0.0f,0.0f);
//    glVertex3f(-width/2.0f,0.0f,zStart); glVertex3f(-width/2.0f,floorThickness,zStart);
//    glVertex3f(-width/2.0f,floorThickness,zEnd); glVertex3f(-width/2.0f,0.0f,zEnd);
//    glNormal3f(1.0f,0.0f,0.0f);
//    glVertex3f(width/2.0f,0.0f,zStart); glVertex3f(width/2.0f,floorThickness,zStart);
//    glVertex3f(width/2.0f,floorThickness,zEnd); glVertex3f(width/2.0f,0.0f,zEnd);
//    glEnd();
//
//    // --- 2. SIDE WALLS ---
//    Material::apply(MAT_CONCRETE);
//    // 🔥 FIX: لون الجدران (خرسانة فاتحة)
//    glColor3f(0.6f,0.6f,0.65f);
//
//    // Left Wall
//    glPushMatrix();
//    glTranslatef((-width/2.0f)+(wallThickness/2.0f),height/2.0f,(zStart+zEnd)/2.0f);
//    glScalef(wallThickness,height,(zEnd-zStart));
//    glutSolidCube(1.0f);
//    glPopMatrix();
//
//    // Right Wall
//    glPushMatrix();
//    glTranslatef((width/2.0f)-(wallThickness/2.0f),height/2.0f,(zStart+zEnd)/2.0f);
//    glScalef(wallThickness,height,(zEnd-zStart));
//    glutSolidCube(1.0f);
//    glPopMatrix();
//
//    // --- 3. TRANSITIONAL PORTALS ---
//    Material::apply(MAT_DARK_ACCENT);
//    // 🔥 FIX: لون البوابات (إطار داكن)
//    glColor3f(0.15f,0.15f,0.15f);
//
//    // Start Portal
//    glPushMatrix();
//    glTranslatef((-width/2.0f)+(wallThickness/2.0f),height/2.0f,zStart+(portalDepth/2.0f));
//    glScalef(portalThick,height,portalDepth);
//    glutSolidCube(1.0f);
//    glPopMatrix();
//    glPushMatrix();
//    glTranslatef((width/2.0f)-(wallThickness/2.0f),height/2.0f,zStart+(portalDepth/2.0f));
//    glScalef(portalThick,height,portalDepth);
//    glutSolidCube(1.0f);
//    glPopMatrix();
//    // Lintel
//    glPushMatrix();
//    glTranslatef(0.0f,height-(totalRoofThick*0.8f),zStart+(portalDepth/2.0f));
//    glScalef(width+(baseOverhang*2.0f),totalRoofThick*0.8f,portalDepth);
//    glutSolidCube(1.0f);
//    glPopMatrix();
//
//    // End Portal
//    glPushMatrix();
//    glTranslatef((-width/2.0f)+(wallThickness/2.0f),height/2.0f,zEnd-(portalDepth/2.0f));
//    glScalef(portalThick,height,portalDepth);
//    glutSolidCube(1.0f);
//    glPopMatrix();
//    glPushMatrix();
//    glTranslatef((width/2.0f)-(wallThickness/2.0f),height/2.0f,zEnd-(portalDepth/2.0f));
//    glScalef(portalThick,height,portalDepth);
//    glutSolidCube(1.0f);
//    glPopMatrix();
//    // Lintel
//    glPushMatrix();
//    glTranslatef(0.0f,height-(totalRoofThick*0.8f),zEnd-(portalDepth/2.0f));
//    glScalef(width+(baseOverhang*2.0f),totalRoofThick*0.8f,portalDepth);
//    glutSolidCube(1.0f);
//    glPopMatrix();
//
//    // --- 4. COLUMNS & PLINTHS ---
//    int numBays=(int)(length/colSpacing);
//    for(int i=1; i<numBays; ++i){
//        float zPos=i*colSpacing;
//        if(zPos>length-1.0f) continue;
//        float totalColDepth=wallThickness+(colDepth*2.0f);
//
//        Material::apply(MAT_CONCRETE);
//        glColor3f(0.6f,0.6f,0.65f); // Concrete Color
//
//        glPushMatrix();
//        glTranslatef((-width/2.0f)+(wallThickness/2.0f),height/2.0f,zPos);
//        glScalef(totalColDepth,height,colWidth);
//        glutSolidCube(1.0f);
//        glPopMatrix();
//
//        glPushMatrix();
//        glTranslatef((width/2.0f)-(wallThickness/2.0f),height/2.0f,zPos);
//        glScalef(totalColDepth,height,colWidth);
//        glutSolidCube(1.0f);
//        glPopMatrix();
//
//        // Plinth (Base)
//        Material::apply(MAT_DARK_ACCENT);
//        glColor3f(0.15f,0.15f,0.15f); // Dark Base
//
//        float plinthHeight=0.4f;
//        float plinthExtra=0.05f;
//        glPushMatrix();
//        glTranslatef((-width/2.0f)+(wallThickness/2.0f),floorThickness+(plinthHeight/2.0f),zPos);
//        glScalef(totalColDepth+plinthExtra,plinthHeight,colWidth+plinthExtra);
//        glutSolidCube(1.0f);
//        glPopMatrix();
//        glPushMatrix();
//        glTranslatef((width/2.0f)-(wallThickness/2.0f),floorThickness+(plinthHeight/2.0f),zPos);
//        glScalef(totalColDepth+plinthExtra,plinthHeight,colWidth+plinthExtra);
//        glutSolidCube(1.0f);
//        glPopMatrix();
//
//        // Beam
//        Material::apply(MAT_CONCRETE);
//        glColor3f(0.6f,0.6f,0.65f); // Concrete Beam
//
//        glPushMatrix();
//        glTranslatef(0.0f,height-(totalRoofThick*0.8f),zPos);
//        glScalef(width+(baseOverhang*1.5f),soffitThick,colWidth);
//        glutSolidCube(1.0f);
//        glPopMatrix();
//    }
//
//    // --- 5. ROOF SYSTEM ---
//    float y1=height-totalRoofThick;
//    float y2=y1+soffitThick;
//    float y3=y2+gapThick;
//    float y4=y3+capThick;
//
//    // A. Soffit
//    Material::apply(MAT_CONCRETE);
//    glColor3f(0.7f,0.7f,0.7f); // Lighter Concrete for soffit
//
//    glBegin(GL_QUADS);
//    glNormal3f(0.0f,-1.0f,0.0f);
//    glVertex3f(-width/2.0f-baseOverhang,y1,zStart); glVertex3f(width/2.0f+baseOverhang,y1,zStart);
//    glVertex3f(width/2.0f+baseOverhang,y1,zEnd);    glVertex3f(-width/2.0f-baseOverhang,y1,zEnd);
//
//    // Sides
//    glNormal3f(-1.0f,0.0f,0.0f);
//    glVertex3f(-width/2.0f-baseOverhang,y1,zStart); glVertex3f(-width/2.0f-baseOverhang,y2,zStart);
//    glVertex3f(-width/2.0f-baseOverhang,y2,zEnd);    glVertex3f(-width/2.0f-baseOverhang,y1,zEnd);
//    glNormal3f(1.0f,0.0f,0.0f);
//    glVertex3f(width/2.0f+baseOverhang,y1,zStart); glVertex3f(width/2.0f+baseOverhang,y2,zStart);
//    glVertex3f(width/2.0f+baseOverhang,y2,zEnd);    glVertex3f(width/2.0f+baseOverhang,y1,zEnd);
//    glEnd();
//
//    // B. Reveal
//    Material::apply(MAT_DARK_ACCENT);
//    glColor3f(0.1f,0.1f,0.1f); // Black Gap
//
//    float gapInset=0.15f;
//    glBegin(GL_QUADS);
//    glNormal3f(-1.0f,0.0f,0.0f);
//    glVertex3f(-width/2.0f-baseOverhang+gapInset,y2,zStart); glVertex3f(-width/2.0f-baseOverhang+gapInset,y3,zStart);
//    glVertex3f(-width/2.0f-baseOverhang+gapInset,y3,zEnd); glVertex3f(-width/2.0f-baseOverhang+gapInset,y2,zEnd);
//    glNormal3f(1.0f,0.0f,0.0f);
//    glVertex3f(width/2.0f+baseOverhang-gapInset,y2,zStart); glVertex3f(width/2.0f+baseOverhang-gapInset,y3,zStart);
//    glVertex3f(width/2.0f+baseOverhang-gapInset,y3,zEnd); glVertex3f(width/2.0f+baseOverhang-gapInset,y2,zEnd);
//    glEnd();
//
//    // C. Roof Cap
//    Material::apply(MAT_METAL);
//    // 🔥 FIX: لون غطاء السقف المعدني (فضي/رمادي فاتح)
//    // هذا ضروري لأن MAT_METAL لم يعد يفرض لوناً
//    glColor3f(0.7f,0.7f,0.75f);
//
//    glBegin(GL_QUADS);
//    glNormal3f(0.0f,1.0f,0.0f);
//    glVertex3f(-width/2.0f-capOverhang,y4,zStart); glVertex3f(width/2.0f+capOverhang,y4,zStart);
//    glVertex3f(width/2.0f+capOverhang,y4,zEnd);    glVertex3f(-width/2.0f-capOverhang,y4,zEnd);
//
//    // Sides
//    glNormal3f(-1.0f,0.0f,0.0f);
//    glVertex3f(-width/2.0f-capOverhang,y3,zStart); glVertex3f(-width/2.0f-capOverhang,y4,zStart);
//    glVertex3f(-width/2.0f-capOverhang,y4,zEnd);    glVertex3f(-width/2.0f-capOverhang,y3,zEnd);
//    glNormal3f(1.0f,0.0f,0.0f);
//    glVertex3f(width/2.0f+capOverhang,y3,zStart); glVertex3f(width/2.0f+capOverhang,y4,zStart);
//    glVertex3f(width/2.0f+capOverhang,y4,zEnd);    glVertex3f(width/2.0f+capOverhang,y3,zEnd);
//    glEnd();
//
//    glPopMatrix();
//}