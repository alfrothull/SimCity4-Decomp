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
#include "cRZString.h"
#include "cRZRandom.h"
#include "cIGZMessageServer2.h"
#include "cISCLua.h"

// ---- game.* Lua extensions at 0x409690-0x40AD10 (w25).
// Stand-in interfaces use offsets only; names from the Mac build / gzcom-dll headers.
struct lua_State_0040AC10;
extern "C" double atan(double);
#pragma intrinsic(atan)

class cISC4AdviceSubjectI_0040AC10 : public cIGZUnknown
{
public:
	virtual void S03() = 0;
	virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
	virtual cIGZUnknown *GetObject() = 0;                  // +0x20
	virtual uint32_t GetData1() = 0;                       // +0x24
	virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0;
	virtual bool Clone(cISC4AdviceSubjectI_0040AC10 **out) = 0;     // +0x34
};

class cISC4AdviceI_0040AC10 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual int GetAdvisorID() = 0;                        // +0x2C
	virtual void S12() = 0; virtual void S13() = 0;
	virtual bool SetFlags(int flags, bool on) = 0;         // +0x38
	virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0;
	virtual void S18() = 0; virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0;
	virtual void S22() = 0; virtual void S23() = 0; virtual void S24() = 0;
	virtual cISC4AdviceSubjectI_0040AC10 *GetEventSubject() = 0;    // +0x64
	virtual int GetEventID() = 0;                          // +0x68
};

struct sPct_0040AC10 { sPct_0040AC10() {} float v; };   // SC4Percentage (0..1)
class cISC4MySimI_0040AC10 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0;
	virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0;
	virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0;
	virtual void S23() = 0; virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0;
	virtual void S27() = 0; virtual void S28() = 0; virtual void S29() = 0; virtual void S30() = 0;
	virtual void S31() = 0; virtual void S32() = 0; virtual void S33() = 0; virtual void S34() = 0;
	virtual void S35() = 0; virtual void S36() = 0; virtual void S37() = 0; virtual void S38() = 0;
	virtual void S39() = 0; virtual void S40() = 0; virtual void S41() = 0; virtual void S42() = 0;
	virtual void S43() = 0; virtual void S44() = 0; virtual void S45() = 0; virtual void S46() = 0;
	virtual void S47() = 0; virtual void S48() = 0; virtual void S49() = 0;
	virtual int DistanceToClosest(uint32_t type) = 0;          // +0xC8
	virtual int DistanceToClosestSpecial(uint32_t type) = 0;   // +0xCC
	virtual sPct_0040AC10 LocalSchoolGrade(uint32_t type) = 0;          // +0xD0
	virtual sPct_0040AC10 LocalHospitalGrade(uint32_t type) = 0;        // +0xD4
	virtual void S54() = 0; virtual void S55() = 0; virtual void S56() = 0; virtual void S57() = 0;
	virtual void S58() = 0; virtual void S59() = 0; virtual void S60() = 0; virtual void S61() = 0;
	virtual void S62() = 0; virtual void S63() = 0; virtual void S64() = 0; virtual void S65() = 0;
	virtual void S66() = 0;
	virtual bool CreateDispatchTool() = 0;                     // +0x10C
};

class cISC4AdviceI_0040AC10;
class cISC4AdvisorI_0040AC10 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0;
	virtual cIGZString *GetName() = 0;                     // +0x18
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0;
	virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0;
	virtual void S19() = 0;
	virtual bool RetireAdvice(cISC4AdviceI_0040AC10 *advice) = 0;   // +0x50
};

class cISC4GroupObjectI_0040AC10 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0;
	virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0;
	virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0;
	virtual bool IsInGroup(int group) = 0;                 // +0x58
};
class cINdCancelI_0040AC10 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0;
	virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0;
	virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0;
	virtual void S23() = 0; virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0;
	virtual void S27() = 0; virtual void S28() = 0; virtual void S29() = 0; virtual void S30() = 0;
	virtual void S31() = 0; virtual void S32() = 0; virtual void S33() = 0;
	virtual void Cancel() = 0;                             // +0x88
};

