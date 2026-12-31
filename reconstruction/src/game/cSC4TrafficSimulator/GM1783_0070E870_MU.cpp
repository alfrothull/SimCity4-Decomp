//@@block 0070E870
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Grid7_0070E870 { V4 V1 V1 V1 virtual short At(int,int); };
struct Mgr15_0070E870 { V4 V4 V4 V1 V1 V1 virtual Grid7_0070E870* GetGrid(); };
struct Sim32_0070E870 { V16 V16 virtual Mgr15_0070E870* Get(int); };
extern Sim32_0070E870* DAT_00b43d68_0070E870;
struct I3_70E870_0070E870 { int a, b, c; };
struct C70E870_0070E870 { char pad_0xad[0xce8]; cS3DVector3 m; float Calc(int x,int z); };
#pragma code_seg(".text$0070E870")
float C70E870_0070E870::Calc(int x,int z)
{
  Sim32_0070E870* s = DAT_00b43d68_0070E870;
  I3_70E870_0070E870 v;
  v.a = s->Get(0x1010)->GetGrid()->At(x,z);
  v.a += s->Get(0x1020)->GetGrid()->At(x,z);
  v.a += s->Get(0x1030)->GetGrid()->At(x,z);
  v.b = s->Get(0x3110)->GetGrid()->At(x,z);
  v.b += s->Get(0x3120)->GetGrid()->At(x,z);
  v.b += s->Get(0x3130)->GetGrid()->At(x,z);
  v.b += s->Get(0x3320)->GetGrid()->At(x,z);
  v.b += s->Get(0x3330)->GetGrid()->At(x,z);
  v.c = s->Get(0x4100)->GetGrid()->At(x,z);
  v.c += s->Get(0x4200)->GetGrid()->At(x,z);
  v.c += s->Get(0x4300)->GetGrid()->At(x,z);
  v.c += s->Get(0x4400)->GetGrid()->At(x,z);
  float r = v.a * m.x;
  r += v.b * m.y;
  r += v.c * m.z;
  return r;
}
#pragma code_seg()




