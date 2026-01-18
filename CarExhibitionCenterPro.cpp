#include <GL/freeglut.h>
#include "FPSCamera.h"
#include "World.h"
#include <iostream>

// --- Global Objects ---
FPSCamera* camera=nullptr;
World* world=nullptr;

const int WINDOW_WIDTH=1280;
const int WINDOW_HEIGHT=720;
const float MOVEMENT_SPEED=40.0f;
const float MOUSE_SENSITIVITY=0.1f;

bool keyStates[256];
bool isDragging=false;
int lastMouseX=0,lastMouseY=0;
int lastTime=0;

void updateProjection();

// ملف main.cpp - دالة init المعدلة
void init() {
    // لون السماء
    glClearColor(0.53f,0.81f,0.92f,1.0f);

    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);

    // --- إعدادات الإضاءة الأساسية للعالم الخارجي ---
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);
    // --------------------------------------------
// FOG (Atmospheric Depth Cue)
// --------------------------------------------
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_FOG);
    glEnable(GL_NORMALIZE);
    GLfloat fogColor[]={0.53f,0.81f,0.92f,1.0f}; // نفس لون السماء
    glFogfv(GL_FOG_COLOR,fogColor);

    // Linear fog (أنظف للمشاريع المعمارية)
    glFogi(GL_FOG_MODE,GL_LINEAR);

    // يبدأ تدريجيًا بعد الموقع
    glFogf(GL_FOG_START,300.0f);

    // يندمج بالكامل مع السماء
    glFogf(GL_FOG_END,900.0f);

    // اختيارية: جودة أعلى
    glHint(GL_FOG_HINT,GL_NICEST);

    // ✅ إعادة تفعيل Color Material لباقي العالم
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE);

    // ✅ إضاءة محيطية متوسطة (ليست ساطعة جداً ولا مظلمة) للعالم الخارجي
    // هذا سيجعل الألوان الخارجية تظهر بوضوح
    GLfloat lightAmb[]={0.5f,0.5f,0.55f,1.0f};
    GLfloat lightDiff[]={1.0f,1.0f,1.0f,1.0f}; // شمس بيضاء ساطعة
    GLfloat lightSpec[]={0.5f,0.5f,0.5f,1.0f};
    GLfloat lightPos[]={100.0f,500.0f,200.0f,1.0f}; // شمس مرتفعة

    glLightfv(GL_LIGHT0,GL_POSITION,lightPos);
    glLightfv(GL_LIGHT0,GL_AMBIENT,lightAmb);
    glLightfv(GL_LIGHT0,GL_DIFFUSE,lightDiff);
    glLightfv(GL_LIGHT0,GL_SPECULAR,lightSpec);

    // ضوء عالمي متوسط
    GLfloat global_ambient[]={0.3f,0.3f,0.3f,1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,global_ambient);

    // تفعيل الشفافية
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

    for(int i=0; i<256; i++) keyStates[i]=false;

    camera=new FPSCamera(0.0f,8.0f,40.0f);
    world=new World();
    lastTime=glutGet(GLUT_ELAPSED_TIME);
}
void idle() {
    int currentTime=glutGet(GLUT_ELAPSED_TIME);
    float dt=(currentTime-lastTime)/1000.0f;
    lastTime=currentTime;

    if(!camera||!world) return;

    world->updateInteraction(camera->getX(),camera->getZ());

    float moveAmt=MOVEMENT_SPEED*dt;
    float dForward=0.0f;
    float dRight=0.0f;

    if(keyStates['w']||keyStates['W']) dForward+=moveAmt;
    if(keyStates['s']||keyStates['S']) dForward-=moveAmt;
    if(keyStates['d']||keyStates['D']) dRight-=moveAmt;
    if(keyStates['a']||keyStates['A']) dRight+=moveAmt;

    // الطيران
    if(keyStates['e']||keyStates['E']) camera->moveUp(moveAmt);
    // الهبوط (مع حد أدنى للأرض)
    if(keyStates['q']||keyStates['Q']){
        if(camera->getY()>1.0f) camera->moveUp(-moveAmt);
    }

    // الحركة والتصادم
    if(dForward!=0.0f||dRight!=0.0f){
        float oldX=camera->getX();
        float oldZ=camera->getZ();

        camera->move(dForward,dRight);

        float newX=camera->getX();
        float newZ=camera->getZ();

        // إلغاء التصادم عند الطيران العالي
        bool isFlyingHigh=(camera->getY()>10.0f);

        if(!isFlyingHigh&&world->checkCollision(newX,newZ)){
            camera->setPosition(oldX,camera->getY(),oldZ);
        }
    }

    glutPostRedisplay();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if(camera) camera->updateView();

    glColor3f(1.0f,1.0f,1.0f); // Reset Color

    // 🆕 التعديل هنا: تمرير موقع الكاميرا
    if(world&&camera){
        world->draw(camera->getX(),camera->getZ());
    }

    glutSwapBuffers();
}

void reshape(int w,int h) {
    if(h==0) h=1;
    glViewport(0,0,w,h);
    updateProjection();
}

void updateProjection() {
    int w=glutGet(GLUT_WINDOW_WIDTH);
    int h=glutGet(GLUT_WINDOW_HEIGHT);
    if(h==0) h=1;
    float aspect=(float)w/(float)h;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float currentFOV=camera?camera->getFOV():45.0f;
    gluPerspective(currentFOV,aspect,1.0f,2000.0f);
    glMatrixMode(GL_MODELVIEW);
}
void keyDown(unsigned char key,int x,int y) {
    keyStates[key]=true;

   
    if(key=='f'||key=='F'){
        if(world) world->triggerInteraction();
    }

    
    if(key=='b'||key=='B'){
        if(world){
            std::cout<<"Switching Theme Mode..."<<std::endl;
            world->toggleSportWingTheme(); 
        }
    }
    
    // زر الخروج
    if(key==27){ // ESC
        exit(0);
    }
}

void keyUp(unsigned char key,int x,int y)
{ keyStates[key]=false; }

void mouseClick(int button,int state,int x,int y) {
    if(button==GLUT_LEFT_BUTTON){
        if(state==GLUT_DOWN){
            isDragging=true;
            lastMouseX=x; lastMouseY=y;
        } else{ isDragging=false; }
    }
}

void mouseMotion(int x,int y) {
    if(isDragging&&camera){
        float dx=(float)(x-lastMouseX);
        float dy=(float)(lastMouseY-y);
        camera->rotate(dx*MOUSE_SENSITIVITY,dy*MOUSE_SENSITIVITY);
        lastMouseX=x; lastMouseY=y;
    }
}

void mouseWheel(int wheel,int direction,int x,int y) {
    if(camera){
        float zoomAmount=(direction>0)?-2.0f:2.0f;
        camera->zoom(zoomAmount);
        updateProjection();
    }
}

void cleanup() {
    if(camera) delete camera;
    if(world) delete world;
}

int main(int argc,char** argv) {
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB|GLUT_DEPTH);
    glutCreateWindow(" ");
    glutFullScreen();

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyDown);
    glutKeyboardUpFunc(keyUp);
    glutMouseFunc(mouseClick);
    glutMotionFunc(mouseMotion);
    glutMouseWheelFunc(mouseWheel);

#ifdef FREEGLUT
    glutCloseFunc(cleanup);
#endif

    glutMainLoop();
    return 0;
}