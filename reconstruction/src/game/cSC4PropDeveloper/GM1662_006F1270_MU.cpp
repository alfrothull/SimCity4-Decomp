//@@block 006F1270
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Ob6F_006F1270 { V4 V4 virtual void GetPos(cS3DVector3* p); virtual void SetPos(cS3DVector3* p); };
struct It6F_006F1270 { V1 V1 V1 virtual Ob6F_006F1270* Get(); V1 V1 V1 virtual unsigned Type(); };
struct Ter6F_006F1270 { V4 V4 V4 V1 virtual float H13(float x, float z); V16 virtual float H30(float x, float z); };
struct Mgr6F_006F1270 { V16 V4 V4 virtual void Upd(Ob6F_006F1270* o, int f); };
struct LN6F_006F1270 { LN6F_006F1270* next; LN6F_006F1270* prev; It6F_006F1270* val; };
extern Mgr6F_006F1270* g_b43d0c_006F1270;
extern Ter6F_006F1270* g_b43cf4_006F1270;
__forceinline float Abs6F_006F1270(float x) { int i = *(int*)&x & 0x7fffffff; return *(float*)&i; }
__forceinline const float& Max6F_006F1270(const float& a, const float& b) { return a < b ? b : a; }
struct PD6F_006F1270 { char pad_0xad[0xa6c]; LN6F_006F1270* list; void UpdateSignpostHeights(int); };
#pragma code_seg(".text$006F1270")
void PD6F_006F1270::UpdateSignpostHeights(int)
{
    cS3DVector3 pos;
    LN6F_006F1270* head = list;
    Mgr6F_006F1270* c_2030 = g_b43d0c_006F1270;
    Ter6F_006F1270* ter = g_b43cf4_006F1270;
    LN6F_006F1270* c_1952 = head->next;
    for (LN6F_006F1270* n = c_1952; n != head; n = n->next)
    {
        It6F_006F1270* it = n->val;
        if (it->Type() == 0xab72fbb3)
        {
            Ob6F_006F1270* o = it->Get();
            {
                o->GetPos(&pos);
                float h1 = ter->H30(pos.x, pos.z);
                Ter6F_006F1270* c_2031 = ter;
                float t = c_2031->H13(pos.x, pos.z);
                float m = Max6F_006F1270(t, h1);
                t = pos.y - m;

                if (Abs6F_006F1270(t) > 0.01f)
                {
                    pos.y = m;
                    cS3DVector3* a_1969 = &pos;
                    o->SetPos(a_1969);
                    Mgr6F_006F1270* c_1985 = c_2030;
                    c_1985->Upd(o, 1);
                }
            }
        }
    }
}
#pragma code_seg()


