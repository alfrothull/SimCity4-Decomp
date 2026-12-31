// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice_00422770 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice_00422770 interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice_00422770, +4 cRZUnknown (vtable
// 0xA8089C), +0xC cIGZSerializable_00422770 (vtable 0xA80884), members from +0x10.
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZCOM.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"

cIGZCOM *GZCOM();

class cIGZSerializable_00422770 : public cIGZUnknown
{
public:
	virtual bool Write(cIGZOStream &out) = 0;
	virtual bool Read(cIGZIStream &in) = 0;
	virtual uint32_t GetGZCLSID() = 0;
};

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)
struct sTextKey_00422770
{
	int32_t a, b, c;
	sTextKey_00422770() : a(0), b(0), c(0) {}
};

class cTextRefBase_00422770 : public cRZString
{
public:
	cTextRefBase_00422770();                  // 0x00603000 (vtable 0xA85478)
	cTextRefBase_00422770(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	void GetKey_00422770(sTextKey_00422770 *key) const;   // 0x00602F70
	int32_t keyA, keyB, keyC;
};
// (vtable 0xA812F8; the constructor at 0x00417A30 takes a char*)
class cTextRef_00422770 : public cTextRefBase_00422770
{
public:
	cTextRef_00422770() {}
	cTextRef_00422770(const char *s);     // 0x00417A30
	virtual cIGZString &operator=(const cIGZString &other) { return cRZString::operator=(other); }
};

class cISC4AdviceSubject_00422770;
// interface cISC4Advice_00422770 (0x8A09F5F5), method order as in the vtable at 0x00A808B8
class cISC4Advice_00422770 : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual bool Clone_00422770(cISC4Advice_00422770 **out) = 0;
	virtual int32_t GetMood_00422770() = 0;
	virtual int32_t GetPriority_00422770() = 0;
	virtual bool GetTrigger_00422770() = 0;
	virtual cIGZString *GetTriggerString_00422770() = 0;
	virtual int32_t GetGUID_00422770() = 0;
	virtual int32_t GetAdvisorID_00422770() = 0;
	virtual int32_t SetAdvisorID_00422770(int32_t id) = 0;
	virtual int32_t GetSessionID_00422770() = 0;
	virtual bool SetFlags_00422770(int32_t flags, bool on) = 0;
	virtual bool CheckFlags_00422770(int32_t flags) = 0;
	virtual int32_t GetFrequencyInDays_00422770() = 0;
	virtual int32_t GetTimeOutInDays_00422770() = 0;
	virtual cIGZString *GetTextTitle_00422770() = 0;
	virtual int32_t GetTextTitleGUID_00422770() = 0;
	virtual cIGZString *GetTextMessage_00422770() = 0;
	virtual int32_t GetTextMessageGUID_00422770() = 0;
	virtual bool DoLink_00422770(const cIGZString &name) = 0;
	virtual void NotifyGlobalEffectTriggerChanged_00422770() = 0;
	virtual bool SetEventSubject_00422770(cISC4AdviceSubject_00422770 *subject) = 0;
	virtual cISC4AdviceSubject_00422770 *GetEventSubject_00422770() = 0;
	virtual int32_t GetEventID_00422770() = 0;
	virtual int32_t GetCommandID_00422770() = 0;
	virtual bool UpdateText_00422770() = 0;
};

