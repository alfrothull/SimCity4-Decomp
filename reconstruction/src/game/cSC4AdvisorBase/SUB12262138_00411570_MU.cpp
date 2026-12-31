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
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cISC4Advice.h"
#include "cISC4BuildingOccupant.h"

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)
struct sTextKey_00411570
{
	int32_t a, b, c;
	sTextKey_00411570() : a(0), b(0), c(0) {}
};

class cTextRefBase_00411570 : public cRZString
{
public:
	cTextRefBase_00411570();                  // 0x00603000 (vtable 0xA85478)
	cTextRefBase_00411570(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	void GetKey_00411570(sTextKey_00411570 *key) const;   // 0x00602F70
	int32_t keyA, keyB, keyC;
};
// (vtable 0xA812F8; the constructor at 0x00417A30 takes a char*)
class cTextRef_00411570 : public cTextRefBase_00411570
{
public:
	cTextRef_00411570() {}
	cTextRef_00411570(const char *s);     // 0x00417A30
	virtual cIGZString &operator=(const cIGZString &other) { return cRZString::operator=(other); }
};

// interface cISC4Advice_00411570 (0x8A09F5F5), method order as in the vtable at 0x00A808B8
// ---- cSC4Advisor_00411570 (Mac: cSC4Advisor_00411570, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase_00411570 (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor_00411570 (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget_00411570 (0xA81184), members from +0x14.
#include <map>
#include <set>
#include <list>

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)
template <class T> class cAdvRef_00411570
{
public:
	cAdvRef_00411570() : p(0) {}
	cAdvRef_00411570(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cAdvRef_00411570(const cAdvRef_00411570 &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cAdvRef_00411570()
	{
		if (p)
			p->Release();
	}
	cAdvRef_00411570 &operator=(const cAdvRef_00411570 &o)
	{
		if (&o != this)
		{
			T *q = o.p;
			T *old = p;
			if (q != old)
			{
				if (q)
					q->AddRef();
				p = q;
				if (old)
					old->Release();
			}
		}
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }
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
	T *p;
};

class cIGZMessage2_00411570;
class cIGZMessageTarget_00411570 : public cIGZUnknown
{
public:
	virtual bool DoMessage(cIGZMessage2_00411570 *msg) = 0;
};

class cRZMessage2Standard_00411570 : public cIGZUnknown
{
public:
	cRZMessage2Standard_00411570();                    // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	char pad[0x2c - 4];
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType_00411570(uint32_t type);                 // +0x14
	virtual bool OpEq_00411570(const cRZMessage2Standard_00411570 &other) const;
	virtual bool OpLess_00411570(const cRZMessage2Standard_00411570 &other) const;
	virtual bool GetHasData1_00411570() const;
	virtual uint32_t GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1_00411570(uint32_t data);                // +0x2C
	virtual void SetVoid1_00411570(void *data);
	virtual bool GetHasData2_00411570() const;
	virtual uint32_t GetData2() const;
	virtual void *GetVoid2_00411570() const;
	virtual void SetData2_00411570(uint32_t data);                // +0x40
	virtual void SetVoid2_00411570(void *data);
	virtual bool GetHasData3_00411570() const;
	virtual uint32_t GetData3_00411570() const;
	virtual void *GetVoid3_00411570() const;
	virtual void SetData3_00411570(uint32_t data);
	virtual void SetVoid3_00411570(void *data);
	virtual bool GetHasData4_00411570() const;
	virtual uint32_t GetData4_00411570() const;
	virtual void *GetVoid4_00411570() const;
	virtual void SetData4_00411570(uint32_t data);
	virtual void SetVoid4_00411570(void *data);
	virtual bool GetHasString_00411570() const;
	virtual bool GetString_00411570(uint32_t iid, void **outPtr);
	virtual void SetString_00411570(cIGZString *str);
	virtual bool GetHasIGZUnknown_00411570() const;
	virtual cIGZUnknown *GetIGZUnknown_00411570();
	virtual void SetIGZUnknown_00411570(cIGZUnknown *unknown);    // +0x84
};

class cISC4Advisor_00411570 : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual int32_t GetID() const = 0;
	virtual cTextRef_00411570 *GetName_00411570() const = 0;
	virtual void SetName_00411570(const cIGZString &name) = 0;
	virtual cTextRef_00411570 *GetPersonalName_00411570() const = 0;
	virtual void SetPersonalName_00411570(const cIGZString &name) = 0;
	virtual void *GetCurrentAdvices_00411570() const = 0;
	virtual void *GetCurrentAdvices_00411570() = 0;
	virtual cISC4Advice *GetAdviceByGUID_00411570(int32_t guid) = 0;
	virtual cISC4Advice *GetAdviceBySessionID_00411570(int32_t sessionID) const = 0;
	virtual bool Simulate_00411570(int32_t mode) = 0;
	virtual int32_t GetHeadAnimCount_00411570(bool gender) = 0;
	virtual bool SetHeadAnim_00411570(bool gender, int32_t anim) = 0;
	virtual int32_t GetHeadAnimID_00411570(int32_t index) = 0;
	virtual bool PushEvent_00411570(int32_t guid, cIGZUnknown *subject) = 0;
	virtual bool CommandWouldTrigger_00411570(uint32_t commandID) = 0;
	virtual bool RetireAdvice_00411570(cISC4Advice *advice) = 0;

	bool InitBase_00411570(int32_t id);               // 0x00410100 (non-virtual alias of cSC4Advisor_00411570::Init, for calls)
	bool ShutdownBase_00411570();                     // 0x0040ED30 (non-virtual alias of cSC4Advisor_00411570::Shutdown, for calls)
};

// the entries of the current-advice list (16 bytes)
struct sAdviceEntry_00411570
{
	cAdvRef_00411570<cISC4Advice> advice;
	int32_t f4, f8, fc;
};

struct cAdviceLess_00411570
{
	bool operator()(const cAdvRef_00411570<cISC4Advice> &a, const cAdvRef_00411570<cISC4Advice> &b) const;   // 0x0040D990
};

class cSC4Advisor_00411570 : public cRZUnknown, public cISC4Advisor_00411570, public cIGZSerializable, public cIGZMessageTarget_00411570
{
public:
	cSC4Advisor_00411570();                           // 0x0040FEA0
	virtual ~cSC4Advisor_00411570();                  // 0x0040F250

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual int32_t GetID() const;
	virtual cTextRef_00411570 *GetName_00411570() const;
	virtual void SetName_00411570(const cIGZString &name);
	virtual cTextRef_00411570 *GetPersonalName_00411570() const;
	virtual void SetPersonalName_00411570(const cIGZString &name);
	virtual void *GetCurrentAdvices_00411570() const;
	virtual void *GetCurrentAdvices_00411570();
	virtual cISC4Advice *GetAdviceByGUID_00411570(int32_t guid);
	virtual cISC4Advice *GetAdviceBySessionID_00411570(int32_t sessionID) const;
	virtual bool Simulate_00411570(int32_t mode);
	virtual int32_t GetHeadAnimCount_00411570(bool gender);
	virtual bool SetHeadAnim_00411570(bool gender, int32_t anim);
	virtual int32_t GetHeadAnimID_00411570(int32_t index);
	virtual bool PushEvent_00411570(int32_t guid, cIGZUnknown *subject);
	virtual bool CommandWouldTrigger_00411570(uint32_t commandID);
	virtual bool RetireAdvice_00411570(cISC4Advice *advice);

	virtual bool Write(cIGZOStream &out);
	virtual bool Read(cIGZIStream &in);
	virtual uint32_t GetGZCLSID();

	virtual bool DoMessage(cIGZMessage2_00411570 *msg);

	virtual void simulate_day_00411570();             // Mac names
	virtual void simulate_day_events_00411570();
	virtual void simulate_month_00411570();

	void PostAdvisorMessage_00411570(uint32_t a, uint32_t b);   // 0x0040D910 (inferred name)
	void OnAdviceActivation_00411570(sAdviceEntry_00411570 *entry);     // 0x0040DF20 (Mac: on_advice_activation)
	void OnAdviceDeactivation_00411570(sAdviceEntry_00411570 *entry);   // 0x0040DF90 (Mac: on_advice_deactivation)
	void SimulateDayBase_00411570();                  // 0x0040F460 (non-virtual alias of simulate_day_00411570, for calls)

protected:
	int32_t m14;                              // +0x14
	cTextRef_00411570 mName;                           // +0x18
	cTextRef_00411570 mPersonalName;                   // +0x38
	int32_t m58, mDay, mID, mCursor, m68;     // +0x58 .. +0x68 (+0x5C = current day, +0x60 = id)
	std::map<uint32_t, int32_t> m6c;          // +0x6C
	std::map<cAdvRef_00411570<cISC4Advice>, int32_t, cAdviceLess_00411570> mPending;   // +0x78
	std::vector<sAdviceEntry_00411570> mAdvices;       // +0x84
	int32_t mHeadIndex;                       // +0x90
	bool mHeadGender;                         // +0x94
	std::vector<int32_t> mHeads0;             // +0x98
	std::vector<int32_t> mHeads1;             // +0xA4
	std::list<std::pair<int32_t, cAdvRef_00411570<cIGZUnknown> > > mB0;   // +0xB0
	bool mB4;                                 // +0xB4
};

// the derived advisor class (Mac name: cSC4AdvisorBase_00411570; vtable 0xA812CC)
class cSC4AdvisorBase_00411570 : public cSC4Advisor_00411570
{
public:
	cSC4AdvisorBase_00411570();                       // 0x0040FFF0
	virtual ~cSC4AdvisorBase_00411570();              // 0x0040FCC0

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool DoMessage(cIGZMessage2_00411570 *msg);
	virtual void simulate_day_00411570();
	virtual void simulate_month_00411570();
	virtual void update_variables_00411570();

protected:
	bool mB8;                                 // +0xB8
	bool mB9;                                 // +0xB9
	int32_t mBC;                              // +0xBC
};

// ---- the interfaces used here (slots not used are placeholders)
class cISCPropertyHolder_00411570;
class cISC4Occupant_00411570 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00411570() = 0; virtual void vfn_0x10_00411570() = 0; virtual void vfn_0x14_00411570() = 0;
	virtual cISCPropertyHolder_00411570 *AsPropertyHolder() = 0;   // +0x18
	virtual uint32_t GetType() = 0;                       // +0x1C
};
struct cBuildingAdviceInfo_00411570
{
	cBuildingAdviceInfo_00411570() : field_0x00_00411570(0), field_0x04_00411570(0), messageID(0) {}