class cSC4AdvisorSystemI_0040AC10 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual cISC4AdvisorI_0040AC10 *GetAdvisor(int id) = 0;         // +0x1C
	virtual void S08() = 0;
	virtual cRZRandom *GetRandom() = 0;                    // +0x24
	virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0;
	virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0;
	virtual void S18() = 0; virtual void S19() = 0;
	virtual cISC4AdviceI_0040AC10 *GetContextAdvice() = 0;          // +0x50
	virtual void S21() = 0;
	virtual int S22(int index) = 0;                        // +0x58
};
extern cSC4AdvisorSystemI_0040AC10 *gAdvisorSystem_0040AC10;   // 0x00B207C0

class cISC4OrdinanceI_0040AC10 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual int64_t GetEnactmentIncome() = 0;              // +0x2C
	virtual int64_t GetRetracmentIncome() = 0;             // +0x30
	virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0;
	virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual int64_t GetMonthlyAdjustedIncome() = 0;        // +0x50
};
class cISC4OrdinanceSimI_0040AC10 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual bool IsOrdinanceAvailable(uint32_t id) = 0;    // +0x1C
	virtual bool IsOrdinanceOn(uint32_t id) = 0;           // +0x20
	virtual void S09() = 0; virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0;
	virtual bool SetOrdinanceOn(uint32_t id, bool on) = 0; // +0x34
	virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0;
	virtual void S18() = 0; virtual void S19() = 0;
	virtual cISC4OrdinanceI_0040AC10 *GetOrdinanceByID(uint32_t id) = 0;   // +0x50
};
extern cISC4OrdinanceSimI_0040AC10 *gOrdinanceSim_0040AC10;   // 0x00B43D90

// the history warehouse (cISC4HistoryWarehouse, global 0x00B43DC0)
class cIGZDate_0040AC10;
class cISC4HistoryWarehouseI_0040AC10 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0;
	virtual bool GetCount(uint32_t type, const cIGZDate_0040AC10 &start, const cIGZDate_0040AC10 &end, float &count) = 0;   // +0x14
	virtual bool GetTrend(uint32_t type, const cIGZDate_0040AC10 &start, const cIGZDate_0040AC10 &end, float &m, float &b) = 0;   // +0x18
	virtual void S07() = 0;
	virtual bool GetPoint(uint32_t type, const cIGZDate_0040AC10 &date, float &value) = 0;   // +0x20
};
extern cISC4HistoryWarehouseI_0040AC10 *gHistory_0040AC10;   // 0x00B43DC0

// the date service (global 0x00B43D5C): GetCurrentDate() at +0x1C
class cIDateServiceI_0040AC10 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual cIGZDate_0040AC10 *GetCurrentDate() = 0;                // +0x1C
};
extern cIDateServiceI_0040AC10 *gDateService_0040AC10;   // 0x00B43D5C

class cIGZDate_0040AC10 : public cIGZUnknown
{
public:
	virtual void S03(); virtual void S04(); virtual void S05(); virtual void S06();
	virtual void S07(); virtual void S08(); virtual void S09(); virtual void S10();
	virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14();
	virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18();
	virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22();
	virtual void S23(); virtual void S24(); virtual void S25();
	virtual uint32_t DayNumber() const = 0;
};

class cSC4RewardAdvisorI_0040AC10 : public cIGZUnknown
{
public:
	bool Fn411F50(int id);     // 0x00411F50
	int Fn411F10(int id);      // 0x00411F10
};
unsigned long __cdecl RZHexToULong_0040AC10(const char *text);      // 0x0090FCEF
int __cdecl CombineGuids_0040AC10(int a, int b);                    // 0x004177B0

struct sCondStatus_0040AC10
{
	uint8_t status;
	uint16_t flags;
	cRZString name;
};
class cISC4CivicSimI_0040AC10 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0;
	virtual const sCondStatus_0040AC10 *GetStatus(int guid) = 0;                  // +0x18
};
extern cISC4CivicSimI_0040AC10 *gCivicSim_0040AC10;       // 0x00B43DB4

