//@@block 0060DF50
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#define M(T,o) (*(T*)((char*)this+(o)))
struct It { void* node; void* tbl; };
struct Map_0060DF50 {
  short FUN_0060d170(It*, int*);
  void FUN_0060d1f0(It*);
  void** FUN_0060da50(int*);
};
struct Unk_0060DF50 { virtual char QI(unsigned, void*); virtual void AddRef(); virtual void Release(); };
struct Com_0060DF50 { V1 V1 V1 virtual char Get(unsigned, unsigned, void*); };
Com_0060DF50* FUN_0090ddf1_0060DF50();
struct City_0060DF50 { V64 V16 V16 V1 virtual void CellToWorld(int, int, float*, float*); };
struct Terr_0060DF50 { V4 V4 V4 V1 virtual float Alt(float, float); };
extern City_0060DF50* DAT_00b43cec_0060DF50;
struct Terr_0060DF50; extern Terr_0060DF50* DAT_00b43cf4_0060DF50;
void* FUN_005e55e0_0060DF50(unsigned);
struct Filter_0060DF50 : Unk_0060DF50 {
  int pad[3];
  static __forceinline void* operator new(unsigned n) { return FUN_005e55e0_0060DF50(n); }
  Filter_0060DF50(int);
};
struct Net_0060DF50 : Unk_0060DF50 { V16 V16 V4 V1 virtual char Dir(); V4 V4 V4 V1 V1 V1 virtual float H(float, float); };
struct NetSlope_0060DF50 : Unk_0060DF50 { V4 V4 V1 virtual unsigned Flags(); };
struct Occ_0060DF50 : Unk_0060DF50 {};
struct Xf_0060DF50 { V4 V4 V1 virtual void SetPos(cS3DVector3*); };
struct Fx_0060DF50 : Unk_0060DF50 { virtual Xf_0060DF50* Get(); V1 V1 virtual void SetName(const char*); virtual void On(int); virtual void Off(int); };
struct Dr_0060DF50 { V16 V4 virtual void Add(Xf_0060DF50*, int); virtual void Rem(Xf_0060DF50*, int, int); };
struct NM_0060DF50 { V16 V16 virtual char Find(Occ_0060DF50**, int, int, Filter_0060DF50*); };
extern NM_0060DF50* DAT_00b43d0c_0060DF50;
extern signed char DAT_00aa7910[][2];
extern float DAT_00aa790c_0060DF50;
struct LM_0060DF50 { void DoRoad(int x, int z, char on); };
template <class T> struct Ref_0060DF50 {
  T* p;
  __forceinline Ref_0060DF50() : p(0) {}
  __forceinline Ref_0060DF50(T* q) : p(q) { if (p) p->AddRef(); }
  __forceinline ~Ref_0060DF50() { if (p) p->Release(); }
  __forceinline T** AsPPVoid() { if (p) { T* t = p; p = 0; t->Release(); } return &p; }
  __forceinline T* operator->() { return p; }
};
#pragma code_seg(".text$0060DF50")
void LM_0060DF50::DoRoad(int x, int z, char on)
{
    if (on)
    {
        Map_0060DF50* map = &M(Map_0060DF50,0x58);
        int key = (unsigned char)x << 8 | z;
        bool found;
        {
            It it;
            map->FUN_0060d170(&it, &key);
            found = it.node != 0;
        }
        if (!found)
        {
            Fx_0060DF50* fx;
            if (FUN_0090ddf1_0060DF50()->Get(0x2977aa49, 0x9820792, &fx))
            {
                bool rail = false;
                cS3DVector3 pos;
                DAT_00b43cec_0060DF50->CellToWorld(x, z, &pos.x, &pos.z);
                pos.y = DAT_00b43cf4_0060DF50->Alt(pos.x, pos.z);
                Ref_0060DF50<Occ_0060DF50> occ;
                Ref_0060DF50<Filter_0060DF50> f(new Filter_0060DF50(0x1f4f));
                const char* name;
                NM_0060DF50* nm = DAT_00b43d0c_0060DF50;
                if (nm->Find(occ.AsPPVoid(), x, z, f.p))
                {
                    Ref_0060DF50<Net_0060DF50> net;
                    occ->QI(0xa821ef94, &net.p);
                    pos.y = net->H(pos.x, pos.z);
                    unsigned char d = net->Dir();
                    pos.x += (float)DAT_00aa7910[d][0] * DAT_00aa790c_0060DF50;
                    pos.z += (float)DAT_00aa7910[d][1] * DAT_00aa790c_0060DF50;
                    if ((((NetSlope_0060DF50*)net.p)->Flags() & 0x1fff) == 2)
                        rail = true;
                }
                fx->SetName(rail ? "pothole_rail" : "pothole");
                fx->Get()->SetPos(&pos);
                Dr_0060DF50* dr = (Dr_0060DF50*)DAT_00b43d0c_0060DF50;
                dr->Add(fx->Get(), 0);
                fx->On(1);
                *(Fx_0060DF50**)map->FUN_0060da50(&key) = fx;
            }
        }
    }
    else
    {
        Map_0060DF50* map = &M(Map_0060DF50,0x58);
        int key = (unsigned char)x << 8 | z;
        It it;
        map->FUN_0060d170(&it, &key);
        if (it.node)
        {
            Fx_0060DF50* fx = *(Fx_0060DF50**)((char*)it.node + 8);
            It c;
            c.node = it.node;
            c.tbl = it.tbl;
            map->FUN_0060d1f0(&c);
            fx->Off(1);
            Dr_0060DF50* dr = (Dr_0060DF50*)DAT_00b43d0c_0060DF50;
            dr->Rem(fx->Get(), 1, 0);
            fx->Release();
        }
    }
}
#pragma code_seg()
// submitted: pilot2-d; model claude-opus-5-5