	uint32_t field_0x00_00411570;
	uint32_t field_0x04_00411570;
	uint32_t messageID;                                   // +0x08, passed on to PostAdvisorMessage_00411570
};
class cISC4BuildingAdviceTable_00411570 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00411570() = 0; virtual void vfn_0x10_00411570() = 0; virtual void vfn_0x14_00411570() = 0; virtual void vfn_0x18_00411570() = 0;
	virtual void vfn_0x1c_00411570() = 0; virtual void vfn_0x20_00411570() = 0; virtual void vfn_0x24_00411570() = 0; virtual void vfn_0x28_00411570() = 0;
	virtual void vfn_0x2c_00411570() = 0; virtual void vfn_0x30_00411570() = 0; virtual void vfn_0x34_00411570() = 0;
	virtual bool GetInfo(uint32_t buildingType, cBuildingAdviceInfo_00411570 &info) = 0;   // +0x38
};
extern cISC4BuildingAdviceTable_00411570 *gSvcB43D68_00411570;   // 0x00B43D68
class cISC4AdviceStatusTable_00411570 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00411570() = 0; virtual void vfn_0x10_00411570() = 0; virtual void vfn_0x14_00411570() = 0;
	virtual const uint8_t *GetStatus(uint32_t guid) = 0;  // +0x18
};
extern cISC4AdviceStatusTable_00411570 *gCivicSim_00411570;      // 0x00B43DB4

