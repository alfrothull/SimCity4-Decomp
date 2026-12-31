// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice, +4 cRZUnknown (vtable
// 0xA8089C), +0xC cIGZSerializable (vtable 0xA80884), members from +0x10.
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cIGZString.h"
#include "cRZRandom.h"
#include "cISCLua.h"
template <class T> struct W_prmw_0040A6B0 { T v; W_prmw_0040A6B0() {} W_prmw_0040A6B0(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_0040A6B0 &operator=(T x) { v = x; return *this; } };

// ---- game.* Lua extensions at 0x409690-0x40AD10 (w25).
// Stand-in interfaces use offsets only; names from the Mac build / gzcom-dll headers.
struct lua_State_0040A6B0;
extern "C" double atan(double);
#pragma intrinsic(atan)

class cISC4AdviceSubjectI_0040A6B0 : public cIGZUnknown
{
public:
	virtual void S03() = 0;
	virtual void S04() = 0; virtual void S05_0040A6B0() = 0; virtual void S06_0040A6B0() = 0; virtual void S07_0040A6B0() = 0;
	virtual cIGZUnknown *GetObject_0040A6B0() = 0;                  // +0x20
	virtual uint32_t GetData1_0040A6B0() = 0;                       // +0x24
	virtual void S10_0040A6B0() = 0; virtual void S11_0040A6B0() = 0; virtual void S12() = 0;
	virtual bool Clone_0040A6B0(cISC4AdviceSubjectI_0040A6B0 **out) = 0;     // +0x34
};

class cISC4AdviceI_0040A6B0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_0040A6B0() = 0; virtual void S06_0040A6B0() = 0;
	virtual void S07_0040A6B0() = 0; virtual void S08() = 0; virtual void S09_0040A6B0() = 0; virtual void S10_0040A6B0() = 0;
	virtual int GetAdvisorID() = 0;                        // +0x2C
	virtual void S12() = 0; virtual void S13_0040A6B0() = 0;
	virtual bool SetFlags_0040A6B0(int flags, bool on) = 0;         // +0x38
	virtual void S15_0040A6B0() = 0; virtual void S16() = 0; virtual void S17_0040A6B0() = 0;
	virtual void S18() = 0; virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0;
	virtual void S22() = 0; virtual void S23() = 0; virtual void S24() = 0;
	virtual cISC4AdviceSubjectI_0040A6B0 *GetEventSubject_0040A6B0() = 0;    // +0x64
	virtual int GetEventID_0040A6B0() = 0;                          // +0x68
};

struct sPct_0040A6B0 { sPct_0040A6B0() {} W_prmw_0040A6B0<float> v; };   // SC4Percentage (0..1)
class cISC4MySimI_0040A6B0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_0040A6B0() = 0; virtual void S06_0040A6B0() = 0;
	virtual void S07_0040A6B0() = 0; virtual void S08() = 0; virtual void S09_0040A6B0() = 0; virtual void S10_0040A6B0() = 0;
	virtual void S11_0040A6B0() = 0; virtual void S12() = 0; virtual void S13_0040A6B0() = 0; virtual void S14_0040A6B0() = 0;
	virtual void S15_0040A6B0() = 0; virtual void S16() = 0; virtual void S17_0040A6B0() = 0; virtual void S18() = 0;
	virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0;
	virtual void S23() = 0; virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0;
	virtual void S27() = 0; virtual void S28() = 0; virtual void S29() = 0; virtual void S30_0040A6B0() = 0;
	virtual void S31_0040A6B0() = 0; virtual void S32() = 0; virtual void S33() = 0; virtual void S34() = 0;
	virtual void S35() = 0; virtual void S36() = 0; virtual void S37_0040A6B0() = 0; virtual void S38() = 0;
	virtual void S39_0040A6B0() = 0; virtual void S40() = 0; virtual void S41_0040A6B0() = 0; virtual void S42() = 0;
	virtual void S43_0040A6B0() = 0; virtual void S44_0040A6B0() = 0; virtual void S45_0040A6B0() = 0; virtual void S46_0040A6B0() = 0;
	virtual void S47() = 0; virtual void S48() = 0; virtual void S49() = 0;
	virtual int DistanceToClosest_0040A6B0(uint32_t type) = 0;          // +0xC8
	virtual int DistanceToClosestSpecial_0040A6B0(uint32_t type) = 0;   // +0xCC
	virtual sPct_0040A6B0 LocalSchoolGrade_0040A6B0(uint32_t type) = 0;          // +0xD0
	virtual sPct_0040A6B0 LocalHospitalGrade(uint32_t type) = 0;        // +0xD4
	virtual void S54_0040A6B0() = 0; virtual void S55_0040A6B0() = 0; virtual void S56_0040A6B0() = 0; virtual void S57_0040A6B0() = 0;
	virtual void S58_0040A6B0() = 0; virtual void S59_0040A6B0() = 0; virtual void S60_0040A6B0() = 0; virtual void S61_0040A6B0() = 0;
	virtual void S62_0040A6B0() = 0; virtual void S63_0040A6B0() = 0; virtual void S64_0040A6B0() = 0; virtual void S65_0040A6B0() = 0;
	virtual void S66_0040A6B0() = 0;
	virtual bool CreateDispatchTool_0040A6B0() = 0;                     // +0x10C
};

