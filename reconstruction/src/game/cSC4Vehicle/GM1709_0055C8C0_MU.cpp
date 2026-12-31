// 0055C8C0: FP1 V3 returned by value (hidden ptr) * 0.5f, pos += ..., Normalize(pos) (FP5, FP11)
//@@block 0055C8C0
#include "cS3DVector3.h"
#pragma intrinsic(sqrt)
extern const float DAT_00b0a0e8_0055C8C0;
inline void Normalize(cS3DVector3 &v) { float inv = DAT_00b0a0e8_0055C8C0 / v.Length(); v.x *= inv; v.y *= inv; v.z *= inv; }
struct G234Q_0055C8C0_0055C8C0 { char b[22]; void Ctor_00913A5C(int a); };
cS3DVector3 __cdecl G234_F_0080B730_0055C8C0(G234Q_0055C8C0_0055C8C0* in);
void __cdecl G234_F_005F98C0_0055C8C0(unsigned id, int a, int b, int c, int d, int e);
struct cSC4Vehicle_0055C8C0 { virtual void v0_0055C8C0(); virtual void v1_0055C8C0(); virtual void v2_0055C8C0(); virtual void v3(); virtual void v4(); virtual void v5_0055C8C0(); virtual void v6_0055C8C0(); virtual void v7_0055C8C0(); virtual void v8_0055C8C0(); virtual void v9_0055C8C0(); virtual void v10_0055C8C0(); virtual void v11_0055C8C0(); virtual void v12_0055C8C0(); virtual void v13_0055C8C0(); virtual void v14_0055C8C0(); virtual void v15_0055C8C0(); virtual void v16_0055C8C0(); virtual void v17_0055C8C0(); virtual void v18_0055C8C0(); virtual void v19_0055C8C0(); virtual void v20_0055C8C0(); virtual void v21_0055C8C0(); virtual void v22_0055C8C0(); virtual void v23_0055C8C0(); virtual void v24_0055C8C0(); virtual void v25_0055C8C0(); virtual void v26_0055C8C0(); virtual void v27_0055C8C0(); virtual void v28_0055C8C0(); virtual void v29_0055C8C0(); virtual void Slot30_0055C8C0(unsigned a, int b); virtual void v31_0055C8C0(); virtual void v32_0055C8C0(); virtual void v33_0055C8C0(); virtual void v34_0055C8C0(); virtual void v35_0055C8C0(); virtual void v36_0055C8C0(); virtual void v37_0055C8C0(); virtual void v38_0055C8C0(); virtual void v39_0055C8C0(); virtual void v40_0055C8C0(); virtual void v41_0055C8C0(); virtual void v42_0055C8C0(); virtual void v43_0055C8C0(); virtual void v44_0055C8C0(); virtual void v45_0055C8C0(); virtual void v46_0055C8C0(); virtual void v47_0055C8C0(); virtual void v48_0055C8C0(); virtual void v49_0055C8C0(); virtual void v50_0055C8C0(); virtual void v51_0055C8C0(); virtual bool Slot52_0055C8C0(int a, int b, unsigned c, int d, int e, int f, int g); virtual void v53_0055C8C0(); virtual void v54_0055C8C0(); virtual void v55_0055C8C0(); virtual void v56_0055C8C0(); virtual void v57_0055C8C0(); virtual void v58_0055C8C0(); virtual int Slot59_0055C8C0(); char pad_0x4[0x58 - 4]; cS3DVector3 pos; bool HandleCollision(int p, int q); };
#pragma code_seg(".text$0055C8C0")
bool cSC4Vehicle_0055C8C0::HandleCollision(int p, int)
{
    if (!p)
    {
        return true;
    }
    G234_F_005F98C0_0055C8C0(0x49e64802, 0, 0, 0, 0, 0);
    if (Slot59_0055C8C0() != 0x14)
    {
        G234Q_0055C8C0_0055C8C0 q;
        q.Ctor_00913A5C(-1);
        pos += G234_F_0080B730_0055C8C0(&q) * 0.5f;
        Normalize(pos);
        Slot30_0055C8C0(0x10000000, 1);
        if (!Slot52_0055C8C0(0x14, 0, 0x459c4000, 1, 0, 0, 0))
        {
            return false;
        }
    }
    return true;
}
#pragma code_seg()
