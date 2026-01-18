#include "CollisionSystem.h"
#include <algorithm> // for std::abs
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// 1. الكونستركتور
CollisionManager::CollisionManager(float rRotunda): rotundaRadius(rRotunda) {}

// 2. الديستركتور
CollisionManager::~CollisionManager() {
    for(auto c:obstacles) delete c;
    obstacles.clear();
}

// 3. إضافة العقبات (سيارات، أعمدة)
void CollisionManager::addObstacle(float x,float z,float radius) {
    obstacles.push_back(new Collider(COL_CIRCLE_OBSTACLE,x,z,radius));
}

// 4. تعريف مناطق الأجنحة (للسماح بالعبور)
void CollisionManager::addWingZone(float angle,float width,float length,float startDist) {
    wings.push_back({angle,width,length,startDist});
}

// 5. تعريف أبواب الأجنحة
Collider* CollisionManager::addDoorCollider(float x,float z,float r) {
    Collider* c=new Collider(COL_DYNAMIC_DOOR,x,z,r);
    obstacles.push_back(c);
    return c;
}

// 🔥 6. الدالة الرئيسية (المنطق المعدل للحرية الخارجية) 🔥
bool CollisionManager::checkCollision(float x,float z) {
    // ---------------------------------------------------------
    // أولاً: فحص العوائق الصلبة (Universal Obstacles)
    // هذا يمنعك من المشي خلال السيارات سواء كنت في الداخل أو الخارج
    // ---------------------------------------------------------
    for(auto* c:obstacles){
        if(!c->active) continue; // تخطي الأبواب المفتوحة
        float dx=x-c->x;
        float dz=z-c->z;
        // إذا المسافة أقل من نصف القطر -> تصادم
        if((dx*dx+dz*dz)<(c->radius*c->radius)) return true;
    }

    // ---------------------------------------------------------
    // ثانياً: منطق الجدران والحرية (Walls & Freedom Logic)
    // ---------------------------------------------------------
    float distSq=x*x+z*z;
    float dist=sqrt(distSq);

    float wallThickness=0.5f; // سماكة الجدار الزجاجي
    float innerLimit=rotundaRadius-wallThickness; // 27.5
    float outerLimit=rotundaRadius+wallThickness; // 28.5

    // الحالة A: أنت في عمق المركز (الداخل)
    // مسموح الحركة (طالما لم تصدم سيارة في الخطوة الأولى)
    if(dist<innerLimit){
        return false; // آمن
    }

    // الحالة B: أنت في الخارج تماماً (الحديقة والمواقف)
    // مسموح الحركة بحرية تامة
    if(dist>outerLimit){
        // [اختياري] هنا يمكنك إضافة حدود للعالم (مثلاً 200 متر) إذا أردت
        // if (dist > 200.0f) return true; // حدود الخريطة النهائية
        return false; // آمن، تحرك بحرية في الخارج
    }

    // الحالة C: أنت الآن داخل "سمك الجدار" (بين 27.5 و 28.5)
    // هنا يجب أن نمنع الحركة إلا إذا كنت تعبر من "بوابة"
    for(const auto& w:wings){
        // نحول إحداثيات اللاعب لنظام الجناح لنفحص مكانه
        float rad=-w.angleDeg*(float)M_PI/180.0f;

        // تدوير النقطة
        float rotX=x*cos(rad)-z*sin(rad);

        // هل أنت في منتصف الممر (البوابة)؟
        // عرض البوابة هو w.width
        if(std::abs(rotX)<(w.width/2.0f-wallThickness)){
            return false; // نعم، أنت تعبر من خلال البوابة (آمن)
        }
    }

    // إذا وصلنا هنا، فأنت تحاول عبور الجدار الزجاجي الصلب -> تصادم!
    return true;
}   