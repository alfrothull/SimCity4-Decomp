#include "cRZTimer.h"
struct G73V_007E5B40 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();  virtual void P(); };
struct G73A_007E5B40 { char pad_0xad[0x154]; G73V_007E5B40 *v; char pad_0x158[0x160-0x158]; cRZTimer t;  bool flag; void F(); };
#pragma code_seg(".text$007E5B40")
void G73A_007E5B40::F() { if (!flag && v) { flag = true; v->P(); } t.Restart(); }
#pragma code_seg()
