// cSC4MySim, second batch: event pushes, ChangeResidence, simulate_balloons, DistanceToClosest.
// cSC4MySim (Mac name; clsid 0x4A1DBBBF) methods, first batch.  Layout (from the
// constructor at 0x00429890): cSC4Advisor base (size 0xB8: vtables at +0, +8 cISC4Advisor,
// +0xC, +0x10), cISC4MySim interface base at +0xB8 (vtable 0xA85080; "S" below takes that
// pointer), members from +0xBC up to 0x2B8.  Method names are Mac names where the
// cISC4MySim header order ties them; FnXXXXXX are unidentified members of the full object.
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZCOM.h"
#define F(T, o) (*(T *)((char *)this + (o)))
#define FM(m, T, o) (*(T *)((char *)(m) + (o)))

// --- stand-in interfaces (slot index in the name)
struct SB
{
	virtual void pad00() = 0;
	virtual void pad01() = 0;
	virtual void pad02() = 0;
	virtual void pad03() = 0;
	virtual void pad04() = 0;
	virtual void v05() = 0;
	virtual void pad06() = 0;
	virtual bool v07(void *p, int a, int b) = 0;
	virtual void pad08() = 0;
	virtual void pad09() = 0;
	virtual void pad0a() = 0;
	virtual void pad0b() = 0;
	virtual void pad0c() = 0;
	virtual bool v0d(void *p) = 0;
	virtual void pad0e() = 0;
	virtual void pad0f() = 0;
	virtual void pad10() = 0;
	virtual void pad11() = 0;
	virtual void pad12() = 0;
	virtual void pad13() = 0;
	virtual void pad14() = 0;
	virtual void pad15() = 0;
	virtual void pad16() = 0;
	virtual void pad17() = 0;
	virtual void pad18() = 0;
	virtual void pad19() = 0;
	virtual void pad1a() = 0;
	virtual void pad1b() = 0;
	virtual void pad1c() = 0;
	virtual void pad1d() = 0;
	virtual void pad1e() = 0;
	virtual void pad1f() = 0;
	virtual void v20() = 0;
	virtual void pad21() = 0;
	virtual void pad22() = 0;
	virtual void v23() = 0;
	virtual void pad24() = 0;
	virtual void pad25() = 0;
	virtual void pad26() = 0;
	virtual void v27() = 0;
	virtual void pad28() = 0;
	virtual void pad29() = 0;
	virtual void pad2a() = 0;
	virtual void pad2b() = 0;
	virtual void pad2c() = 0;
	virtual void pad2d() = 0;
	virtual void pad2e() = 0;
	virtual void pad2f() = 0;
	virtual void pad30() = 0;
	virtual void pad31() = 0;
	virtual void pad32() = 0;
	virtual void pad33() = 0;
	virtual void pad34() = 0;
	virtual void pad35() = 0;
	virtual void pad36() = 0;
	virtual void pad37() = 0;
	virtual bool v38() = 0;
	virtual void pad39() = 0;
	virtual void pad3a() = 0;
	virtual void pad3b() = 0;
	virtual void pad3c() = 0;
	virtual void pad3d() = 0;
	virtual void pad3e() = 0;
	virtual void pad3f() = 0;
	virtual bool v40() = 0;
	virtual void pad41() = 0;
	virtual void pad42() = 0;
	virtual void pad43() = 0;
	virtual void v44() = 0;
};

// command tools created by the MySim (ChangeHouse, ChangeJob, Dispatch)
struct M;

// the full object (this of the cSC4Advisor part)
struct MV
{
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void pad03();
	virtual void pad04();
	virtual void pad05();
	virtual void pad06();
	virtual void pad07();
	virtual void pad08();
	virtual void pad09();
	virtual void pad0a();
	virtual void pad0b();
	virtual void pad0c();
	virtual void pad0d();
	virtual void pad0e();
	virtual void pad0f();
	virtual int v10();
};

struct M : MV
{
	char pad_0x4[0x2b8 - 4];
	M();
	bool Fn426CE0();
	void Fn426DF0(uint32_t id);
	bool Fn426480();
	bool Fn426BA0();
	void Fn426000();
	bool Fn426580(int a, int b);
	void Fn426FA0();
	void Fn426570(char c);
	int Fn426950();
	void Fn426EA0();
	int Fn426560();
};

// the cISC4MySim part (this = object + 0xB8)
struct S : SB
{
	int GetHomeName();
	int GetJobName();
	int GetJobTitle();
	void HideResidence();
	void SetPylonVisibility(int v);
	void DoNeighborConnectionRemoved(int a, int b);
	bool CreateDispatchTool();
	bool CreateChangeHouseTool();
	bool CreateChangeJobTool();
	void LeaveForWork();
	void ReturnHome();
	bool CanUDriveIt();
	uint32_t GetModelButtonBitmapID(bool pedestrian);
};

#include <list>
#include <vector>
#include <map>
#include <math.h>

cIGZCOM *GZCOM();

struct SubjI : cIGZUnknown
{
	virtual void pad03() = 0;
	virtual void pad04() = 0;
	virtual void pad05() = 0;
	virtual void pad06() = 0;
	virtual void s07(cIGZUnknown *o) = 0;
	virtual void pad08() = 0;
	virtual void pad09() = 0;
	virtual void s0a(int v) = 0;
};

