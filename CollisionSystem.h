#ifndef COLLISION_SYSTEM_H
#define COLLISION_SYSTEM_H

#include <vector>
#include <cmath>

// √‰Ê«⁄ «· ’«œ„
enum ColliderType{
    COL_CIRCLE_OBSTACLE, // √⁄„œ…° ”Ì«—« ° „‰’… „—ﬂ“Ì…
    COL_DYNAMIC_DOOR     // √»Ê«» („€·ﬁ=⁄«∆ﬁ° „› ÊÕ=„”„ÊÕ)
};

struct Collider{
    ColliderType type;
    bool active;
    float x,z,radius;

    Collider(ColliderType t,float _x,float _z,float _r)
        : type(t),x(_x),z(_z),radius(_r),active(true) {
    }
};

// ÂÌﬂ· · ⁄—Ì› «·„‰ÿﬁ… «·„”„ÊÕ «·„‘Ì ›ÌÂ« («·Ã‰«Õ)
struct WalkableWing{
    float angleDeg;
    float width;
    float length;
    float startDist;
};

class CollisionManager{
private:
    std::vector<Collider*> obstacles;
    std::vector<WalkableWing> wings;
    float rotundaRadius;

public:
    CollisionManager(float rRotunda);
    ~CollisionManager();

    void addObstacle(float x,float z,float radius);
    void addWingZone(float angle,float width,float length,float startDist);
    Collider* addDoorCollider(float x,float z,float r);

    bool checkCollision(float x,float z);
};

#endif