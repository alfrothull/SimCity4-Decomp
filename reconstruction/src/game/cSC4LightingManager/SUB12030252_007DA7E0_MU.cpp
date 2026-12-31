#include "cS3DVector3.h"

extern "C" double sin(double);
extern "C" double cos(double);
#pragma intrinsic(sin, cos)

__forceinline cS3DVector3 operator*(float s, const cS3DVector3 &v) { return cS3DVector3(s * v.x, s * v.y, s * v.z); }

cS3DVector3 *CopyV3_007DA7E0(cS3DVector3 *first, cS3DVector3 *last, cS3DVector3 *dest, void *tag, int b);
void *MoveBytes_007DA7E0(void *d, const void *s, unsigned n);

struct VecV3_007DA7E0 {
    cS3DVector3 *start, *finish, *cap;
    void Overflow(cS3DVector3 *pos, const cS3DVector3 &x, char *tag, unsigned n, int atend);
    __forceinline void erase(cS3DVector3 *f, cS3DVector3 *l) {
        char tag;
        finish = CopyV3_007DA7E0(l, finish, f, &tag, 0);
    }
    __forceinline void clear() { erase(start, finish); }
    __forceinline void push_back(const cS3DVector3 &x) {
        char tag;
        if (finish != cap) {
            if (finish) *finish = x;
            finish++;
        } else {
            Overflow(finish, x, &tag, 1, 1);
        }
    }
};

__forceinline float *CopyF_007DA7E0(float *first, float *last, float *dest) {
    if (first == last) return dest;
    int n = (char *)last - (char *)first;
    return (float *)((char *)MoveBytes_007DA7E0(dest, first, n) + n);
}

struct VecF_007DA7E0 {
    float *start, *finish, *cap;
    void Overflow(float *pos, const float &x, char *tag, unsigned n, int atend);
    __forceinline void erase(float *f, float *l) { finish = CopyF_007DA7E0(l, finish, f); }
    __forceinline void clear() { erase(start, finish); }
    __forceinline void push_back(const float &x) {
        char tag;
        if (finish != cap) {
            if (finish) *finish = x;
            finish++;
        } else {
            Overflow(finish, x, &tag, 1, 1);
        }
    }
};

char PropF_007DA7E0(void *p, unsigned id, float *out);
char PropB_007DA7E0(void *p, unsigned id, char *out);
char PropI_007DA7E0(void *p, unsigned id, int *out);
char PropV_007DA7E0(void *p, unsigned id, int n, float *out);

extern float g_c50, g_c58, g_c5c, g_c60, g_c64, g_c68, g_c6c, g_c70, g_c78, g_c80, g_c84, g_c88, g_c8c, g_c90, g_c94, g_c98_007DA7E0;
extern char g_c54, g_e32c, g_e32d_007DA7E0;
extern float g_e330_007DA7E0;
extern int g_c7c_007DA7E0;
extern float g_e344[2], g_e34c_007DA7E0[3];
extern cS3DVector3 g_cbc, g_cc8, g_cd4_007DA7E0;

struct LightingMgr_007DA7E0 {
    char pad_u1[0x10];
    void *props;
    char pad_0x14[0x14];
    VecV3_007DA7E0 v28;
    VecF_007DA7E0 v34;
    VecV3_007DA7E0 v40;
    char pad_0x4c[0x24];
    cS3DVector3 v70;
    char pad_0x7c[0x10];
    cS3DVector3 v8c;
    cS3DVector3 v98;
    char pad_0xa4[0x34];
    cS3DVector3 vd8;
    char pad_0xe4[0x80];
    float f164;
    void ReadProperties();
};

#pragma code_seg(".text$007DA7E0")
void LightingMgr_007DA7E0::ReadProperties()
{
    if (props)
    {
        PropF_007DA7E0(props, 0x29189beb, &g_c50);
        PropB_007DA7E0(props, 0x29189bec, &g_c54);
        PropB_007DA7E0(props, 0x29189bed, &g_e32c);
        PropF_007DA7E0(props, 0x29189bee, &g_c58);
        PropB_007DA7E0(props, 0x29189bef, &g_e32d_007DA7E0);
        PropV_007DA7E0(props, 0x29189bf0, 3, &g_cbc.x);
        PropV_007DA7E0(props, 0x9b6d6ae, 3, &g_cc8.x);
        PropF_007DA7E0(props, 0x29189bf1, &g_c5c);
        PropF_007DA7E0(props, 0x29189bf2, &g_c60);
        PropF_007DA7E0(props, 0x29189bf3, &g_c64);
        PropV_007DA7E0(props, 0x29189bf4, 3, &g_cd4_007DA7E0.x);
        PropF_007DA7E0(props, 0x29189bf5, &g_c68);
        PropF_007DA7E0(props, 0x29189bf6, &g_c6c);
        PropF_007DA7E0(props, 0x29189bf7, &g_c70);
        PropF_007DA7E0(props, 0x85489cc, &g_c78);
        PropF_007DA7E0(props, 0x85489cd, &g_e330_007DA7E0);
        PropI_007DA7E0(props, 0x85489c8, &g_c7c_007DA7E0);
        PropV_007DA7E0(props, 0x85489c9, 2, g_e344);
        PropF_007DA7E0(props, 0x85489ca, &g_c80);
        PropV_007DA7E0(props, 0x85489cb, 3, g_e34c_007DA7E0);
        PropF_007DA7E0(props, 0x85489ce, &g_c84);
        PropF_007DA7E0(props, 0x85489cf, &g_c88);
        PropF_007DA7E0(props, 0x85489d0, &g_c8c);
        PropF_007DA7E0(props, 0x85489d1, &g_c90);
        PropF_007DA7E0(props, 0x85489d2, &g_c94);
        PropF_007DA7E0(props, 0x85489d3, &g_c98_007DA7E0);
    }
    v8c = g_cbc;
    v98 = g_cbc;
    v70 = g_c50 * v8c;
    f164 = g_c68;
    v28.clear();
    v28.push_back(g_cc8);
    v28.push_back(g_cc8);
    v28.push_back(g_cbc);
    v28.push_back(g_cbc);
    v28.push_back(g_cbc);
    v28.push_back(g_cbc);
    v28.push_back(g_cc8);
    v28.push_back(g_cc8);
    v34.clear();
    {
        float zero = 0.0f;
        v34.push_back(zero);
    }
    v34.push_back(g_c68);
    v34.push_back(g_c68);
    {
        float zero = 0.0f;
        v34.push_back(zero);
    }
    v40.clear();
    v40.push_back(g_cd4_007DA7E0);
    float pitch = g_c88 * 0.017453292f;
    float yaw = g_c84 * 0.017453292f;
    float cp = (float)cos(pitch);
    cS3DVector3 dir(-((float)sin(yaw) * cp), (float)sin(pitch), (float)cos(yaw) * cp);
    vd8 = -dir;
}
#pragma code_seg()
// submitted: wave13-c; model claude-opus-5-5
