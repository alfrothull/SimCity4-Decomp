//@@block 005704D0
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#pragma intrinsic(sqrt)
template <class T> struct W_prmw_005704D0 { T v; W_prmw_005704D0() {} W_prmw_005704D0(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_005704D0 &operator=(T x) { v = x; return *this; } };
struct IStation_005704D0 { V1 V1 virtual void Release(); V4 V4 V4 virtual void GetPos(cS3DVector3 *p); };
struct StInfo_005704D0 { IStation_005704D0 *p; void *buf; char pad_0xad[0x2c]; };
void __cdecl FUN_0090cf63_005704D0(void *p);
struct WMgr_005704D0 {
    bool RequestBerth(IStation_005704D0 *s, void *w);
    bool RequestQueueSpot(IStation_005704D0 *s, void *w);
};
struct IWSrc_005704D0 { V16 V16 V4 V4 V4 V1 V1 virtual WMgr_005704D0 *Get(); };
extern IWSrc_005704D0 *DAT_00b43cec_005704D0;
extern float DAT_00b22a80_005704D0;
__forceinline float Dist_005704D0(const cS3DVector3 &a, const cS3DVector3 &b)
{
    cS3DVector3 d;
    d.x = a.x - b.x; d.y = a.y - b.y; d.z = a.z - b.z;
    return (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
}
struct Watercraft_005704D0 {
    V16 V16 V16 V4 virtual void SetState_005704D0(int s, int a, float b, int c, int d, bool e, int f);
    virtual void Dock_005704D0(); V4 V1 virtual int GetState_005704D0();
    char pad_0x4[0x40 - 4]; cS3DVector3 pos; char pad_0x4c[0x3d4 - 0x4c]; W_prmw_005704D0<float> range;
    StInfo_005704D0 *Ferry_OtherStationInformation_005704D0(StInfo_005704D0 *out);
    void Ferry_DockRequests();
};
template <class T> inline T *W_addr_005704D0(T &r) { return &r; }
#pragma code_seg(".text$005704D0")
void Watercraft_005704D0::Ferry_DockRequests()
{
    StInfo_005704D0 tmp;
    {
        IStation_005704D0 *st = Ferry_OtherStationInformation_005704D0(&tmp)->p;
        if (tmp.buf)
        {
            FUN_0090cf63_005704D0(tmp.buf);
        }
        if (tmp.p)
        {
            tmp.p->Release();
        }
        if (st)
        {
            cS3DVector3 sp_005704D0(DAT_00b22a80_005704D0, DAT_00b22a80_005704D0, DAT_00b22a80_005704D0);
            st->GetPos(&sp_005704D0);
            if (Dist_005704D0(pos, sp_005704D0) < range)
            {
                WMgr_005704D0 *m = DAT_00b43cec_005704D0->Get();
                if (m)
                {
                    if (GetState_005704D0() != 0x4b)
                    {
                        if (m->RequestBerth(st, this))
                            SetState_005704D0(0x4a, 0, -1.0f, 0, 0, 0, 0);
                        else if (m->RequestQueueSpot(st, this))
                            SetState_005704D0(0x4b, 0, -1.0f, 0, 0, 0, 0);
                        else
                            SetState_005704D0(0x49, 0, -1.0f, 0, 0, 0, 0);
                    }
                    else if (m->RequestBerth(st, this))
                    {
                        Dock_005704D0();
                        SetState_005704D0(0x4a, 0, -1.0f, 0, 0, 0, 0);
                    }
                }
            }
        }
    }
}
#pragma code_seg()
// submitted: wave12-b; model claude-opus-5-5