// ---- cSC4Advisor_00422770 (Mac: cSC4Advisor_00422770, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase_00422770 (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor_00422770 (0xA811B0), +0xC cIGZSerializable_00422770
// (0xA81194), +0x10 cIGZMessageTarget_00422770 (0xA81184), members from +0x14.
#include <map>
#include <set>
#include <list>

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)
template <class T> class cAdvRef_00422770
{
public:
	cAdvRef_00422770() : p(0) {}
	cAdvRef_00422770(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cAdvRef_00422770(const cAdvRef_00422770 &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cAdvRef_00422770()
	{
		if (p)
			p->Release();
	}
	cAdvRef_00422770 &operator=(const cAdvRef_00422770 &o)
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

class cIGZMessage2_00422770;
class cIGZMessageTarget_00422770 : public cIGZUnknown
{
public:
	virtual bool DoMessage(cIGZMessage2_00422770 *msg) = 0;
};

class cRZMessage2Standard_00422770 : public cIGZUnknown
{
public:
	cRZMessage2Standard_00422770();                    // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	char pad_0x4[0x2c - 4];
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType_00422770(uint32_t type);                 // +0x14
	virtual bool OpEq_00422770(const cRZMessage2Standard_00422770 &other) const;
	virtual bool OpLess_00422770(const cRZMessage2Standard_00422770 &other) const;
	virtual bool GetHasData1_00422770() const;
	virtual uint32_t GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1_00422770(uint32_t data);                // +0x2C
	virtual void SetVoid1_00422770(void *data);
	virtual bool GetHasData2_00422770() const;
	virtual uint32_t GetData2_00422770() const;
	virtual void *GetVoid2_00422770() const;
	virtual void SetData2_00422770(uint32_t data);                // +0x40
	virtual void SetVoid2_00422770(void *data);
	virtual bool GetHasData3_00422770() const;
	virtual uint32_t GetData3_00422770() const;
	virtual void *GetVoid3_00422770() const;
	virtual void SetData3_00422770(uint32_t data);
	virtual void SetVoid3_00422770(void *data);
	virtual bool GetHasData4_00422770() const;
	virtual uint32_t GetData4_00422770() const;
	virtual void *GetVoid4_00422770() const;
	virtual void SetData4_00422770(uint32_t data);
	virtual void SetVoid4_00422770(void *data);
	virtual bool GetHasString_00422770() const;
	virtual bool GetString_00422770(uint32_t iid, void **outPtr);
	virtual void SetString_00422770(cIGZString *str);
	virtual bool GetHasIGZUnknown_00422770() const;
	virtual cIGZUnknown *GetIGZUnknown();
	virtual void SetIGZUnknown_00422770(cIGZUnknown *unknown);    // +0x84
};

class cISC4Advisor_00422770 : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual int32_t GetID() const = 0;
	virtual cTextRef_00422770 *GetName_00422770() const = 0;
	virtual void SetName_00422770(const cIGZString &name) = 0;
	virtual cTextRef_00422770 *GetPersonalName_00422770() const = 0;
	virtual void SetPersonalName_00422770(const cIGZString &name) = 0;
	virtual void *GetCurrentAdvices_00422770() const = 0;
	virtual void *GetCurrentAdvices_00422770() = 0;
	virtual cISC4Advice_00422770 *GetAdviceByGUID_00422770(int32_t guid) = 0;
	virtual cISC4Advice_00422770 *GetAdviceBySessionID_00422770(int32_t sessionID) const = 0;
	virtual bool Simulate_00422770(int32_t mode) = 0;
	virtual int32_t GetHeadAnimCount_00422770(bool gender) = 0;
	virtual bool SetHeadAnim_00422770(bool gender, int32_t anim) = 0;
	virtual int32_t GetHeadAnimID_00422770(int32_t index) = 0;
	virtual bool PushEvent(int32_t guid, cIGZUnknown *subject) = 0;
	virtual bool CommandWouldTrigger_00422770(uint32_t commandID) = 0;
	virtual bool RetireAdvice_00422770(cISC4Advice_00422770 *advice) = 0;

	bool InitBase_00422770(int32_t id);               // 0x00410100 (non-virtual alias of cSC4Advisor_00422770::Init, for calls)
	bool ShutdownBase_00422770();                     // 0x0040ED30 (non-virtual alias of cSC4Advisor_00422770::Shutdown, for calls)
};

// the entries of the current-advice list (16 bytes)
struct sAdviceEntry_00422770
{
	cAdvRef_00422770<cISC4Advice_00422770> advice;
	int32_t f4, f8, fc;
};

class cAdvSysI_00422770 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool AddAdvisor_00422770(cISC4Advisor_00422770 *a) = 0;
	virtual bool RemoveAdvisor_00422770(int32_t id) = 0;
	virtual cISC4Advisor_00422770 *GetAdvisor_00422770(int32_t id) = 0;
	virtual void *GetAdvisors_00422770() = 0;
	virtual intptr_t GetRandom_00422770() = 0;
	virtual void *GetScriptingContext_00422770() = 0;
	virtual bool DoLink_00422770(const cIGZString &s) = 0;
	virtual bool SetGlobalValue(const char *name, double value) = 0;                      // +0x34
	virtual bool SetGlobalValue(const char *name, cIGZString *value) = 0;
	virtual bool SetLocalValue_00422770(const char *name, double value, void *subject) = 0;
	virtual bool PushEvent(int32_t evt, void *subject) = 0;
	virtual bool SubscribeToEvent_00422770(int32_t evt, cISC4Advisor_00422770 *advisor) = 0;
	virtual bool UnsubscribeFromEvent_00422770(int32_t evt, cISC4Advisor_00422770 *advisor) = 0;   // +0x44
};
extern cAdvSysI_00422770 *gAdvisorSys_00422770;   // 0x00B207C0

struct cAdviceLess_00422770
{
	bool operator()(const cAdvRef_00422770<cISC4Advice_00422770> &a, const cAdvRef_00422770<cISC4Advice_00422770> &b) const;   // 0x0040D990
};

class cSC4Advisor_00422770 : public cRZUnknown, public cISC4Advisor_00422770, public cIGZSerializable_00422770, public cIGZMessageTarget_00422770
{
public:
	cSC4Advisor_00422770();                           // 0x0040FEA0
	virtual ~cSC4Advisor_00422770();                  // 0x0040F250

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual int32_t GetID() const;
	virtual cTextRef_00422770 *GetName_00422770() const;
	virtual void SetName_00422770(const cIGZString &name);
	virtual cTextRef_00422770 *GetPersonalName_00422770() const;
	virtual void SetPersonalName_00422770(const cIGZString &name);
	virtual void *GetCurrentAdvices_00422770() const;
	virtual void *GetCurrentAdvices_00422770();
	virtual cISC4Advice_00422770 *GetAdviceByGUID_00422770(int32_t guid);
	virtual cISC4Advice_00422770 *GetAdviceBySessionID_00422770(int32_t sessionID) const;
	virtual bool Simulate_00422770(int32_t mode);
	virtual int32_t GetHeadAnimCount_00422770(bool gender);
	virtual bool SetHeadAnim_00422770(bool gender, int32_t anim);
	virtual int32_t GetHeadAnimID_00422770(int32_t index);
	virtual bool PushEvent(int32_t guid, cIGZUnknown *subject);
	virtual bool CommandWouldTrigger_00422770(uint32_t commandID);
	virtual bool RetireAdvice_00422770(cISC4Advice_00422770 *advice);

	virtual bool Write(cIGZOStream &out);
	virtual bool Read(cIGZIStream &in);
	virtual uint32_t GetGZCLSID();

	virtual bool DoMessage(cIGZMessage2_00422770 *msg);

	virtual void simulate_day_00422770();             // Mac names
	virtual void simulate_day_events_00422770();
	virtual void simulate_month_00422770();

	void PostAdvisorMessage_00422770(uint32_t a, uint32_t b);   // 0x0040D910 (inferred name)
	void OnAdviceActivation_00422770(sAdviceEntry_00422770 *entry);     // 0x0040DF20 (Mac: on_advice_activation)
	void OnAdviceDeactivation_00422770(sAdviceEntry_00422770 *entry);   // 0x0040DF90 (Mac: on_advice_deactivation)
	void SimulateDayBase_00422770();                  // 0x0040F460 (non-virtual alias of simulate_day_00422770, for calls)

protected:
	int32_t m14;                              // +0x14
	cTextRef_00422770 mName;                           // +0x18
	cTextRef_00422770 mPersonalName;                   // +0x38
	int32_t m58, mDay, mID, mCursor, m68;     // +0x58 .. +0x68 (+0x5C = current day, +0x60 = id)
	std::map<uint32_t, int32_t> m6c;          // +0x6C
	std::map<cAdvRef_00422770<cISC4Advice_00422770>, int32_t, cAdviceLess_00422770> mPending;   // +0x78
	std::vector<sAdviceEntry_00422770> mAdvices;       // +0x84
	int32_t mHeadIndex;                       // +0x90
	bool mHeadGender;                         // +0x94
	std::vector<int32_t> mHeads0;             // +0x98
	std::vector<int32_t> mHeads1;             // +0xA4
	std::list<std::pair<int32_t, cAdvRef_00422770<cIGZUnknown> > > mB0;   // +0xB0
	bool mB4;                                 // +0xB4
};

// the derived advisor class (Mac name: cSC4AdvisorBase_00422770; vtable 0xA812CC)
class cSC4AdvisorBase_00422770 : public cSC4Advisor_00422770
{
public:
	cSC4AdvisorBase_00422770();                       // 0x0040FFF0
	virtual ~cSC4AdvisorBase_00422770();              // 0x0040FCC0

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool DoMessage(cIGZMessage2_00422770 *msg);
	virtual void simulate_day_00422770();
	virtual void simulate_month_00422770();
	virtual void update_variables_00422770();

protected:
	bool mB8;                                 // +0xB8
	bool mB9;                                 // +0xB9
	int32_t mBC;                              // +0xBC
};

// ---- stand-in service interfaces (only the used slots)
class cISC4SimpleOccupant_00422770 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_00422770() = 0; virtual void *AsPropertyHolder_00422770() = 0;
	virtual int32_t GetType() = 0;                      // +0x1C
	virtual void S08() = 0; virtual void S09_00422770() = 0; virtual void S10_00422770() = 0; virtual void S11_00422770() = 0;
	virtual void S12() = 0; virtual void S13_00422770() = 0; virtual void S14_00422770() = 0; virtual void S15_00422770() = 0;
	virtual void S16() = 0; virtual void S17_00422770() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0;
	virtual bool IsOccupantGroup_00422770(uint32_t group) = 0;   // +0x58
};

