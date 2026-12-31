//@@block 006FC6E0
#include <vector>
#include "SC4Point.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
typedef unsigned char uchar; typedef unsigned int uint;
struct Res_006FC6E0 { V1 V1 virtual void s2(); };
struct Reg_006FC6E0 { V1 V1 V1 virtual char s3(uint* key, uint id, Res_006FC6E0** out, int a, int b); };
struct G1264PV_006FC6E0_006FC6E0 : std::vector<SC4Point<float> > {
  void Push200(const SC4Point<float>& x) {
    SC4Point<float>* e = this->_M_finish;
    if (e != this->_M_end_of_storage._M_data) {
      if (e) { e->x = 200.0f; e->y = 100.0f; e = this->_M_finish; }
      this->_M_finish = e + 1;
    } else
      _M_insert_overflow(e, x, _IsPODType(), 1UL, true);
  }
};
void FUN_0090cf63_006FC6E0(void* p);
struct Curve_006FC6E0 {
  void* p; int a; int b; int c;
  ~Curve_006FC6E0() { if (p) FUN_0090cf63_006FC6E0(p); }
  void FUN_007d0410();
  void FUN_005f4480(std::vector<SC4Point<float> >* v);
  void FUN_005f4700(uint* key, uint id);
  float FUN_005f4250(float x);
};
struct Sim_006FC6E0 {
  V16 V4 V4 V4 V1 virtual uchar s29_006FC6E0(int, int);
  float* FUN_006fc6e0(float* out, int a, int b);
};
extern Reg_006FC6E0* DAT_00b43ca8_006FC6E0;
extern int DAT_00b4af90_006FC6E0;
void FUN_0090cf63_006FC6E0(void* p);
#pragma code_seg(".text$006FC6E0")
float* Sim_006FC6E0::FUN_006fc6e0(float* out, int a, int b)
{
  uint key[3];
  Res_006FC6E0* res;
  key[0] = 0x6534284a;
  key[1] = 0xe7e2c2db;
  key[2] = 0x69189c84;
  if (DAT_00b43ca8_006FC6E0->s3(key, 0xa52160f5, &res, 0, 0)) {
    Curve_006FC6E0 cv;
    cv.FUN_007d0410();
    G1264PV_006FC6E0_006FC6E0 v;
    SC4Point<float> p;
    p.x = 0; p.y = 0;
    v.push_back(p);
    p.x = 200.0f; p.y = 100.0f;
    v.Push200(p);
    cv.FUN_005f4480(&v);
    cv.FUN_005f4700(key, 0x4941a92b);
    uchar r = s29_006FC6E0(a, b);
    res->s2();
    float fv = cv.FUN_005f4250((float)(int)r);
    *out = fv * 0.01f;
    return out;
  }
  *(int*)out = DAT_00b4af90_006FC6E0;
  return out;
}
#pragma code_seg()