class cISC4AdviceI_0040A6B0;
class cISC4AdvisorI_0040A6B0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_0040A6B0() = 0;
	virtual cIGZString *GetName_0040A6B0() = 0;                     // +0x18
	virtual void S07_0040A6B0() = 0; virtual void S08() = 0; virtual void S09_0040A6B0() = 0; virtual void S10_0040A6B0() = 0;
	virtual void S11_0040A6B0() = 0; virtual void S12() = 0; virtual void S13_0040A6B0() = 0; virtual void S14_0040A6B0() = 0;
	virtual void S15_0040A6B0() = 0; virtual void S16() = 0; virtual void S17_0040A6B0() = 0; virtual void S18() = 0;
	virtual void S19() = 0;
	virtual bool RetireAdvice_0040A6B0(cISC4AdviceI_0040A6B0 *advice) = 0;   // +0x50
};

class cSC4AdvisorSystemI_0040A6B0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_0040A6B0() = 0; virtual void S06_0040A6B0() = 0;
	virtual cISC4AdvisorI_0040A6B0 *GetAdvisor(int id) = 0;         // +0x1C
	virtual void S08() = 0;
	virtual cRZRandom *GetRandom_0040A6B0() = 0;                    // +0x24
	virtual void S10_0040A6B0() = 0; virtual void S11_0040A6B0() = 0; virtual void S12() = 0; virtual void S13_0040A6B0() = 0;
	virtual void S14_0040A6B0() = 0; virtual void S15_0040A6B0() = 0; virtual void S16() = 0; virtual void S17_0040A6B0() = 0;
	virtual void S18() = 0; virtual void S19() = 0;
	virtual cISC4AdviceI_0040A6B0 *GetContextAdvice() = 0;          // +0x50
	virtual void S21() = 0;
	virtual int S22(int index) = 0;                        // +0x58
};
extern cSC4AdvisorSystemI_0040A6B0 *gAdvisorSystem_0040A6B0;   // 0x00B207C0

struct sLuaRef_0040A6B0
{
	cISCLua *p;
	sLuaRef_0040A6B0(lua_State_0040A6B0 *L) : p(0)
	{
		cIGZUnknown *w = ((cIGZUnknown **)L)[-1];
		if (w)
			w->QueryInterface(0xEA10C4A2, (void **)&p);
	}
	~sLuaRef_0040A6B0() { if (p) p->Release(); }
	cISCLua *operator->() const { return p; }
};

#pragma code_seg(".text$0040A6B0")
int __cdecl LUAExtension_mysim_local_hospital_grade_0040A6B0(lua_State_0040A6B0 *L)
{
    int type;
    sLuaRef_0040A6B0 lua_0040A6B0(L);
    cSC4AdvisorSystemI_0040A6B0 *sys = gAdvisorSystem_0040A6B0;
    cISC4AdvisorI_0040A6B0 *advisor = sys->GetAdvisor(sys->GetContextAdvice()->GetAdvisorID());
    cISC4MySimI_0040A6B0 *mysim;
    if (lua_0040A6B0->GetTop() <= 0 || !lua_0040A6B0->IsNumber(-1) || !advisor || !advisor->QueryInterface(0x0A1DA42F, (void **)&mysim))
    {
        lua_0040A6B0->PushNil();
        return 1;
    }
    else
    {
        type = (int)lua_0040A6B0->ToNumber(-1);
        lua_0040A6B0->PushNumber(mysim->LocalHospitalGrade(type).v * 100.0f);
        mysim->Release();
    }
    return 1;
}
#pragma code_seg()
