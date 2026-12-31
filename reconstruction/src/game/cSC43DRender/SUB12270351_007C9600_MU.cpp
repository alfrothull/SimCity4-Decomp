#include <vector>
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
extern "C" double fabs(double);
#pragma intrinsic(fabs)
struct ElFlags_007C9600 { unsigned short low : 3; unsigned short visible : 1; unsigned short pending : 1; unsigned short mid : 4; unsigned short lit : 1; unsigned short high : 6; };
struct GridEl_007C9600 { int a; unsigned short b; union { unsigned short flags; ElFlags_007C9600 bits; }; };
struct Box3_007C9600 {
  cS3DVector3 min; cS3DVector3 max;
  Box3_007C9600() { min.x = 1.0f; min.y = 1.0f; min.z = 1.0f; max.x = 0.0f; max.y = 0.0f; max.z = 0.0f; }
  bool IsEmpty() const { return min.x > max.x; }
  void Union(const Box3_007C9600& o);
};
struct RObj_007C9600 { V1 V1 virtual void Release(); V1 V1 virtual GridEl_007C9600* Element(); V1 V1 virtual void GetBox(Box3_007C9600* box); };
struct Entry_007C9600 { RObj_007C9600* o; char type; char pad[19]; Box3_007C9600 box; };
struct QuadGrid_007C9600 { void FUN_005f2d40(GridEl_007C9600* el, int f); };
extern char DAT_00b0dc19_007C9600;
struct cSC43DRender_007C9600 {
  V16 V4 V4 V4 V1
  virtual void Vf74_007C9600(RObj_007C9600* o);
  char p0[0x105];
  char x109;
  char p1[0x16];
  QuadGrid_007C9600* grid;
  char p2[0xa0];
  std::vector<Entry_007C9600> changes;   // +0x1c4
  char busy;
  void FUN_007c95b0_007C9600(int mode, const cS3DVector3& lo, const cS3DVector3& hi, RObj_007C9600* o, int f);
  char FUN_007c3790_007C9600(GridEl_007C9600* el, RObj_007C9600* o);
  void FUN_007c2b40_007C9600(RObj_007C9600* o, GridEl_007C9600* el);
  char FUN_007c5540_007C9600(GridEl_007C9600* el);
  void FUN_007c9600();
};
// codegen-only: __forceinline on Above_007C9600, Below and Union, each tested as plain inline, alone: cl leaves a call (rel 0.199, 0.203, 0.456)
__forceinline bool Above_007C9600(float a, float b) { return !(a < b) && !((float)fabs(a - b) < 0.0001f); }
__forceinline bool Below(float a, float b) { return !(a > b) && !((float)fabs(a - b) < 0.0001f); }
inline float Larger(float a, float b) { if (b > a) a = b; return a; }
inline float Smaller_007C9600(float a, float b) { if (b < a) a = b; return a; }
__forceinline void Box3_007C9600::Union(const Box3_007C9600& o)
{
  if (!o.IsEmpty())
  {
    if (!IsEmpty())
    {
      max.x = Larger(o.max.x, max.x);
      min.x = Smaller_007C9600(o.min.x, min.x);
      max.y = Larger(o.max.y, max.y);
      min.y = Smaller_007C9600(o.min.y, min.y);
      max.z = Larger(o.max.z, max.z);
      min.z = Smaller_007C9600(o.min.z, min.z);
    }
    else
    {
      max = o.max;
      min = o.min;
    }
  }
}
#pragma code_seg(".text$007C9600")
void cSC43DRender_007C9600::FUN_007c9600()
{
    if (busy != 0)
        return;
    Box3_007C9600 box;
    bool dirty = (x109 == 0 && DAT_00b0dc19_007C9600 != 0);
    std::vector<Entry_007C9600>::iterator e = changes.begin();
    busy = 1;
    for (; e != changes.end(); ++e)
    {
        if (e->o == 0)
            continue;
        GridEl_007C9600 *el = e->o->Element();
        if (el != 0)
        {
            el->bits.pending = 0;
            char t = e->type;
            unsigned short f = el->flags;
            switch (t)
            {
                case 0:
                f |= 8;
                el->flags = (unsigned short)f;
                if (dirty)
                {
                    int mode = 0;
                    if (f & 0x200)
                    {
                        mode = 1;
                    }
                    e->o->GetBox(&box);
                    FUN_007c95b0_007C9600(mode, box.min, box.max, e->o, 0);
                }
                break;
                case 1:
                el->flags = (unsigned short)(f & 0xfff7);
                if (dirty)
                {
                    FUN_007c95b0_007C9600(2, e->box.min, e->box.max, e->o, 0);
                }
                {
                    RObj_007C9600* object = e->o;
                    e->o = 0;
                    Vf74_007C9600(object);
                    e->o = object;
                }
                break;
                case 2:
                if (FUN_007c3790_007C9600(el, e->o))
                {
                    e->o->GetBox(&box);
                    if (dirty)
                    {
                        long mode = 0;
                        if (el->bits.lit)
                        {
                            mode = 1;
                        }
                        if (Above_007C9600(e->box.min.x, box.max.x) || Above_007C9600(e->box.min.y, box.max.y) || Above_007C9600(e->box.min.z, box.max.z) ||
                            Below(e->box.max.x, box.min.x) || Below(e->box.max.y, box.min.y) || Below(e->box.max.z, box.min.z))
                        {
                            FUN_007c95b0_007C9600(mode, e->box.min, e->box.max, e->o, 0);
                            FUN_007c95b0_007C9600(mode, box.min, box.max, e->o, 0);
                            break;
                        }
                        box.Union(e->box);
                        FUN_007c95b0_007C9600(mode, box.min, box.max, e->o, 0);
                    }
                }
                break;
                case 3:
                case 4:
                if (dirty)
                {
                    int mode = 3;
                    if (t == 3)
                    {
                        mode = 0;
                    }
                    e->o->GetBox(&box);
                    FUN_007c95b0_007C9600(mode, box.min, box.max, e->o, 0);
                }
                break;
                case 5:
                {
                    FUN_007c2b40_007C9600(e->o, el);
                    unsigned short f = el->flags;
                    unsigned char prev = ((unsigned char)f >> 3) & 1;
                    if (FUN_007c5540_007C9600(el))
                        el->flags = f | 8;
                    else
                        el->flags = f & 0xfff7;
                    unsigned char cur = el->bits.visible;
                    if (dirty)
                    {
                        if (cur && !prev)
                        {
                            int mode = 0;
                            if (el->bits.lit)
                            {
                                mode = 1;
                            }
                            e->o->GetBox(&box);
                            FUN_007c95b0_007C9600(mode, box.min, box.max, e->o, 8);
                        }
                        else if (!cur && prev)
                        {
                            grid->FUN_005f2d40(el, 1);
                            e->o->GetBox(&box);
                            FUN_007c95b0_007C9600(2, box.min, box.max, e->o, 0);
                        }
                    }
                }
                break;
                case -1:
                break;
            }
        }
        e->o->Release();
    }
    changes.clear();
    busy = 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
