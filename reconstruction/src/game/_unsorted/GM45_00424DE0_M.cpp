#include "cRZTimer.h"
struct G45U { char pad_u1[8]; void *o8; char pad_0xc[0x1e4 - 0xc]; unsigned last; cRZTimer tm; bool F(); };
#pragma code_seg(".text$00424DE0")
bool G45U::F() { unsigned t = tm.GetElapsedTime(); if (o8 && t - last > 4) { last = t; return true; } return false; }
#pragma code_seg()
