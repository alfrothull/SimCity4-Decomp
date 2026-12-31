// 004713C0: STLport vector<Xform>::_M_insert_overflow (__false_type), element 0x38 B; _Construct stays out of line (004707D0) because the copy ctor is __forceinline.
#include <vector>
#include "cS3DVector3.h"

extern float gNaN_4713;
struct M3_4713 {
	M3_4713() : r0(gNaN_4713), r1(gNaN_4713), r2(gNaN_4713) { }
    cS3DVector3 r0, r1, r2;
};
struct Xform_4713 {
	Xform_4713() : t(gNaN_4713) { }
    bool dirty;
    bool flag;
    M3_4713 m;
    cS3DVector3 t;
    float s;
    __forceinline Xform_4713(const Xform_4713& o) : dirty(false) { m = o.m; t = o.t; s = o.s; flag = o.flag; }
};
//@@block 004713C0
#pragma code_seg(".text$004713C0")
template void std::vector<Xform_4713>::_M_insert_overflow(Xform_4713*, const Xform_4713&, const std::__false_type&, unsigned int, bool);
// @place 004713C0 ?_M_insert_overflow@?$vector@UXform_4713@@V?$allocator@UXform_4713@@@_STL@@@_STL@@IAEXPAUXform_4713@@ABU3@ABU__false_type@2@I_N@Z
#pragma code_seg()
// submitted: wave29-b; model claude-opus-5-5
