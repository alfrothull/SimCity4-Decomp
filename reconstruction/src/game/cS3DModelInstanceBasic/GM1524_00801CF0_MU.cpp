//@@block 00801CF0
#include "cS3DVector3.h"

struct VB801_00801CF0 { virtual void a(); virtual void b(); };
extern cS3DVector3 DAT_00b0e35c_00801CF0;
struct C801_00801CF0 : public virtual VB801_00801CF0 {
    int f8_00801CF0, fc_00801CF0; short f10; int f14; bool f18_00801CF0, f19_00801CF0; cS3DVector3 f1c_00801CF0; float f28;
    virtual void own();
    void a();
    C801_00801CF0();
};
#pragma code_seg(".text$00801CF0")
C801_00801CF0::C801_00801CF0() : f8_00801CF0(0), fc_00801CF0(0), f10(0), f14(2), f18_00801CF0(0), f19_00801CF0(0), f1c_00801CF0(DAT_00b0e35c_00801CF0), f28(1.0f)
{
}
#pragma code_seg()


