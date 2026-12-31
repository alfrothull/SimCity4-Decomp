// cSC4RigidBodySimulator2D: tests one body against the immovable objects of a cell (called twice by 0x005BAF30). Classes as there.
#include <vector>
#include <algorithm>
#include <math.h>
#pragma intrinsic(fabs)
#include "cS3DVector3.h"
#include "cS3DVector2.h"

struct Body_005BAB40
{
    cS3DVector2 position;            // +0x0
    cS3DVector2 velocity;            // +0x8
    float height;             // +0x10
    char pad_0x14[0x14];
    float halfHeight;         // +0x28
    char pad_0x2c[0x1c];
    cS3DVector3 contactPoint;        // +0x48
    cS3DVector2 contactNormal;       // +0x54
    int contacts;             // +0x5c
    cS3DVector2 extent;              // +0x60
    int field_0x68;
    float cosine, sine;       // +0x6c
    int field_0x74;
    unsigned int cellRange;   // +0x78, column in the high half, row in the low half
    float Bottom() const { return height - halfHeight; }
    float Top() const { return height + halfHeight; }
};
bool FindContact_005BAB40(Body_005BAB40 *a, Body_005BAB40 *b, cS3DVector2 *normal, cS3DVector2 *point);                       // 0x5ba2f0
void ApplyImpulse_005BAB40(Body_005BAB40 *a, Body_005BAB40 *b, cS3DVector2 *normal, cS3DVector2 *point, cS3DVector2 *impulse);       // 0x5ba890
class cSC4RigidBodySimulator2D_005BAB40
{
public:
    void CollideWithObstacles(unsigned int cell, Body_005BAB40 *body, std::vector<Body_005BAB40 *> *obstacles);
};
bool IsCollisionCell_005BAB40(unsigned int key, unsigned int rangeA, unsigned int rangeB);   // 0x5ba010
// Bounding box test; the caller 0x005BAF30 makes the same one, in the same order, for two moving bodies.
inline bool Overlaps_005BAB40(const Body_005BAB40 *body, const Body_005BAB40 *obstacle)
{
    cS3DVector2 delta = obstacle->position - body->position;
    return fabs(delta.x) <= obstacle->extent.x + body->extent.x
        && fabs(delta.y) <= obstacle->extent.y + body->extent.y
        && fabs(body->height - obstacle->height) <= obstacle->halfHeight + body->halfHeight;
}
#pragma code_seg(".text$005BAB40")
void cSC4RigidBodySimulator2D_005BAB40::CollideWithObstacles(unsigned int cell, Body_005BAB40 *body, std::vector<Body_005BAB40 *> *obstacles)
{
    for (std::vector<Body_005BAB40 *>::iterator it = obstacles->begin(), last = obstacles->end(); it != last; ++it)
    {
        Body_005BAB40 *obstacle = *it;
        if (Overlaps_005BAB40(body, obstacle)
            && IsCollisionCell_005BAB40(cell, body->cellRange, obstacle->cellRange))
        {
            cS3DVector2 normal(0.0f, 0.0f);
            cS3DVector2 point(0.0f, 0.0f);
            if (FindContact_005BAB40(body, obstacle, &normal, &point))
            {
                cS3DVector2 impulse(0.0f, 0.0f);
                ApplyImpulse_005BAB40(body, obstacle, &normal, &point, &impulse);
                cS3DVector3 contact(point.x, (std::max(body->Bottom(), obstacle->Bottom()) + std::min(body->Top(), obstacle->Top())) * 0.5f, point.y);
                body->contacts++;
                obstacle->contacts++;
                body->contactPoint = obstacle->contactPoint = contact;
                body->contactNormal = obstacle->contactNormal = normal;
            }
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