// raw red-black tree node/header (STLport _Rb_tree layout), for iteration the original inlined
struct sRbNode_00422770
{
	char color;
	sRbNode_00422770 *parent, *left, *right;
	int32_t key, value;
};
inline sRbNode_00422770 *RbInc_00422770(sRbNode_00422770 *x)
{
	if (x->right != 0)
	{
		x = x->right;
		while (x->left != 0)
			x = x->left;
	}
	else
	{
		sRbNode_00422770 *y = x->parent;
		while (x == y->right)
		{
			x = y;
			y = y->parent;
		}
		if (x->right != y)
			x = y;
	}
	return x;
}
// temporary key reference whose pointer the compiler knows is unchanged (const member)
template <class T> class cAdvKeyRef_00422770
{
public:
	cAdvKeyRef_00422770(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	~cAdvKeyRef_00422770()
	{
		if (p)
			p->Release();
	}
	T *const p;
};
inline const cAdvRef_00422770<cISC4Advice_00422770> &AdvKey_00422770(const cAdvKeyRef_00422770<cISC4Advice_00422770> &k)
{
	return *(const cAdvRef_00422770<cISC4Advice_00422770> *)&k;
}

// ---- cSC4AdvisorUtility_00422770 (vtable 0xA83B8C); member +0xC0 (bool)
class cSC4AdvisorUtility_00422770 : public cSC4AdvisorBase_00422770
{
public:
	cSC4AdvisorUtility_00422770() : mC0_00422770(false) {}       // inline in the factory (0x00420DD0)
	virtual ~cSC4AdvisorUtility_00422770() {}           // scalar deleting destructor at 0x00420E20

	virtual bool Init(int32_t id);             // 0x004229C0
	virtual bool Shutdown();                   // 0x00422AA0
	virtual uint32_t GetGZCLSID();             // 0x00420D30
	virtual bool DoMessage(cIGZMessage2_00422770 *message);   // 0x00422770
	virtual void simulate_day_events_00422770();        // 0x00422B40
	virtual void update_variables_00422770();           // 0x004220A0

	void update_power_variables_00422770();             // 0x00421030 (inferred name)
	void update_neighbor_variables_00422770();          // 0x00421AB0 (inferred name)

protected:
	bool mC0_00422770;                                  // +0xC0
};

// created by class 0x6A26D049; only the used slot
class cISC4AdviceSubject_00422770 : public cIGZUnknown    // iid 0x6A26D050
{
public:
	virtual void vfn_0x0c_00422770() = 0; virtual void vfn_0x10_00422770() = 0; virtual void vfn_0x14_00422770() = 0; virtual void vfn_0x18_00422770() = 0;
	virtual void vfn_0x1c(cIGZUnknown *subject) = 0;   // +0x1c
};

#pragma code_seg(".text$00422770")
bool cSC4AdvisorUtility_00422770::DoMessage(cIGZMessage2_00422770 *message)
{
	cRZMessage2Standard_00422770 *standardMessage = reinterpret_cast<cRZMessage2Standard_00422770 *>(message);
	cAdvSysI_00422770 *advisorSystem = gAdvisorSys_00422770;
	switch (standardMessage->GetType())
	{
	case 0xCA358F85:
		advisorSystem->SetGlobalValue("g_power_strike", 1.0);
		gAdvisorSys_00422770->PushEvent(0xEA31A30A, 0);
		break;
	case 0x99EF1142:
	case 0x99EF1143:
	{
		cISC4SimpleOccupant_00422770 *occupant = static_cast<cISC4SimpleOccupant_00422770 *>(standardMessage->GetVoid1());
		if (occupant->GetType() == 0x278128A0 || occupant->GetType() == 0xC772BF98)
		{
			if (mBC == 0)
				PostAdvisorMessage_00422770(0, 0);
			mBC |= 3;
		}
		cSC4AdvisorBase_00422770::DoMessage(message);
		break;
	}
	case 0xCA358F9C:
		advisorSystem->SetGlobalValue("g_power_strike", 0.0);
		gAdvisorSys_00422770->PushEvent(0x2A31A30F, 0);
		break;
	case 0xEA418D8F:
	{
		if (mBC == 0)
			PostAdvisorMessage_00422770(0, 0);
		mBC |= 4;
		int32_t eventId;
		switch (standardMessage->GetData1())
		{
		case 3: eventId = 0x3A383059; break;
		case 4: eventId = 0x0A383053; break;
		case 5: eventId = 0xAA383052; break;
		case 6: eventId = 0x4A383049; break;
		default: return true;
		}
		cRZAutoRefCount<cISC4AdviceSubject_00422770> subject;
		GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
		subject->vfn_0x1c(standardMessage->GetIGZUnknown());
		PushEvent(eventId, subject);
		break;
	}
	case 0xCA8F3DB6:
		if (mBC & 3)
			update_power_variables_00422770();
		if (mBC & 4)
			update_neighbor_variables_00422770();
		cSC4AdvisorBase_00422770::DoMessage(message);
		break;
	default:
		return cSC4AdvisorBase_00422770::DoMessage(message);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
