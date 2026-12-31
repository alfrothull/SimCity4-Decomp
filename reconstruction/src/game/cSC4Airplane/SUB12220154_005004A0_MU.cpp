#include "cS3DVector3.h"

extern "C" double __cdecl acos(double);
#pragma intrinsic(sqrt, acos)
extern const float g_one_b098f4_005004A0;
extern const float g_minTurn_b0992c_005004A0;
extern const float g_done_b09930_005004A0;
inline void Normalize(cS3DVector3 &v)
{
        float inv = g_one_b098f4_005004A0 / (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    }
__forceinline float Clamp_005004A0(float value, float low, float high) { return value < low ? low : (value > high ? high : value); }
struct cSC4Airplane_005004A0 {
    char pad_0x000[0x58];
    cS3DVector3 forward;        // +0x58
    char pad_0x064[0x1ec - 0x64];
    int state;                  // +0x1ec
    char pad_0x1f0[4];
    float yawRate;              // +0x1f4
    float rollRate;             // +0x1f8
    char pad_0x1fc[0x308 - 0x1fc];
    float maxYawAcceleration;   // +0x308
    char pad_0x30c[0x328 - 0x30c];
    float maxRollAcceleration;  // +0x328
    int AI_TurnToVector(const cS3DVector3 &direction, float dt);
};
#pragma code_seg(".text$005004A0")
int cSC4Airplane_005004A0::AI_TurnToVector(const cS3DVector3 &direction, float dt)
{
    cS3DVector3 target(direction.x, 0.0f, direction.z);
    Normalize(target);
    cS3DVector3 heading_005004A0(forward.x, 0.0f, forward.z);
    Normalize(heading_005004A0);
    cS3DVector3 turn = target.Cross(heading_005004A0);
    float angle = (float)acos(Clamp_005004A0(target.Dot(heading_005004A0), -1.0f, 1.0f));
    if (angle > g_minTurn_b0992c_005004A0)
    {
        float limit = dt * maxYawAcceleration;
        yawRate += Clamp_005004A0(turn.y - yawRate, -limit, limit);
    }
    float roll = turn.y;
    if (state <= 1)
    {
        if (turn.y < -0.2f)
            roll = -0.2f;
        else if (turn.y > 0.2f)
            roll = 0.2f;
    }
    float limit = dt * maxRollAcceleration;
    rollRate += Clamp_005004A0(roll - rollRate, -limit, limit);
    if (angle < g_done_b09930_005004A0)
        return 1;
    return 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
