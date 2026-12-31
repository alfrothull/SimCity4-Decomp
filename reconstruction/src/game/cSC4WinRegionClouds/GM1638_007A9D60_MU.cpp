#include "cRZTimer.h"
#undef VP_
#undef VP
#undef V1
#undef V4
#undef V16
#undef V64
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#undef M
struct Vtx7A_007A9D60 { float x, y, z; unsigned char r, g, b, a; float u, v; };
struct Gr7A_007A9D60 {
    V1 V1 V1 virtual void Draw(int, int, int);
    V1 virtual void Verts(int, int, Vtx7A_007A9D60 *);
    V4 V4 V4 V1 V1 V1 virtual void Blend(int, int);
    V4 V1 V1 virtual void F70(int, int, int); virtual void F74(int, int, int);
    V4 V4 V4 V1 V1 virtual void Dis(int); virtual void En(int);
    V4 V1 virtual void FCC(int); virtual void FD0(int); virtual void FD4(int, int, int, int);
    V4 virtual void Tex(int, int);
};
struct Src7A_007A9D60 { V1 V1 V1 virtual Gr7A_007A9D60 *Get(); };
extern Src7A_007A9D60 *DAT_00b43ca0_007A9D60;
struct Rn7A_007A9D60 { double Uniform(); };
struct Cl7A_007A9D60 { float x, y, vx, vy; unsigned type; unsigned char alpha; };
struct Nd7A_007A9D60 { Nd7A_007A9D60 *next; Nd7A_007A9D60 *prev; Cl7A_007A9D60 c; };
struct Ls7A_007A9D60 { Nd7A_007A9D60 *head; void Push(const Cl7A_007A9D60 &); };
struct W7A_007A9D60 { void InitCloud(Cl7A_007A9D60 *); };
void __cdecl FUN_0090cf63_007A9D60(void *);
template<class T> __forceinline const T &mn7A_007A9D60(const T &a, const T &b) { return a < b ? a : b; }
class cSC4WinRegionClouds_007A9D60   // vtable 0x00AB88C0; derives from cGZWin (0xD8 bytes)
{
public:
  virtual bool GZPaint();   // 0x007A9D60; slot 0x160 once the class derives from cGZWin

  char unknown_0x004[0xd4];
  int unknown_0x0d8;
  char unknown_0x0dc[0x14];
  int unknown_0x0f0;
  int unknown_0x0f4;
  char unknown_0x0f8[0x8];
  float unknown_0x100;
  char unknown_0x104[0x10];
  Nd7A_007A9D60 *unknown_0x114;
  int unknown_0x118;
  int unknown_0x11c;
  int unknown_0x120;
  int unknown_0x124;
  int unknown_0x128;
};

#pragma code_seg(".text$007A9D60")
bool cSC4WinRegionClouds_007A9D60::GZPaint()
{
    Nd7A_007A9D60 *pv;
    Cl7A_007A9D60 c;
    float x2;
    if (!(unknown_0x118) || !(unknown_0x11c) || !(unknown_0x120) || !(unknown_0x124))
    {
        return true;
    }
    cRZTimer *tm = (cRZTimer *)(&unknown_0x0d8);
    float dt = 0.0f;
    if (!tm->IsTimerRunning())
    {
        tm->Start();
    }
    else
    {
        int el = tm->GetElapsedTime(); int lim = 200;
        dt = (float)mn7A_007A9D60(el, lim) * 0.001f;
        tm->Restart();
    }
    Gr7A_007A9D60 *g = DAT_00b43ca0_007A9D60->Get();
    g->En(3);
    g->En(0);
    g->Dis(4);
    g->En(1);
    g->Dis(5);
    g->Blend(4, 5);
    g->FCC(0);
    g->FD0(0);
    g->FD4(0, 3, 2, 1);
    Vtx7A_007A9D60 v[4];
    v[0].x = 0;
    v[0].y = 0;
    v[0].z = 0;
    v[0].r = 0xff;
    v[0].g = 0xff;
    v[0].b = 0xff;
    v[0].a = 0x20;
    v[0].u = 0;
    v[0].v = 0;
    v[1].x = 0;
    v[1].y = 0;
    v[1].z = 0;
    v[1].r = 0xff;
    v[1].g = 0xff;
    v[1].b = 0xff;
    v[1].a = 0x20;
    v[1].u = 1.0f;
    v[1].v = 0;
    v[2].x = 0;
    v[2].y = 0;
    v[2].z = 0;
    v[2].r = 0xff;
    v[2].g = 0xff;
    v[2].b = 0xff;
    v[2].a = 0x20;
    v[2].u = 0;
    v[2].v = 1.0f;
    v[3].x = 0;
    v[3].y = 0;
    v[3].z = 0;
    v[3].r = 0xff;
    v[3].g = 0xff;
    v[3].b = 0xff;
    v[3].a = 0x20;
    v[3].u = 1.0f;
    v[3].v = 1.0f;
    g->Verts(10, 0, v);
    if (0.003f > ((Rn7A_007A9D60 *)(&unknown_0x128))->Uniform())
    {
        reinterpret_cast<W7A_007A9D60 *>(this)->InitCloud(&c);
        ((Ls7A_007A9D60 *)(&unknown_0x114))->Push(c);
    }
    Nd7A_007A9D60 *head = unknown_0x114;
    Nd7A_007A9D60 *n = head->next;
    while (n != head)
    {
        if (n->c.x >= unknown_0x100)
        {
            Nd7A_007A9D60 *nx = n->next;
            pv = n->prev;
            pv->next = nx;
            nx->prev = pv;
            FUN_0090cf63_007A9D60(n);
            n = nx;
        }
        else
        {
            unsigned char al = n->c.alpha;
            v[3].a = al;
            v[2].a = al;
            v[1].a = al;
            v[0].a = al;
            {
                float x = n->c.x - (float)unknown_0x0f0;
                v[0].x = x;
                float y = n->c.y - (float)unknown_0x0f4;
                v[0].y = y;
                x2 = x + 128.0f;
                v[3].x = x2;
                v[3].y = y + 128.0f;
                v[1].x = x2;
                v[1].y = y;
                v[2].y = v[3].y;
                v[2].x = x;
            }
            int *t = ((int **)(&unknown_0x118))[n->c.type];
            long a_7 = *(int *)*t;
            g->Tex(a_7, 0);
            g->F74(0, 0, 1);
            g->F74(0, 1, 1);
            g->F70(0, 0, 1);
            g->Draw(1, 0, 4);
            n->c.x = dt * n->c.vx + n->c.x;
            n->c.y = dt * n->c.vy + n->c.y;
            n = n->next;
        }
    }
    return true;
}
#pragma code_seg()




