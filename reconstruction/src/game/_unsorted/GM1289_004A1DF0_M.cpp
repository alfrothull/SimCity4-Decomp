//@@block 004A1DF0
#include "cS3DVector3.h"

struct R_gm1289e { float x0, z0, x1, z1; };
struct F_gm1289e { int f0, f4, f8, fc; };
struct I_gm1289e {
  virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
  virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
  virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
  virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
  virtual bool Query(int a, const cS3DVector3 &lo, const cS3DVector3 &hi, F_gm1289e *f, int n);
};
struct C_gm1289e {
  int pad0[5];
  I_gm1289e *m14;
  int m18;
  F_gm1289e *m1c;
  bool F(int a, const R_gm1289e &r);
};
#pragma code_seg(".text$004A1DF0")
bool C_gm1289e::F(int a, const R_gm1289e &r)
{
  if (m14) {
    cS3DVector3 lo(r.x0, -3.4028234663852886e+38f, r.z0);
    cS3DVector3 hi(r.x1, 3.4028234663852886e+38f, r.z1);
    m1c->fc = 1;
    return m14->Query(a, lo, hi, m1c, -1);
  }
  return false;
}


































