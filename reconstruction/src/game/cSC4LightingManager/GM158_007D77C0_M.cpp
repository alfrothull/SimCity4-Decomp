#include "cS3DVector3.h"

struct G158P_007D77C0;
struct G158_007D77C0;
struct G158_007D77C0 {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual cS3DVector3 Virt(const cS3DVector3 *in);
  char pad_0x4[0x1d4 - 4];
  char flag;
  float Sub6950(const G158P_007D77C0 *p);
  cS3DVector3 *Sub68b0(cS3DVector3 *out, const cS3DVector3 *in, float f);
  cS3DVector3 F(const cS3DVector3 *in, const G158P_007D77C0 *p);
};
#pragma code_seg(".text$007D77C0")
cS3DVector3 G158_007D77C0::F(const cS3DVector3 *in, const G158P_007D77C0 *p)
{
    if (flag) {
        float f = Sub6950(p);
        if (f > 0.0f) {
            cS3DVector3 t;
            return Virt(Sub68b0(&t, in, f));
        }
    }
    return Virt(in);
}
#pragma code_seg()
