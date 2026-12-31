//@@block 0040A390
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

// ---- game.* Lua extensions at 0x409690-0x40AD10 (w25).
// Stand-in interfaces use offsets only; names from the Mac build / gzcom-dll headers.
struct lua_State_0040A390;
extern "C" double atan(double);
#pragma intrinsic(atan)

class cISC4AdviceSubjectI_0040A390 : public cIGZUnknown
{
public:
	virtual void S03() = 0;
	virtual void S04() = 0; virtual void S05_0040A390() = 0; virtual void S06_0040A390() = 0; virtual void S07_0040A390() = 0;
	virtual cIGZUnknown *GetObject_0040A390() = 0;                  // +0x20
	virtual uint32_t GetData1() = 0;                       // +0x24
	virtual void S10_0040A390() = 0; virtual void S11_0040A390() = 0; virtual void S12() = 0;
	virtual bool Clone_0040A390(cISC4AdviceSubjectI_0040A390 **out) = 0;     // +0x34
};

class cISC4AdviceI_0040A390 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_0040A390() = 0; virtual void S06_0040A390() = 0;
	virtual void S07_0040A390() = 0; virtual void S08() = 0; virtual void S09_0040A390() = 0; virtual void S10_0040A390() = 0;
	virtual int GetAdvisorID_0040A390() = 0;                        // +0x2C
	virtual void S12() = 0; virtual void S13_0040A390() = 0;
	virtual bool SetFlags_0040A390(int flags, bool on) = 0;         // +0x38
	virtual void S15_0040A390() = 0; virtual void S16() = 0; virtual void S17_0040A390() = 0;
	virtual void S18() = 0; virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0;
	virtual void S22() = 0; virtual void S23() = 0; virtual void S24() = 0;
	virtual cISC4AdviceSubjectI_0040A390 *GetEventSubject() = 0;    // +0x64
	virtual int GetEventID_0040A390() = 0;                          // +0x68
};

class cISC4AdviceI_0040A390;
class cISC4AdvisorI_0040A390 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_0040A390() = 0;
	virtual cIGZString *GetName_0040A390() = 0;                     // +0x18
	virtual void S07_0040A390() = 0; virtual void S08() = 0; virtual void S09_0040A390() = 0; virtual void S10_0040A390() = 0;
	virtual void S11_0040A390() = 0; virtual void S12() = 0; virtual void S13_0040A390() = 0; virtual void S14_0040A390() = 0;
	virtual void S15_0040A390() = 0; virtual void S16() = 0; virtual void S17_0040A390() = 0; virtual void S18() = 0;
	virtual void S19() = 0;
	virtual bool RetireAdvice_0040A390(cISC4AdviceI_0040A390 *advice) = 0;   // +0x50
};

class cSC4AdvisorSystemI_0040A390 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_0040A390() = 0; virtual void S06_0040A390() = 0;
	virtual cISC4AdvisorI_0040A390 *GetAdvisor_0040A390(int id) = 0;         // +0x1C
	virtual void S08() = 0;
	virtual cRZRandom *GetRandom_0040A390() = 0;                    // +0x24
	virtual void S10_0040A390() = 0; virtual void S11_0040A390() = 0; virtual void S12() = 0; virtual void S13_0040A390() = 0;
	virtual void S14_0040A390() = 0; virtual void S15_0040A390() = 0; virtual void S16() = 0; virtual void S17_0040A390() = 0;
	virtual void S18() = 0; virtual void S19() = 0;
	virtual cISC4AdviceI_0040A390 *GetContextAdvice() = 0;          // +0x50
	virtual void S21() = 0;
	virtual int S22(int index) = 0;                        // +0x58
};
extern cSC4AdvisorSystemI_0040A390 *gAdvisorSystem_0040A390;   // 0x00B207C0

struct sLuaRef_0040A390
{
	cISCLua *p;
	sLuaRef_0040A390(lua_State_0040A390 *L) : p(0)
	{
		cIGZUnknown *w = ((cIGZUnknown **)L)[-1];
		if (w)
			w->QueryInterface(0xEA10C4A2, (void **)&p);
	}
	~sLuaRef_0040A390() { if (p) p->Release(); }
	cISCLua *operator->() const { return p; }
};

#pragma code_seg(".text$0040A390")
int __cdecl LUAExtension_disaster_distance_0040A390(lua_State_0040A390 *L)
{
	sLuaRef_0040A390 lua_0040A390(L);
	cISC4AdviceSubjectI_0040A390 *subject = gAdvisorSystem_0040A390->GetContextAdvice()->GetEventSubject();
	if (subject)
	{
		lua_0040A390->PushNumber((double)subject->GetData1());
		return 1;
	}
	lua_0040A390->PushNil();
	return 1;
}












#pragma code_seg()




