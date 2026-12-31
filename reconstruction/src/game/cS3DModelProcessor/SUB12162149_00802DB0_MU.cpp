#include <vector>
#include "cS3DVector3.h"

struct SM_Box_00802DB0 { cS3DVector3 mn; cS3DVector3 mx; };
struct SM_Mesh_00802DB0 { char pad_0x0[0x14]; SM_Box_00802DB0 box; };
struct SM_Model_00802DB0 {
    virtual void vfn_0x00_00802DB0(); virtual void vfn_0x04_00802DB0(); virtual void vfn_0x08_00802DB0();
    virtual unsigned Count(); virtual SM_Mesh_00802DB0** Get(unsigned i);
};
struct SM_Proc_00802DB0 {
    int pad_0x0; SM_Model_00802DB0* model; char pad_0x8[0x30 - 8]; std::vector<unsigned long> order;
    void SortMeshes(const cS3DVector3& dir);
};
__forceinline bool MoreF_00802DB0(SM_Model_00802DB0* m, unsigned long i) { if (i < m->Count()) return true; return false; }
#pragma code_seg(".text$00802DB0")
void SM_Proc_00802DB0::SortMeshes(const cS3DVector3& dir)
{
    if (!model) return;
    std::vector<float> depths;
    order.clear();
    unsigned long i = 0;
    while (MoreF_00802DB0(model,i))
    {
        SM_Box_00802DB0* b = &(*model->Get(i))->box;
        cS3DVector3 c = (b->mn + b->mx) * 0.5f;
        float d = c.Dot(dir);
        unsigned n = depths.size();
        int k;
        for (k = 0; k < n && d < depths[k]; ++k) {}
        depths.insert(depths.begin() + k, d);
        order.insert(order.begin() + k, i);
        ++i;
    }
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
