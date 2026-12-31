#include "cS3DVector3.h"

struct G174_S_0059BF10_0059BF10 { char b[20]; };

struct G174_Err_0059BF10_0059BF10 { char b[26]; };
extern char DAT_00aa0330_0059BF10[];
extern char DAT_00b024f4_0059BF10[];
void G174PV_0059BF10_0059BF10(cS3DVector3* o, G174_S_0059BF10_0059BF10* s);
void G174Err_0059BF10_0059BF10(G174_Err_0059BF10_0059BF10* e, char* fmt, ...);
__declspec(noreturn) void __stdcall G174Throw_0059BF10_0059BF10(void* o, void* ti);
#pragma code_seg(".text$0059BF10")
cS3DVector3 ParseRangedVector3_0059BF10(G174_S_0059BF10_0059BF10* s, float lo, float hi)
{
    cS3DVector3 v;
    G174PV_0059BF10_0059BF10(&v, s);
    if (!(v.x < lo || v.x > hi || v.y < lo || v.y > hi || v.z < lo || v.z > hi))
        return v;
    G174_Err_0059BF10_0059BF10 er;
    G174Err_0059BF10_0059BF10(&er, DAT_00aa0330_0059BF10, (double)lo, (double)hi, (double)v.x, (double)v.y, (double)v.z);
    G174Throw_0059BF10_0059BF10(&er, DAT_00b024f4_0059BF10);
}
#pragma code_seg()
