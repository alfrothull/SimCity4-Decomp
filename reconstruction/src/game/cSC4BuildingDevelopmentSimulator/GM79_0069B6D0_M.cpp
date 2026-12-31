#include "cRZTimer.h"
struct Bd79_0069B6D0 { char pad_u1[0xdc]; char fdc; void A(); void B(); void C(); void Daily(int x); };
#pragma code_seg(".text$0069B6D0")
void Bd79_0069B6D0::Daily(int x)
{
    cRZTimer g(4);
    g.Start();
    if (fdc) A(); else B();
    C();
}
#pragma code_seg()