bool GetPropertyValue_00411570(cISCPropertyHolder_00411570 *holder, uint32_t property, bool &value);   // 0x005FD390
// the binary asks for the holder first and only then clears the result and takes its address (0x004115EF..0x004115FD);
// written in place in DoMessage the order is the other way round (tested)
// codegen-only: forceinline, plain inline form tested (cl calls it, the original expands it)
__forceinline bool GetBoolProperty_00411570(cISCPropertyHolder_00411570 *holder, uint32_t property)
{
	bool value = false;
	GetPropertyValue_00411570(holder, property, value);
	return value;
}
// reference-counted pointer whose AsPPVoid is the shared out-of-line function at 0x004F20A0
template <class T> class cQueryRef_00411570
{
public:
	cQueryRef_00411570() : p(0) {}
	~cQueryRef_00411570()
	{
		if (p)
			p->Release();
	}
	void **AsPPVoid();                       // 0x004F20A0
	T *operator->() const { return p; }
	T *p;
};

#pragma code_seg(".text$00411570")
bool cSC4AdvisorBase_00411570::DoMessage(cIGZMessage2_00411570 *message)
{
	cRZMessage2Standard_00411570 *standardMessage = (cRZMessage2Standard_00411570 *)message;
	switch ((int32_t)standardMessage->GetType())
	{
	case 0xC2C09554:
		PostAdvisorMessage_00411570(2, 0);
		break;
	case 0x99EF1142:
	case 0x99EF1143:
	{
		cISC4Occupant_00411570 *occupant = (cISC4Occupant_00411570 *)standardMessage->GetVoid1();
		if (occupant->GetType() == 0x278128A0 && GetBoolProperty_00411570(occupant->AsPropertyHolder(), 0xEA3209F8))
		{
			cQueryRef_00411570<cISC4BuildingOccupant> building;
			cBuildingAdviceInfo_00411570 info;
			if (occupant->QueryInterface(0x87DDA3A9, building.AsPPVoid()))
			{
				cISC4BuildingAdviceTable_00411570 *table = gSvcB43D68_00411570;
				if (table && table->GetInfo(building->GetBuildingType(), info))
					PostAdvisorMessage_00411570(1, info.messageID);
			}
		}
		break;
	}
	case 0xCA8F3DB6:
		if (standardMessage->GetData1() == 1)
		{
			uint32_t guid = standardMessage->GetData2();
			cISC4Advice *advice = GetAdviceByGUID_00411570(guid);
			if (advice)
			{
				advice->GetTrigger();
				const uint8_t *status = gCivicSim_00411570->GetStatus(guid);
				if (!status || !(*status & 2))
				{
					advice->SetFlags(8, true);
					mB8 = true;
				}
			}
		}
		else if (standardMessage->GetData1() == 2)
		{
			std::vector<sAdviceEntry_00411570>::iterator it = mAdvices.begin(), last = mAdvices.end();
			while (it != last)
			{
				cISC4Advice *advice = (it++)->advice;
				if (advice && advice->CheckFlags(0x1000))
					advice->GetTrigger();
			}
		}
		break;
	case 0x26D31EC1:
		update_variables_00411570();
		break;
	case 0xEA8AE29A:
		for (int i = 0, count = (int)mAdvices.size(); i < count; ++i)
		{
			sAdviceEntry_00411570 &entry = mAdvices[i];
			cAdvRef_00411570<cIGZSerializable> serializable;
			if (entry.advice->QueryInterface(0xE4FDA3D4, (void **)&serializable.p) &&
			    serializable->GetGZCLSID() == 0xAA371C32)
				entry.advice->GetTrigger();
		}
		break;
	}
	return cSC4Advisor_00411570::DoMessage(message);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
