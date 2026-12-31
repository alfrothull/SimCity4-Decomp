//@@block 00427030
// cSC4MySim: Lua-driven helpers (PickIdleOffset_00427030, StartGhostEffect, Die_00427030, ...)
// cSC4MySim (Mac name; clsid 0x4A1DBBBF) methods, first batch.  Layout (from the
// constructor at 0x00429890): cSC4Advisor base (size 0xB8: vtables at +0, +8 cISC4Advisor,
// +0xC, +0x10), cISC4MySim interface base at +0xB8 (vtable 0xA85080; "S" below takes that
// pointer), members from +0xBC up to 0x2B8.  Method names are Mac names where the
// cISC4MySim header order ties them; FnXXXXXX are unidentified members of the full object.
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#define F_00427030(T, o) (*(T *)((char *)this + (o)))
#define FM(m, T, o) (*(T *)((char *)(m) + (o)))

// command tools created by the MySim (ChangeHouse, ChangeJob_00427030, Dispatch)
// --- stand-in interfaces (slot index in the name)
struct M;

// the full object (this of the cSC4Advisor part)
struct MV_00427030
{
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void pad03_00427030();
	virtual void pad04_00427030();
	virtual void pad05_00427030();
	virtual void pad06_00427030();
	virtual void pad07_00427030();
	virtual void pad08_00427030();
	virtual void pad09_00427030();
	virtual void pad0a_00427030();
	virtual void pad0b_00427030();
	virtual void pad0c_00427030();
	virtual void pad0d_00427030();
	virtual void pad0e_00427030();
	virtual void pad0f_00427030();
	virtual int v10_00427030();
};

struct M : MV_00427030
{
	char pad_0x4[0x2b8 - 4];
	M();
	bool Fn426CE0_00427030();
	void Fn426DF0_00427030(uint32_t id);
	bool Fn426480_00427030();
	bool Fn426BA0_00427030();
	void Fn426000_00427030();
	bool Fn426580_00427030(int a, int b);
	void Fn426FA0_00427030();
	void Fn426570_00427030(char c);
	int Fn426950_00427030();
	void Fn426EA0_00427030();
	int Fn426560_00427030();
};

#include <string>
#include <string.h>

struct GhostMgr_00427030
{
	virtual void pad00_00427030() = 0;
	virtual void pad01_00427030() = 0;
	virtual void pad02_00427030() = 0;
	virtual void pad03_00427030() = 0;
	virtual void pad04_00427030() = 0;
	virtual void pad05_00427030() = 0;
	virtual void pad06_00427030() = 0;
	virtual bool CreateEffect(const char *name, void **out) = 0;
};

extern GhostMgr_00427030 *gGhostMgr_00427030;      // 0x00B43D1C
struct FxI_00427030 : cIGZUnknown
{
	virtual void s03(int a) = 0;
	virtual void pad04_00427030() = 0;
	virtual void pad05_00427030() = 0;
	virtual void pad06_00427030() = 0;
	virtual void s07(void *xf) = 0;
};

struct MP_00427030 : M
{
	int PickIdleOffset_00427030();
	void StartGhostEffect();
	void Die_00427030();
	void Fn429040_00427030();
	void Fn427770_00427030(int a, int b, int c, int d, int e);
};

struct SFx_00427030
{
	bool a, b;
	float m[9];
	cS3DVector3 pos;
	float scale; };

#pragma code_seg(".text$00427030")
void MP_00427030::StartGhostEffect()
{
    GhostMgr_00427030 *mgr = gGhostMgr_00427030;
    F_00427030(cRZAutoRefCount<FxI_00427030>, 0x18c) = 0;
    if (mgr->CreateEffect("MySimGhost", F_00427030(cRZAutoRefCount<FxI_00427030>, 0x18c).AsPPVoid()))
    {
        cS3DVector3 p = F_00427030(cS3DVector3, 0xd0);
        SFx_00427030 fx;
        fx.pos = p;
        fx.m[0] = 1.0f;
        fx.m[3] = 0;
        fx.m[6] = 0;
        fx.m[1] = 0;
        fx.m[4] = 1.0f;
        fx.m[7] = 0;
        fx.m[2] = 0;
        fx.m[5] = 0;
        fx.m[8] = 1.0f;
        fx.scale = 1.0f;
        fx.b = true;
        fx.a = true;
        F_00427030(cRZAutoRefCount<FxI_00427030>, 0x18c)->s07(&fx);
        F_00427030(cRZAutoRefCount<FxI_00427030>, 0x18c)->s03(0);
    }
}
#pragma code_seg()


