#include "cS3DVector3.h"
#define D4_00546CC0(p) virtual void p##a(); virtual void p##b(); virtual void p##c(); virtual void p##d();
#define D16_00546CC0(p) D4_00546CC0(p##1) D4_00546CC0(p##2) D4_00546CC0(p##3) D4_00546CC0(p##4)
struct O546CC0_00546CC0 {
  D16_00546CC0(a) D4_00546CC0(b) D4_00546CC0(c) virtual void d1_00546CC0(); virtual void d2_00546CC0();
  virtual int V26();
};
struct G546CC0_00546CC0 { char pad_0xad[0x54]; cS3DVector3 p; };
extern G546CC0_00546CC0 *DAT_00b43dd8_00546CC0;
struct T546CC0_00546CC0 {
  D16_00546CC0(a)
  virtual void V16_00546CC0(int a, cS3DVector3 *v);
  char pad_0xad[0x26c];
  O546CC0_00546CC0 *o;
  void F509660_00546CC0(int a, int b);
  void F(int a, int b);
};
#pragma code_seg(".text$00546CC0")
void T546CC0_00546CC0::F(int a, int b)
{
    F509660_00546CC0(a, b);
    if (1 == o->V26())
    {
        cS3DVector3 v = -DAT_00b43dd8_00546CC0->p;
        V16_00546CC0(0, &v);
    }
}
#pragma code_seg()
