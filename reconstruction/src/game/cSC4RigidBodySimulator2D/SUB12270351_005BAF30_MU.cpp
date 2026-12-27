#include <hash_map>
#include <list>
#include <vector>
#include <algorithm>
extern "C" double fabs(double);
extern "C" double sqrt(double);
#pragma intrinsic(fabs, sqrt)
template <class T> inline T Square_005BAF30(const T &value) { return value * value; }
struct Vec2_005BAF30
{
    float x, y;
    Vec2_005BAF30() {}
    Vec2_005BAF30(float px, float py) : x(px), y(py) {}
    Vec2_005BAF30(const Vec2_005BAF30 &o) : x(o.x), y(o.y) {}
    Vec2_005BAF30 &operator=(const Vec2_005BAF30 &o) { x = o.x; y = o.y; return *this; }
    Vec2_005BAF30 operator-(const Vec2_005BAF30 &o) const { return Vec2_005BAF30(x - o.x, y - o.y); }
    Vec2_005BAF30 operator+(const Vec2_005BAF30 &o) const { return Vec2_005BAF30(x + o.x, y + o.y); }
    Vec2_005BAF30 operator*(float f) const { return Vec2_005BAF30(x * f, y * f); }
    float Length() const { return (float)sqrt(Square_005BAF30(x) + Square_005BAF30(y)); }
};
struct Vec3_005BAF30
{
    float x, y, z;
    Vec3_005BAF30(float px, float py, float pz) : x(px), y(py), z(pz) {}
    Vec3_005BAF30 &operator=(const Vec3_005BAF30 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct Body_005BAF30
{
    Vec2_005BAF30 position;            // +0x0
    Vec2_005BAF30 velocity;            // +0x8
    float height;             // +0x10
    char pad_0x14[0x14];
    float halfHeight;         // +0x28
    char pad_0x2c[0x1c];
    Vec3_005BAF30 contactPoint;        // +0x48
    Vec2_005BAF30 contactNormal;       // +0x54
    int contacts;             // +0x5c
    Vec2_005BAF30 extent;              // +0x60
    int field_0x68;
    float cosine, sine;       // +0x6c
    int field_0x74;
    unsigned int cellRange;   // +0x78, column in the high half, row in the low half
    float GetHeight() const { return height; }
    float GetHalfHeight() const { return halfHeight; }
    float Bottom() const { return GetHeight() - GetHalfHeight(); }
    float Top() const { return GetHeight() + GetHalfHeight(); }
    Vec2_005BAF30 ToWorld(const Vec2_005BAF30 &v) const { return position + Vec2_005BAF30(cosine * v.x - v.y * sine, v.x * sine + cosine * v.y); }
};
bool FindContact_005BAF30(Body_005BAF30 *a, Body_005BAF30 *b, Vec2_005BAF30 *normal, Vec2_005BAF30 *point);                       // 0x5ba2f0
void ApplyImpulse_005BAF30(Body_005BAF30 *a, Body_005BAF30 *b, Vec2_005BAF30 *normal, Vec2_005BAF30 *point, Vec2_005BAF30 *impulse_005BAF30);       // 0x5ba890
void RelativeVelocity_005BAF30(Vec2_005BAF30 *out, Body_005BAF30 *a, Body_005BAF30 *b, Vec2_005BAF30 *point);                     // 0x5ba180
void RelativeMomentum_005BAF30(Vec2_005BAF30 *out, Body_005BAF30 *a, Body_005BAF30 *b, Vec2_005BAF30 *point);                     // 0x5ba210
struct Cell_005BAF30
{
    std::vector<Body_005BAF30 *> bodies;
    std::vector<Body_005BAF30 *> field_0xc;
    std::vector<Body_005BAF30 *> field_0x18;
};
struct Joint_005BAF30
{
    Body_005BAF30 *a, *b;
    Vec2_005BAF30 anchorA, anchorB;
    float slack;           // +0x18
    float breakLimit;      // +0x1c
};
typedef std::hash_map<unsigned int, Cell_005BAF30> CellMap_005BAF30;
class cSC4RigidBodySimulator2D_005BAF30
{
public:
    void Collide();   // name guessed: collision and joint pass
    void CollideWithObstacles_005BAF30(unsigned int cell, Body_005BAF30 *body, std::vector<Body_005BAF30 *> *obstacles);   // 0x5bab40
    char pad_0x0[0xc];
    std::list<Joint_005BAF30> joints;   // +0xc
    CellMap_005BAF30 cells;             // +0x10
};
#pragma code_seg(".text$005BAF30")
void cSC4RigidBodySimulator2D_005BAF30::Collide()
{
    for (CellMap_005BAF30::iterator it = cells.begin(); it != cells.end(); ++it)
    {
        unsigned int key = (*it).first;
        std::vector<Body_005BAF30 *>::iterator last = (*it).second.bodies.end();
        for (std::vector<Body_005BAF30 *>::iterator first = (*it).second.bodies.begin(); first != last; ++first)
        {
            Body_005BAF30 *a = *first;
            for (std::vector<Body_005BAF30 *>::iterator second = first + 1; second != last; ++second)
            {
                Body_005BAF30 *b = *second;
                Vec2_005BAF30 delta = b->position - a->position;
                if (fabs(delta.x) <= b->extent.x + a->extent.x
                    && fabs(delta.y) <= b->extent.y + a->extent.y
                    && fabs(a->GetHeight() - b->GetHeight()) <= b->GetHalfHeight() + a->GetHalfHeight()
                    && key == std::max(a->cellRange & 0xffff0000, b->cellRange & 0xffff0000) + std::max(a->cellRange & 0xffff, b->cellRange & 0xffff))
                {
                    Vec2_005BAF30 normal(0.0f, 0.0f);
                    Vec2_005BAF30 point(0.0f, 0.0f);
                    if (FindContact_005BAF30(a, b, &normal, &point))
                    {
                        Vec2_005BAF30 impulse_005BAF30(0.0f, 0.0f);
                        ApplyImpulse_005BAF30(a, b, &normal, &point, &impulse_005BAF30);
                        Vec3_005BAF30 contact_005BAF30(point.x, (std::max(a->Bottom(), b->Bottom()) + std::min(a->Top(), b->Top())) * 0.5f, point.y);
                        a->contacts++;
                        b->contacts++;
                        a->contactPoint = b->contactPoint = contact_005BAF30;
                        a->contactNormal = b->contactNormal = normal;
                    }
                }
            }
            CollideWithObstacles_005BAF30(key, a, &(*it).second.field_0xc);
            CollideWithObstacles_005BAF30(key, a, &(*it).second.field_0x18);
        }
    }
    std::list<Joint_005BAF30>::iterator last = joints.end();
    for (std::list<Joint_005BAF30>::iterator joint = joints.begin(); joint != last;)
    {
        Body_005BAF30 *a = (*joint).a;
        Body_005BAF30 *b = (*joint).b;
        Vec2_005BAF30 pointA = a->ToWorld((*joint).anchorA);
        Vec2_005BAF30 pointB = b->ToWorld((*joint).anchorB);
        Vec2_005BAF30 delta = pointB - pointA;
        if ((float)fabs(delta.Length()) > (*joint).slack)
        {
            Vec2_005BAF30 middle = (pointB + pointA) * 0.5f;
            Vec2_005BAF30 velocity;
            RelativeVelocity_005BAF30(&velocity, a, b, &middle);
            if (velocity.x * delta.x + delta.y * velocity.y >= 0.0f)
            {
                if (velocity.Length() > 1e-5f)
                {
                    Vec2_005BAF30 impulse_005BAF30(0.0f, 0.0f);
                    ApplyImpulse_005BAF30(a, b, &delta, &middle, &impulse_005BAF30);
                }
                Vec2_005BAF30 strain;
                RelativeMomentum_005BAF30(&strain, a, b, &middle);
                if (strain.Length() > (*joint).breakLimit)
                {
                    joint = joints.erase(joint);
                    continue;
                }
            }
        }
        ++joint;
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