struct AdvI
{
	virtual void pad00() = 0;
	virtual void pad01() = 0;
	virtual void pad02() = 0;
	virtual void pad03() = 0;
	virtual void pad04() = 0;
	virtual void pad05() = 0;
	virtual void pad06() = 0;
	virtual void pad07() = 0;
	virtual void pad08() = 0;
	virtual void pad09() = 0;
	virtual void pad0a() = 0;
	virtual void pad0b() = 0;
	virtual void pad0c() = 0;
	virtual void pad0d() = 0;
	virtual void pad0e() = 0;
	virtual void pad0f() = 0;
	virtual void pad10() = 0;
	virtual void pad11() = 0;
	virtual bool PushEvent(uint32_t guid, SubjI *s) = 0;
	virtual bool CommandWouldTrigger(uint32_t id) = 0;
};

struct OccI : cIGZUnknown
{
	virtual int s03() = 0;
};

typedef std::map<uint32_t, int> MapUI;
struct Rect4 { int l, t, r, b; };
struct VWM { Rect4 *Fn46BFA0(int h); };
struct GX
{
	virtual void pad00() = 0;
	virtual void pad01() = 0;
	virtual void pad02() = 0;
	virtual void pad03() = 0;
	virtual void pad04() = 0;
	virtual void pad05() = 0;
	virtual void pad06() = 0;
	virtual void pad07() = 0;
	virtual void pad08() = 0;
	virtual void pad09() = 0;
	virtual void pad0a() = 0;
	virtual void pad0b() = 0;
	virtual void pad0c() = 0;
	virtual void pad0d() = 0;
	virtual void pad0e() = 0;
	virtual void pad0f() = 0;
	virtual void pad10() = 0;
	virtual void pad11() = 0;
	virtual void pad12() = 0;
	virtual void pad13() = 0;
	virtual void pad14() = 0;
	virtual void pad15() = 0;
	virtual VWM *s16() = 0;
};

extern GX *gWinSys;                 // 0x00B43D04

inline float Dist2D(float x1, float y1, float x2, float y2)
{
	float dx = x1 - x2;
	float dy = y1 - y2;
	float s = dx * dx; s += dy * dy; return (float)sqrt(s);
}

struct MB : M
{
	void Fn4276E0(int which, int idx);
	void simulate_balloons(bool all);
	int Fn424B80(int a);
	void Fn42AA40();
	void Fn42C050();
};

struct SC : S
{
	bool GetCurrentScreenLocationXY(int *x, int *y);
	void DoBuildingAdded(OccI *occ);
	void DoFireAdded(float x, float y);
	void DoPipeBurst(float x, float y);
	void DoTornado(float x, float y);
	bool ChangeResidence(OccI *occ);
	int DistanceToClosest(uint32_t type);
	void DoBuildingRemoved(void *occ, int reason);
};

#pragma code_seg(".text$00425F20")
bool SC::GetCurrentScreenLocationXY(int *x, int *y)
{
	int h = ((M *)((char *)this - 0xb8))->v10();
	if (h != -1)
	{
		VWM *w = gWinSys->s16();
		if (w)
		{
			Rect4 *r = w->Fn46BFA0(h);
			if (r)
			{
				*x = r->l + (r->r - r->l) / 2;
				*y = r->t + 0x19;
				return true;
			}
		}
	}
	return false;
}

#pragma code_seg(".text$00426060")
void SC::DoBuildingAdded(OccI *occ)
{
	if (F(int, 8) && F(int, 0xc))
	{
		cRZAutoRefCount<SubjI> subj;
		if (GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subj.AsPPVoid()))
		{
			int k = ((MB *)((char *)this - 0xb8))->Fn424B80(occ->s03());
			subj->s07(occ);
			subj->s0a(k);
			((AdvI *)((char *)this - 0xb0))->PushEvent(0xCA4E8986, subj);
		}
	}
}

#pragma code_seg(".text$00426120")
void SC::DoFireAdded(float x, float y)
{
	if (F(int, 8))
	{
		cRZAutoRefCount<SubjI> subj;
		if (GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subj.AsPPVoid()))
		{
			subj->s0a((int)Dist2D(x, y, F(float, 0x18), F(float, 0x20)));
			((AdvI *)((char *)this - 0xb0))->PushEvent(0xEA5E4E89, subj);
		}
	}
}

#pragma code_seg(".text$004261D0")
void SC::DoPipeBurst(float x, float y)
{
	if (F(int, 8))
	{
		cRZAutoRefCount<SubjI> subj;
		if (GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subj.AsPPVoid()))
		{
			subj->s0a((int)Dist2D(x, y, F(float, 0x18), F(float, 0x20)));
			((AdvI *)((char *)this - 0xb0))->PushEvent(0x6A5E598C, subj);
		}
	}
}

#pragma code_seg(".text$00426280")
void SC::DoTornado(float x, float y)
{
	if (F(int, 8))
	{
		cRZAutoRefCount<SubjI> subj;
		if (GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subj.AsPPVoid()))
		{
			subj->s0a((int)Dist2D(x, y, F(float, 0x18), F(float, 0x20)));
			((AdvI *)((char *)this - 0xb0))->PushEvent(0x0A5E8243, subj);
		}
	}
}

#pragma code_seg(".text$00427600")
int SC::DistanceToClosest(uint32_t type)
{
	if (F(int, 8))
	{
		MapUI *m = F(MapUI *, 0x130);
		if (m)
		{
			MapUI::iterator it = m->find(type);
			if (it != m->end())
				return (*it).second;
		}
	}
	return -1;
}

#pragma code_seg()
