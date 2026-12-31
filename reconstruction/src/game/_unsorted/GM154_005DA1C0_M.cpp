#include "cRZTimer.h"
struct G154_S_005DA1C0 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();  virtual void V5(unsigned char *o); virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4();  virtual void V11(unsigned __int64 *o); };
G154_S_005DA1C0 *__cdecl G154_Rd_005DA1C0(G154_S_005DA1C0 *s, cRZTimer *o);
#pragma code_seg(".text$005DA1C0")
G154_S_005DA1C0 *__cdecl G154_Rd_005DA1C0(G154_S_005DA1C0 *s, cRZTimer *o)
{
    o->Reset();
    unsigned char b1;
    s->V5(&b1);
    o->SetUnits(b1);
    unsigned __int64 elapsed;
    s->V11(&elapsed);
    o->SetElapsedTime(elapsed);
    unsigned char b2;
    s->V5(&b2);
    if (b2)
        o->Start();
    else
        o->Stop();
    return s;
}
#pragma code_seg()
