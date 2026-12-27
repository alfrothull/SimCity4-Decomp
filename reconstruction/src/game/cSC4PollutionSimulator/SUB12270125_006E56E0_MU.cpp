//@@block 006E56E0
#include <string.h>
#pragma intrinsic(memset)
extern float DAT_00b49bc4_006E56E0;
#include <list>
#include <vector>
#include <stddef.h>
// The game's allocator for list nodes. allocate() is out of line at 0x413DD0.
template <class T> class GameAlloc56_006E56E0
{
public:
    typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
    typedef T &reference; typedef const T &const_reference;
    typedef size_t size_type; typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef GameAlloc56_006E56E0<U> other; };
    GameAlloc56_006E56E0() {}
    GameAlloc56_006E56E0(const GameAlloc56_006E56E0 &) {}
    template <class U> GameAlloc56_006E56E0(const GameAlloc56_006E56E0<U> &) {}
    T *allocate(size_type n, const void *hint = 0);
    void deallocate(T *p, size_type n);
};
struct Occupant56_006E56E0;
typedef std::list<Occupant56_006E56E0 *, GameAlloc56_006E56E0<Occupant56_006E56E0 *> > List56_006E56E0;
struct Point56_006E56E0 { float x, y; };
struct Curve56_006E56E0 { std::vector<Point56_006E56E0> points; int pad_0x0c; Curve56_006E56E0(); };   // 0x7D0410
struct Pair56_006E56E0 { float a, b; };
struct __declspec(novtable) I0_56_006E56E0 { virtual void s0_006E56E0(); };
struct B4_56_006E56E0 { virtual void m0_006E56E0(); B4_56_006E56E0() {} };
struct B8_56_006E56E0 { virtual void n0_006E56E0(); B8_56_006E56E0() {} };
struct Bc_56_006E56E0 { virtual void z0(); Bc_56_006E56E0() {} };
struct CurveH56_006E56E0 { int id8_006E56E0; Curve56_006E56E0 cdc; CurveH56_006E56E0() : id8_006E56E0(0) {} };
struct PolSim56_006E56E0 : I0_56_006E56E0, B4_56_006E56E0, B8_56_006E56E0, Bc_56_006E56E0 {
    bool b10_006E56E0, b11_006E56E0;
    int i14_006E56E0, i18_006E56E0, i1c_006E56E0, i20_006E56E0, i24_006E56E0, i28_006E56E0, i2c_006E56E0, i30_006E56E0, i34_006E56E0, i38_006E56E0;
    int pad_0x3c;
    int a40[4];
    int a50[4];
    int pad_0x60[2];
    List56_006E56E0 l68, l6c, l70, recyclingCenters;
    bool b78_006E56E0, b79_006E56E0, b7a_006E56E0;
    int i7c_006E56E0, i80_006E56E0, i84_006E56E0, i88_006E56E0, i8c_006E56E0, i90_006E56E0, i94_006E56E0, i98_006E56E0, i9c_006E56E0, ia0_006E56E0, ia4_006E56E0;
    int ia8_006E56E0, iac_006E56E0, ib0_006E56E0, ib4_006E56E0, ib8_006E56E0, ibc_006E56E0, ic0_006E56E0, ic4_006E56E0, ic8_006E56E0, icc_006E56E0, id0_006E56E0, id4_006E56E0;
    CurveH56_006E56E0 hd8; Curve56_006E56E0 cec;
    int recyclingEnabled_006E56E0;
    int pad_0x100[13];
    float recyclingEffect_006E56E0;
    int pad_0x138[2];
    int i140, i144, i148_006E56E0, i14c_006E56E0, i150_006E56E0, i154;
    double d158_006E56E0;
    int i160_006E56E0, i164_006E56E0, i168, i16c_006E56E0, i170, i174, i178, i17c_006E56E0, i180, i184_006E56E0, i188_006E56E0, i18c_006E56E0;
    double d190_006E56E0;
    int i198_006E56E0, i19c_006E56E0, i1a0_006E56E0, i1a4_006E56E0, i1a8_006E56E0, i1ac_006E56E0;
    int pad_0x1b0[2];
    int i1b8_006E56E0;
    int pad_0x1bc;
    int i1c0_006E56E0, i1c4_006E56E0, i1c8_006E56E0, i1cc_006E56E0, i1d0_006E56E0;
    int pad_0x1d4;
    bool b1d8_006E56E0, b1d9_006E56E0, b1da_006E56E0;
    int i1dc_006E56E0, i1e0_006E56E0, i1e4_006E56E0, i1e8_006E56E0, i1ec_006E56E0, i1f0_006E56E0, i1f4_006E56E0, i1f8_006E56E0, i1fc_006E56E0, i200_006E56E0, i204_006E56E0;
    int pad_0x208;
    bool b20c_006E56E0;
    Pair56_006E56E0 p210, p218, p220;
    int i228_006E56E0;
    PolSim56_006E56E0();
    virtual void s0_006E56E0(); virtual void m0_006E56E0(); virtual void n0_006E56E0(); virtual void z0();
};
#pragma code_seg(".text$006E56E0")
PolSim56_006E56E0::PolSim56_006E56E0()
    : b10_006E56E0(false), b11_006E56E0(false),
      i14_006E56E0(0), i18_006E56E0(0), i1c_006E56E0(0), i20_006E56E0(0), i24_006E56E0(0), i28_006E56E0(0), i2c_006E56E0(0), i30_006E56E0(0), i34_006E56E0(0), i38_006E56E0(0),
      b78_006E56E0(true), b79_006E56E0(true), b7a_006E56E0(true),
      i7c_006E56E0(0), i80_006E56E0(0), i84_006E56E0(0), i88_006E56E0(0), i8c_006E56E0(0), i90_006E56E0(0), i94_006E56E0(0), i98_006E56E0(0), i9c_006E56E0(0), ia0_006E56E0(0), ia4_006E56E0(1),
      ia8_006E56E0(0), iac_006E56E0(0), ib0_006E56E0(0), ib4_006E56E0(0), ib8_006E56E0(0), ibc_006E56E0(0), ic0_006E56E0(0), ic4_006E56E0(0), ic8_006E56E0(0), icc_006E56E0(0), id0_006E56E0(0), id4_006E56E0(0),
      recyclingEnabled_006E56E0(0),
      recyclingEffect_006E56E0(DAT_00b49bc4_006E56E0),
      i140(0), i144(0), i148_006E56E0(0), i14c_006E56E0(0), i150_006E56E0(0), i154(0),
      d158_006E56E0(0.0),
      i160_006E56E0(0), i164_006E56E0(0), i168(0), i16c_006E56E0(0), i170(0), i174(0), i178(0), i17c_006E56E0(0), i180(0), i184_006E56E0(0), i188_006E56E0(0), i18c_006E56E0(0),
      d190_006E56E0(0.0),
      i198_006E56E0(0), i19c_006E56E0(0), i1a0_006E56E0(0), i1a4_006E56E0(0), i1a8_006E56E0(0), i1ac_006E56E0(0),
      i1b8_006E56E0(0),
      i1c0_006E56E0(0), i1c4_006E56E0(0), i1c8_006E56E0(0), i1cc_006E56E0(0), i1d0_006E56E0(0),
      b1d8_006E56E0(true), b1d9_006E56E0(true), b1da_006E56E0(true),
      i1dc_006E56E0(0), i1e0_006E56E0(0), i1e4_006E56E0(0), i1e8_006E56E0(0), i1ec_006E56E0(0), i1f0_006E56E0(0), i1f4_006E56E0(0), i1f8_006E56E0(0), i1fc_006E56E0(0), i200_006E56E0(0), i204_006E56E0(1),
      b20c_006E56E0(true),
      i228_006E56E0(0)
{
    memset(&p210, 0, sizeof(p210));
    memset(&p218, 0, sizeof(p218));
    memset(&p220, 0, sizeof(p220));
    for (int i = 0; i < 4; i++)
    {
        a40[i] = 0;
        a50[i] = 0;
    }
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// improves: 006E56E0
// submitted: noratheexplora; model Claude Opus 5.6