class cSimMgrI_0040AC10 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0;
	virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0;
	virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0;
	virtual void S23() = 0;
	virtual int GetDifficulty() = 0;                       // +0x60
};
extern cSimMgrI_0040AC10 *gSimMgr_0040AC10;     // 0x00B43CEC

class cITutorialI_0040AC10 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0;
	virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0;
	virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0;
	virtual void S23() = 0; virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0;
	virtual void S27() = 0; virtual void S28() = 0; virtual void S29() = 0; virtual void S30() = 0;
	virtual void S31() = 0; virtual void S32() = 0; virtual void S33() = 0; virtual void S34() = 0;
	virtual void S35() = 0;
	virtual cIGZUnknown *GetTutorialData() = 0;            // +0x90
};
extern cITutorialI_0040AC10 *gGame_0040AC10;     // 0x00B43C94 (inferred: the object whose +0x90 slot returns the tutorial data)

class cITutorialDataI_0040AC10 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0;
	virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0;
	virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0;
	virtual void S23() = 0; virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0;
	virtual void S27() = 0; virtual void S28() = 0; virtual void S29() = 0; virtual void S30() = 0;
	virtual void S31() = 0; virtual void S32() = 0; virtual void S33() = 0; virtual void S34() = 0;
	virtual void S35() = 0; virtual void S36() = 0; virtual void S37() = 0; virtual void S38() = 0;
	virtual void S39() = 0; virtual void S40() = 0; virtual void S41() = 0; virtual void S42() = 0;
	virtual void S43() = 0; virtual void S44() = 0; virtual void S45() = 0; virtual void S46() = 0;
	virtual void S47() = 0; virtual void S48() = 0; virtual void S49() = 0; virtual void S50() = 0;
	virtual void S51() = 0; virtual void S52() = 0; virtual void S53() = 0; virtual void S54() = 0;
	virtual void S55() = 0; virtual void S56() = 0; virtual void S57() = 0; virtual void S58() = 0;
	virtual void S59() = 0; virtual void S60() = 0; virtual void S61() = 0; virtual void S62() = 0;
	virtual void S63() = 0; virtual void S64() = 0;
	virtual int GetLesson() = 0;                           // +0x104
};

extern cIGZMessageServer2 *gMessageServer_0040AC10;   // 0x00B43CCC

template <class T> class cAdvRef_0040AC10
{
public:
	cAdvRef_0040AC10() : p(0) {}
	~cAdvRef_0040AC10() { if (p) p->Release(); }
	void **AsPPVoid()
	{
		if (p)
		{
			T *old = p;
			p = 0;
			old->Release();
		}
		return (void **)&p;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }
	T *p;
};

struct sLuaRef_0040AC10
{
	cISCLua *p;
	sLuaRef_0040AC10(lua_State_0040AC10 *L) : p(0)
	{
		cIGZUnknown *w = ((cIGZUnknown **)L)[-1];
		if (w)
			w->QueryInterface(0xEA10C4A2, (void **)&p);
	}
	~sLuaRef_0040AC10() { if (p) p->Release(); }
	cISCLua *operator->() const { return p; }
};

#pragma code_seg(".text$0040AC10")
int __cdecl LUAExtension_nd_cancel_0040AC10(lua_State_0040AC10 *L)
{
    sLuaRef_0040AC10 lua(L);
    cSC4AdvisorSystemI_0040AC10 *sys = gAdvisorSystem_0040AC10;
    sys->GetContextAdvice();
    if (lua->GetTop() > 0 && lua->IsUserData(-1) && lua->ToUserData(-1) && lua->Tag(-1) == sys->S22(0))
    {
        cISC4AdviceSubjectI_0040AC10 *subject = reinterpret_cast<cISC4AdviceSubjectI_0040AC10 *>(lua->ToUserTag(-1));
        if (subject && subject->GetObject())
        {
            cRZAutoRefCount<cINdCancelI_0040AC10> target;
            if (subject->GetObject()->QueryInterface(0x0773FEF1, target.AsPPVoid()))
            {
                target->Cancel();
                return 0;   // own exit: the failed query joins at the release with target already loaded
            }
        }
    }
    return 0;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
