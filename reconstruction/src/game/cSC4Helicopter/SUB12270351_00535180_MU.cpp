//@@block 00535180
extern const float g_one_b09b34_00535180;
struct DVec_00535180
{
    float x, y, z;
    DVec_00535180() {}
    DVec_00535180(float a, float b, float c) : x(a), y(b), z(c) {}
    DVec_00535180 &operator*=(float f) { x *= f; y *= f; z *= f; return *this; }
};
struct DXf_00535180 { unsigned char b0, b1; char pad[2]; float m[9]; float t[3]; float s; };
struct DModel_00535180 { char p[0x24]; DXf_00535180 xf; };
struct DDesc_00535180 { char p0[0xc]; float maxRoll; char p10[4]; float maxPitch; char p18[4]; float k1c; char p20[4]; float k24; };
struct DBody_00535180 {
    DDesc_00535180* desc; char p4[0x94 - 4]; DModel_00535180* model; char p98[0xd0 - 0x98]; float vx, vy, vz;
    char pdc[0x104 - 0xdc]; float out104; char p108[4]; float out10c; char p110[0x1c8 - 0x110]; float k1c8;
};
struct DHeli_00535180 { char p0[0x254]; DBody_00535180* body; float* controls; void AI_ControlMaintainPositionXZ(float dt); };
inline float Clamp_00535180(float v, float lo, float hi) { return (v < lo) ? lo : ((v > hi) ? hi : v); }
// One control step: from moves toward to, by at most limit.
inline float Step_00535180(float from, float to, float limit) { return Clamp_00535180(to - from, -limit, limit) + from; }
#pragma code_seg(".text$00535180")
void DHeli_00535180::AI_ControlMaintainPositionXZ(float dt)
{
    DBody_00535180* state = body;
    float* current = controls;
    DVec_00535180 velocity_00535180(state->vx * 0.3f, 0.0f, state->vz * 0.3f);
    DXf_00535180& xf = state->model->xf;
    DVec_00535180 local(velocity_00535180.x * xf.m[0] + velocity_00535180.y * xf.m[3] + velocity_00535180.z * xf.m[6],
        velocity_00535180.x * xf.m[1] + velocity_00535180.y * xf.m[4] + velocity_00535180.z * xf.m[7],
        velocity_00535180.x * xf.m[2] + velocity_00535180.y * xf.m[5] + velocity_00535180.z * xf.m[8]);
    float inv = g_one_b09b34_00535180 / xf.s;
    local *= inv;
    float roll = current[0];
    roll = Step_00535180(roll, local.x * 10.0f, dt * 100.0f);
    float pitch = -current[1];
    pitch = Step_00535180(pitch, local.z * -10.0f, dt * 100.0f);
    float stick = current[3];
    float newStick = Step_00535180(stick, 0.0f, dt * 100.0f);
    controls[0] = roll;
    controls[1] = -pitch;
    controls[3] = newStick;
    DDesc_00535180* desc = body->desc;
    body->out10c = Clamp_00535180(body->k1c8 * desc->k1c * pitch * 0.025f, -desc->maxPitch, desc->maxPitch);
    body->out104 = Clamp_00535180(roll * desc->k24 * 0.025f, -desc->maxRoll, desc->maxRoll);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
