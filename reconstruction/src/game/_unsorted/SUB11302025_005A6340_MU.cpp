#include "cS3DVector3.h"

extern float DAT_00b22d40_005A6340;  // "unset" coordinate value
struct cIntPair_005A6340 {
    int a, b;
    cIntPair_005A6340() : a(0), b(0) {}
};
struct cSC4BoundsInfo_005A6340 {
    cS3DVector3 a, b, c;
    cIntPair_005A6340 pairs[3];
    cSC4BoundsInfo_005A6340();
};
#pragma code_seg(".text$005A6340")
cSC4BoundsInfo_005A6340::cSC4BoundsInfo_005A6340() : a(DAT_00b22d40_005A6340), b(DAT_00b22d40_005A6340), c(DAT_00b22d40_005A6340) {
}
#pragma code_seg()
// submitted: wave4-a; model claude-opus-5-5
