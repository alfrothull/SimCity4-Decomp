#include "cS3DVector3.h"

extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
struct G995i_Tag_004FC7B0 { G995i_Tag_004FC7B0() {} };
cS3DVector3* __cdecl G995i_506280_004FC7B0(cS3DVector3* a, cS3DVector3* b, cS3DVector3* c, const G995i_Tag_004FC7B0 &d, int e);
struct G995i_Vec_004FC7B0 { cS3DVector3* first; cS3DVector3* last; cS3DVector3* end; void Fill(unsigned n, const cS3DVector3& v);
  void erase(cS3DVector3* f, cS3DVector3* l) { cS3DVector3* i = G995i_506280_004FC7B0(l, last, f, G995i_Tag_004FC7B0(), 0); last = i; }
  void clear() { erase(first, last); }
  unsigned size() const { return last - first; }
};
struct G995i_Item_004FC7B0 { cS3DVector3 pos; unsigned char idx; };
struct G995i_Mgr_004FC7B0 { virtual void v0_004FC7B0(); virtual void v1_004FC7B0(); virtual void v2_004FC7B0(); virtual void v3(); virtual void v4(); virtual int Get(const G995i_Item_004FC7B0& k); };
extern G995i_Mgr_004FC7B0* g995i_mgr_004FC7B0;
extern cS3DVector3 g995i_def_004FC7B0;
struct G995i_Node_004FC7B0 { G995i_Node_004FC7B0* next; G995i_Node_004FC7B0* prev; G995i_Item_004FC7B0 item; };
struct G995i_X_004FC7B0 { char pad[0xa94]; G995i_Node_004FC7B0 *list; void Apply(const G995i_Item_004FC7B0& key, G995i_Vec_004FC7B0* v); };
#pragma code_seg(".text$004FC7B0")

void G995i_X_004FC7B0::Apply(const G995i_Item_004FC7B0& key, G995i_Vec_004FC7B0* v)
{
    v->clear();
    int id = g995i_mgr_004FC7B0->Get(key);
    if (id)
    {
        for (G995i_Node_004FC7B0* n = list->next; n != list; n = n->next)
        {
            const G995i_Item_004FC7B0 &it = n->item;
            if (id == g995i_mgr_004FC7B0->Get(it))
            {
                unsigned idx = it.idx * 2;
                if (v->size() < idx)
                    v->Fill(idx, g995i_def_004FC7B0);
                idx -= 2;
                cS3DVector3* e = &v->first[idx];
                if (!((float)fabs(e->x - g995i_def_004FC7B0.x) < 0.0001f && (float)fabs(e->y - g995i_def_004FC7B0.y) < 0.0001f && (float)fabs(e->z - g995i_def_004FC7B0.z) < 0.0001f))
                    idx++;
                cS3DVector3& d = v->first[idx];
                d.x = it.pos.x; d.y = it.pos.y; d.z = it.pos.z;
            }
        }
    }
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
