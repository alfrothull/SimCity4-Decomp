//@@block 004A3240
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Occ881_004A3240 { V1 V1 virtual void Release(); V4 V1 virtual void GetPos(cS3DVector3* p); };
struct LNode881_004A3240 { LNode881_004A3240* next; LNode881_004A3240* prev; Occ881_004A3240* d; };
struct It881_004A3240 { LNode881_004A3240* n; __forceinline It881_004A3240() {} __forceinline It881_004A3240(const It881_004A3240& o) : n(o.n) {} };
struct List881_004A3240 { LNode881_004A3240* head; It881_004A3240 erase(It881_004A3240 it); };
struct Ctx881_004A3240 { int a, b, c; int md; };
struct Pt881_004A3240 { int x, z; };
struct Q881_004A3240 { V16 V16 V4 V4 virtual bool f40(List881_004A3240*, Pt881_004A3240*, Pt881_004A3240*, Ctx881_004A3240*, int); };
struct Src881_004A3240 { V4 V4 V4 V1 V1 virtual void GetRect(int* r); };
struct Ter881_004A3240 { V64 V16 V16 virtual void CellToWorld(int x, int z, float* fx, float* fz); };
extern Ter881_004A3240* g_ter881_004A3240;
struct Sys881_004A3240 { char p[0x14]; Q881_004A3240* m14; int m18; Ctx881_004A3240* m1c; bool Prune(List881_004A3240* l, Src881_004A3240* s); };
#pragma code_seg(".text$004A3240")
bool Sys881_004A3240::Prune(List881_004A3240* l, Src881_004A3240* s)
{
    if (s && m14)
    {
        int R[4];
        s->GetRect(R);
        Pt881_004A3240 a;
        a.x = R[0];
        a.z = R[1];
        Pt881_004A3240 b;
        b.x = R[2];
        b.z = R[3];
        m1c->md = 2;
        if (m14->f40(l, &a, &b, m1c, -1))
        {
            float W[4];
            Ter881_004A3240* t = g_ter881_004A3240;
            t->CellToWorld(R[0], R[1], &W[0], &W[1]);
            t->CellToWorld(R[2] + 1, R[3] + 1, &W[2], &W[3]);
            It881_004A3240 it;
            it.n = l->head->next;
            while (it.n != l->head)
            {
                Occ881_004A3240* o = it.n->d;
                cS3DVector3 p;
                o->GetPos(&p);
                if ((p.x >= W[0] && p.z >= W[1] && p.x <= W[2] && p.z <= W[3]) == 0)
                {
                    o->Release();
                    it = l->erase(it);
                    continue;
                }
                it.n = it.n->next;
            }
            return 1;
        }
    }
    return 0;
}
#pragma code_seg()


