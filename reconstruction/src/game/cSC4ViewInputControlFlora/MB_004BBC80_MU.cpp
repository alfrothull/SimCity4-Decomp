//@@block 004BBC80
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct IView887_004BBC80 { V16 V16 V4 virtual bool Pick(int, int, cS3DVector3*, int); V4 V1 virtual void SetTime(unsigned, unsigned); };
struct IFlora887_004BBC80 { V4 V4 V4 V1 V1 V1 virtual bool Place(int, float, float, int); V1 virtual void* Find(int, cS3DVector3*, int); };
struct IClock887_004BBC80 { V4 V1 V1 virtual __int64 Now(); V1 virtual void Advance(__int64); };
struct ITerr887_004BBC80 { V4 V1 V1 virtual void Touch(float, float, int); };
struct ISnd887_004BBC80 { V1 V1 virtual void Release(); V4 V4 virtual void Post(unsigned, unsigned, int, int, int); };
struct SndRef887_004BBC80 { ISnd887_004BBC80* p; SndRef887_004BBC80(void*); };
void* SoundManager887_004BBC80();
int GenerateNewInstanceId887_004BBC80();
bool IsWaterTerrain887_004BBC80(float, float);
extern IClock887_004BBC80* g_b43d64_004BBC80;
extern ITerr887_004BBC80* g_b43d60_004BBC80;
extern void* g_b43cb8_004BBC80;
struct Flora887_004BBC80 {
  V16 V4 V4 V4 virtual void SetCursor(unsigned);
  char pad_0x8[0x1c - 8]; IView887_004BBC80* m1c; char pad_0x20[0x28 - 0x20]; int m28; IFlora887_004BBC80* m2c; bool hit; bool m31; char pad_0x32[0x38 - 0x32];
  __int64 m38; __int64 m40; char m48;
  bool OnMouseMove(int x, int y, unsigned flags);
};
#pragma code_seg(".text$004BBC80")
bool Flora887_004BBC80::OnMouseMove(int x, int y, unsigned flags)
{
    bool h = false;
    cS3DVector3 pt;
    if (m1c && m1c->Pick(x, y, &pt, 0))
    {
        if (m31)
        {
            if (g_b43d64_004BBC80->Now() >= m38)
            {
                if (m2c->Find(m28, &pt, 0))
                {
                    SndRef887_004BBC80 snd_004BBC80(g_b43cb8_004BBC80);
                    ISnd887_004BBC80* c_40 = snd_004BBC80.p;
                    if (c_40)
                    {
                        SoundManager887_004BBC80();
                        int id = GenerateNewInstanceId887_004BBC80();
                        c_40->Post(0xea451903, 0x49dc0c90, id, 0, 0);
                        c_40->Post(0xca45190f, id, (int)pt.x, (int)pt.y, (int)pt.z);
                    }
                    g_b43d64_004BBC80->Advance(m38);
                    m40 += m38;
                    m1c->SetTime((unsigned)m40, (unsigned)m38);
                    g_b43d60_004BBC80->Touch(pt.x, pt.z, 1);
                    if (c_40) c_40->Release();
                }
                else
                {
                    if (IsWaterTerrain887_004BBC80(pt.x, pt.z))
                    {
                        SetCursor(0xaa62c9d5);
                    }
                }
            }
            else
            {
                m48 = 1;
            }
        }
        else
        {
            if (m2c->Place(m28, pt.x, pt.z, 0))
            {
                h = true;
            }
        }
    }
    if (m48)
    {
        SetCursor(0xaa62c9d5);
    }
    else
    {
        SetCursor(0);
    }
    if (h != hit)
    {
        hit = h;
    }
    return true;
}
#pragma code_seg()




