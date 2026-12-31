//@@block 00539660
#include <math.h>
#pragma intrinsic(fabs)
#include "cS3DVector3.h"

struct Snd { void Stop(cS3DVector3* p); };
extern Snd g_b2289c;
extern cS3DVector3 g_b09b64;
struct Rel { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void Release(); virtual void vfn_0xc(); virtual void Shutdown(int f); };
struct Emb { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(int f); };
struct Craft {
    char pad_u1[0x4c]; cS3DVector3 pos; char pad_0x58[0x200 - 0x58]; Rel* r200; Rel* r204; char pad_0x208[0x224 - 0x208]; Rel* r224; Rel* r228; char e22c[0x14]; char e240[0x14];
    bool BaseShutdown(); void Cleanup(); bool Shutdown();
};
#pragma code_seg(".text$00539660")
bool Craft::Shutdown()
{
    cS3DVector3 *pp = &pos;
    if (!(fabs(pp->x - g_b09b64.x) < 0.0001f && fabs(pp->y - g_b09b64.y) < 0.0001f && fabs(pp->z - g_b09b64.z) < 0.0001f)) {
        g_b2289c.Stop(&pos);
        pos = g_b09b64;
    }
    bool r = BaseShutdown();
    if (r200) { r200->Shutdown(1); if (r200) { Rel* t = r200; r200 = 0; t->Release(); } }
    if (r204) { r204->Shutdown(1); if (r204) { Rel* t = r204; r204 = 0; t->Release(); } }
    if (r224) { r224->Shutdown(1); if (r224) { Rel* t = r224; r224 = 0; t->Release(); } }
    if (r228) { r228->Shutdown(1); if (r228) { Rel* t = r228; r228 = 0; t->Release(); } }
    Emb* e = (Emb*)e22c;
    e->vfn_0x1c(1);
    e->vfn_0x4();
    e = (Emb*)e240;
    e->vfn_0x1c(1);
    e->vfn_0x4();
    Cleanup();
    return r;
}
#pragma code_seg()







