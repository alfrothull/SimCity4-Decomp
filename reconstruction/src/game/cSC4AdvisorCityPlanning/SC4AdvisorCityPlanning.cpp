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

class cIGZSerializable : public cIGZUnknown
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
struct sTextKey
{
	int32_t a, b, c;
	sTextKey() : a(0), b(0), c(0) {}
};

class cTextRefBase : public cRZString
{
public:
	cTextRefBase();                  // 0x00603000 (vtable 0xA85478)
	cTextRefBase(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	void GetKey(sTextKey *key) const;   // 0x00602F70
	int32_t keyA, keyB, keyC;
};
// (vtable 0xA812F8; the constructor at 0x00417A30 takes a char*)
class cTextRef : public cTextRefBase
{
public:
	cTextRef() {}
	cTextRef(const char *s);     // 0x00417A30
	virtual cIGZString &operator=(const cIGZString &other) { return cRZString::operator=(other); }
};

class cISC4AdviceSubject;
// interface cISC4Advice (0x8A09F5F5), method order as in the vtable at 0x00A808B8
class cISC4Advice : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual bool Clone(cISC4Advice **out) = 0;
	virtual int32_t GetMood() = 0;
	virtual int32_t GetPriority() = 0;
	virtual bool GetTrigger() = 0;
	virtual cIGZString *GetTriggerString() = 0;
	virtual int32_t GetGUID() = 0;
	virtual int32_t GetAdvisorID() = 0;
	virtual int32_t SetAdvisorID(int32_t id) = 0;
	virtual int32_t GetSessionID() = 0;
	virtual bool SetFlags(int32_t flags, bool on) = 0;
	virtual bool CheckFlags(int32_t flags) = 0;
	virtual int32_t GetFrequencyInDays() = 0;
	virtual int32_t GetTimeOutInDays() = 0;
	virtual cIGZString *GetTextTitle() = 0;
	virtual int32_t GetTextTitleGUID() = 0;
	virtual cIGZString *GetTextMessage() = 0;
	virtual int32_t GetTextMessageGUID() = 0;
	virtual bool DoLink(const cIGZString &name) = 0;
	virtual void NotifyGlobalEffectTriggerChanged() = 0;
	virtual bool SetEventSubject(cISC4AdviceSubject *subject) = 0;
	virtual cISC4AdviceSubject *GetEventSubject() = 0;
	virtual int32_t GetEventID() = 0;
	virtual int32_t GetCommandID() = 0;
	virtual bool UpdateText() = 0;
};

// ---- cSC4Advisor (Mac: cSC4Advisor, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget (0xA81184), members from +0x14.
#include <map>
#include <set>
#include <list>

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)
template <class T> class cAdvRef
{
public:
	cAdvRef() : p(0) {}
	cAdvRef(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cAdvRef(const cAdvRef &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cAdvRef()
	{
		if (p)
			p->Release();
	}
	cAdvRef &operator=(const cAdvRef &o)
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

class cIGZMessage2;
class cIGZMessageTarget : public cIGZUnknown
{
public:
	virtual bool DoMessage(cIGZMessage2 *msg) = 0;
};

class cRZMessage2Standard : public cIGZUnknown
{
public:
	cRZMessage2Standard();                    // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	char pad_0x4[0x2c - 4];
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType(uint32_t type);                 // +0x14
	virtual bool OpEq(const cRZMessage2Standard &other) const;
	virtual bool OpLess(const cRZMessage2Standard &other) const;
	virtual bool GetHasData1() const;
	virtual uint32_t GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1(uint32_t data);                // +0x2C
	virtual void SetVoid1(void *data);
	virtual bool GetHasData2() const;
	virtual uint32_t GetData2() const;
	virtual void *GetVoid2() const;
	virtual void SetData2(uint32_t data);                // +0x40
	virtual void SetVoid2(void *data);
	virtual bool GetHasData3() const;
	virtual uint32_t GetData3() const;
	virtual void *GetVoid3() const;
	virtual void SetData3(uint32_t data);
	virtual void SetVoid3(void *data);
	virtual bool GetHasData4() const;
	virtual uint32_t GetData4() const;
	virtual void *GetVoid4() const;
	virtual void SetData4(uint32_t data);
	virtual void SetVoid4(void *data);
	virtual bool GetHasString() const;
	virtual bool GetString(uint32_t iid, void **outPtr);
	virtual void SetString(cIGZString *str);
	virtual bool GetHasIGZUnknown() const;
	virtual cIGZUnknown *GetIGZUnknown();
	virtual void SetIGZUnknown(cIGZUnknown *unknown);    // +0x84
};

class cIGZMessageServer2 : public cIGZUnknown
{
public:
	virtual bool MessageSend(cRZMessage2Standard *msg) = 0;
	virtual bool MessagePost(cRZMessage2Standard *msg, bool pushFront) = 0;
	virtual bool AddNotification(cIGZMessageTarget *target, uint32_t msgType) = 0;
	virtual bool RemoveNotification(cIGZMessageTarget *target, uint32_t msgType) = 0;
	virtual void GeneralMessagePostToTarget(cRZMessage2Standard *msg, cIGZMessageTarget *target) = 0;
};
extern cIGZMessageServer2 *gMessageServer;   // 0x00B43CCC

class cISC4Advisor : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual int32_t GetID() const = 0;
	virtual cTextRef *GetName() const = 0;
	virtual void SetName(const cIGZString &name) = 0;
	virtual cTextRef *GetPersonalName() const = 0;
	virtual void SetPersonalName(const cIGZString &name) = 0;
	virtual void *GetCurrentAdvices() const = 0;
	virtual void *GetCurrentAdvices() = 0;
	virtual cISC4Advice *GetAdviceByGUID(int32_t guid) = 0;
	virtual cISC4Advice *GetAdviceBySessionID(int32_t sessionID) const = 0;
	virtual bool Simulate(int32_t mode) = 0;
	virtual int32_t GetHeadAnimCount(bool gender) = 0;
	virtual bool SetHeadAnim(bool gender, int32_t anim) = 0;
	virtual int32_t GetHeadAnimID(int32_t index) = 0;
	virtual bool PushEvent(int32_t guid, cIGZUnknown *subject) = 0;
	virtual bool CommandWouldTrigger(uint32_t commandID) = 0;
	virtual bool RetireAdvice(cISC4Advice *advice) = 0;

	bool InitBase(int32_t id);               // 0x00410100 (non-virtual alias of cSC4Advisor::Init, for calls)
	bool ShutdownBase();                     // 0x0040ED30 (non-virtual alias of cSC4Advisor::Shutdown, for calls)
};

// the entries of the current-advice list (16 bytes)
struct sAdviceEntry
{
	cAdvRef<cISC4Advice> advice;
	int32_t f4, f8, fc;
};

class cAdvSysI : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool AddAdvisor(cISC4Advisor *a) = 0;
	virtual bool RemoveAdvisor(int32_t id) = 0;
	virtual cISC4Advisor *GetAdvisor(int32_t id) = 0;
	virtual void *GetAdvisors() = 0;
	virtual intptr_t GetRandom() = 0;
	virtual void *GetScriptingContext() = 0;
	virtual bool DoLink(const cIGZString &s) = 0;
	virtual bool SetGlobalValue(const char *name, double value) = 0;                      // +0x34
	virtual bool SetGlobalValue(const char *name, cIGZString *value) = 0;
	virtual bool SetLocalValue(const char *name, double value, void *subject) = 0;
	virtual bool PushEvent(int32_t evt, void *subject) = 0;
	virtual bool SubscribeToEvent(int32_t evt, cISC4Advisor *advisor) = 0;
	virtual bool UnsubscribeFromEvent(int32_t evt, cISC4Advisor *advisor) = 0;   // +0x44
};
extern cAdvSysI *gAdvisorSys;   // 0x00B207C0

struct cAdviceLess
{
	bool operator()(const cAdvRef<cISC4Advice> &a, const cAdvRef<cISC4Advice> &b) const;   // 0x0040D990
};

class cSC4Advisor : public cRZUnknown, public cISC4Advisor, public cIGZSerializable, public cIGZMessageTarget
{
public:
	cSC4Advisor();                           // 0x0040FEA0
	virtual ~cSC4Advisor();                  // 0x0040F250

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual int32_t GetID() const;
	virtual cTextRef *GetName() const;
	virtual void SetName(const cIGZString &name);
	virtual cTextRef *GetPersonalName() const;
	virtual void SetPersonalName(const cIGZString &name);
	virtual void *GetCurrentAdvices() const;
	virtual void *GetCurrentAdvices();
	virtual cISC4Advice *GetAdviceByGUID(int32_t guid);
	virtual cISC4Advice *GetAdviceBySessionID(int32_t sessionID) const;
	virtual bool Simulate(int32_t mode);
	virtual int32_t GetHeadAnimCount(bool gender);
	virtual bool SetHeadAnim(bool gender, int32_t anim);
	virtual int32_t GetHeadAnimID(int32_t index);
	virtual bool PushEvent(int32_t guid, cIGZUnknown *subject);
	virtual bool CommandWouldTrigger(uint32_t commandID);
	virtual bool RetireAdvice(cISC4Advice *advice);

	virtual bool Write(cIGZOStream &out);
	virtual bool Read(cIGZIStream &in);
	virtual uint32_t GetGZCLSID();

	virtual bool DoMessage(cIGZMessage2 *msg);

	virtual void simulate_day();             // Mac names
	virtual void simulate_day_events();
	virtual void simulate_month();

	void PostAdvisorMessage(uint32_t a, uint32_t b);   // 0x0040D910 (inferred name)
	void OnAdviceActivation(sAdviceEntry *entry);     // 0x0040DF20 (Mac: on_advice_activation)
	void OnAdviceDeactivation(sAdviceEntry *entry);   // 0x0040DF90 (Mac: on_advice_deactivation)
	void SimulateDayBase();                  // 0x0040F460 (non-virtual alias of simulate_day, for calls)

protected:
	int32_t m14;                              // +0x14
	cTextRef mName;                           // +0x18
	cTextRef mPersonalName;                   // +0x38
	int32_t m58, mDay, mID, mCursor, m68;     // +0x58 .. +0x68 (+0x5C = current day, +0x60 = id)
	std::map<uint32_t, int32_t> m6c;          // +0x6C
	std::map<cAdvRef<cISC4Advice>, int32_t, cAdviceLess> mPending;   // +0x78
	std::vector<sAdviceEntry> mAdvices;       // +0x84
	int32_t mHeadIndex;                       // +0x90
	bool mHeadGender;                         // +0x94
	std::vector<int32_t> mHeads0;             // +0x98
	std::vector<int32_t> mHeads1;             // +0xA4
	std::list<std::pair<int32_t, cAdvRef<cIGZUnknown> > > mB0;   // +0xB0
	bool mB4;                                 // +0xB4
};

// the derived advisor class (Mac name: cSC4AdvisorBase; vtable 0xA812CC)
class cSC4AdvisorBase : public cSC4Advisor
{
public:
	cSC4AdvisorBase();                       // 0x0040FFF0
	virtual ~cSC4AdvisorBase();              // 0x0040FCC0

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool DoMessage(cIGZMessage2 *msg);
	virtual void simulate_day();
	virtual void simulate_month();
	virtual void update_variables();

protected:
	bool mB8;                                 // +0xB8
	bool mB9;                                 // +0xB9
	int32_t mBC;                              // +0xBC
};

// ---- stand-in service interfaces (only the used slots)
class cISC4DeptBudget : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0;
	virtual float *GetFundingPercentage() = 0;          // +0x28
};
class cISC4BudgetSimS : public cIGZUnknown
{
public:
	virtual void B03() = 0;
	virtual void B04() = 0;
	virtual void B05() = 0;
	virtual int64_t GetTotalFunds() = 0;                     // +0x18
	virtual void B07() = 0;
	virtual void B08() = 0;
	virtual void B09() = 0;
	virtual void B10() = 0;
	virtual void B11() = 0;
	virtual void B12() = 0;
	virtual void B13() = 0;
	virtual int64_t GetTotalMonthlyExpense() = 0;            // +0x38
	virtual void B15() = 0;
	virtual int64_t GetTotalMonthlyIncome() = 0;             // +0x40
	virtual void B17() = 0;
	virtual void B18() = 0;
	virtual int64_t GetTaxIncome() = 0;                      // +0x4C
	virtual void B20() = 0;
	virtual void B21() = 0;
	virtual void B22() = 0;
	virtual void B23() = 0;
	virtual void B24() = 0;
	virtual void B25() = 0;
	virtual void B26() = 0;
	virtual void B27() = 0;
	virtual cISC4DeptBudget *GetDepartmentBudget(uint32_t id) = 0;   // +0x70
	virtual void B29() = 0;
	virtual void B30() = 0;
	virtual void B31() = 0;
	virtual void B32() = 0;
	virtual void B33() = 0;
	virtual void B34() = 0;
	virtual void B35() = 0;
	virtual float GetTaxRate(uint32_t group) = 0;            // +0x90
	virtual void B37() = 0;
	virtual void B38() = 0;
	virtual void B39() = 0;
	virtual void B40() = 0;
	virtual int64_t GetTotalBorrowed() = 0;                  // +0xA4
	virtual int64_t GetCurrentBorrowingLimit() = 0;          // +0xA8
	virtual void B43() = 0;
	virtual void B44() = 0;
	virtual int64_t GetTotalMonthlyBondPayments() = 0;       // +0xB4
};
extern cISC4BudgetSimS *gBudgetSim;   // 0x00B43D64

// raw red-black tree node/header (STLport _Rb_tree layout), for iteration the original inlined
struct sRbNode
{
	char color;
	sRbNode *parent, *left, *right;
	int32_t key, value;
};
struct sRbMap
{
	sRbNode *head;
	uint32_t count;
};
inline sRbNode *RbInc(sRbNode *x)
{
	if (x->right != 0)
	{
		x = x->right;
		while (x->left != 0)
			x = x->left;
	}
	else
	{
		sRbNode *y = x->parent;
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
template <class T> class cAdvKeyRef
{
public:
	cAdvKeyRef(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	~cAdvKeyRef()
	{
		if (p)
			p->Release();
	}
	T *const p;
};
inline const cAdvRef<cISC4Advice> &AdvKey(const cAdvKeyRef<cISC4Advice> &k)
{
	return *(const cAdvRef<cISC4Advice> *)&k;
}

class cSC4AdvisorCityPlanning : public cSC4AdvisorBase
{
public:
	cSC4AdvisorCityPlanning();                       // 0x00412100
	virtual ~cSC4AdvisorCityPlanning();              // 0x00411E70

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x00411810
	virtual bool Init(int32_t id);                   // 0x004118C0
	virtual bool Shutdown();                         // 0x004119F0
	virtual bool Write(cIGZOStream &out);            // 0x00411C80
	virtual bool Read(cIGZIStream &in);              // 0x004123E0
	virtual uint32_t GetGZCLSID();                   // 0x00411800
	virtual bool DoMessage(cIGZMessage2 *msg);       // 0x004121D0
	virtual void update_variables();                 // 0x00412530

	void update_occupant_variables();                // 0x00411BC0
	int32_t GetLandmarkCount(int32_t key);           // 0x00411F10
	bool HasLandmark(int32_t key);                   // 0x00411F50

protected:
	bool mC0;                                         // +0xC0
	int32_t mC4, mC8, mCC;                            // +0xC4 buildings, parks, recreation counts
	std::map<int32_t, int32_t> mD0;                   // +0xD0
};

#pragma code_seg(".text$00411800")
uint32_t cSC4AdvisorCityPlanning::GetGZCLSID()
{
	return 0x2A5F877D;
}

#pragma code_seg(".text$00411810")
bool cSC4AdvisorCityPlanning::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 0x2A5F877D:
		*outPtr = this;
		AddRef();
		return true;
	}
	return cSC4Advisor::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$00411BC0")
void cSC4AdvisorCityPlanning::update_occupant_variables()
{
	cAdvSysI *sys = gAdvisorSys;
	sys->SetGlobalValue("g_parks_funding_p", *gBudgetSim->GetDepartmentBudget(0x8A4260A6)->GetFundingPercentage() * 100.0f);
	sys->SetGlobalValue("g_landmarks_funding_p", *gBudgetSim->GetDepartmentBudget(0x8A416368)->GetFundingPercentage() * 100.0f);
	sys->SetGlobalValue("g_num_buildings", (double)mC4);
	sys->SetGlobalValue("g_num_parks", (double)mC8);
	sys->SetGlobalValue("g_num_recreation", (double)mCC);
}

#pragma code_seg(".text$00412100")
cSC4AdvisorCityPlanning::cSC4AdvisorCityPlanning()
	: mC0(false), mC4(0), mC8(0), mCC(0)
{
}

#pragma code_seg(".text$00411E70")
cSC4AdvisorCityPlanning::~cSC4AdvisorCityPlanning()
{
}

#pragma code_seg(".text$004121A0")
cISC4Advisor *CreateAdvisorCityPlanning()
{
	return new cSC4AdvisorCityPlanning;
}


#pragma code_seg(".text$004118C0")
bool cSC4AdvisorCityPlanning::Init(int32_t id)
{
	if (cSC4AdvisorBase::Init(id))
	{
		mB8 = true;
		if (!mC0)
		{
			mC0 = true;
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget *>(this), 0xEA394B74);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget *>(this), 0xCB3BE815);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget *>(this), 0xEB3BE415);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget *>(this), 0x2B3BE44A);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget *>(this), 0x6B3BE6D8);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget *>(this), 0x0B3BE81A);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget *>(this), 0x8A394DC4);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget *>(this), 0x4A490D33);
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$004119F0")
bool cSC4AdvisorCityPlanning::Shutdown()
{
	if (mC0)
	{
		mC0 = false;
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget *>(this), 0xEA394B74);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget *>(this), 0xCB3BE815);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget *>(this), 0xEB3BE415);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget *>(this), 0x2B3BE44A);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget *>(this), 0x6B3BE6D8);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget *>(this), 0x0B3BE81A);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget *>(this), 0x8A394DC4);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget *>(this), 0x4A490D33);
	}
	return cSC4AdvisorBase::Shutdown();
}


#pragma code_seg(".text$00411C80")
bool cSC4AdvisorCityPlanning::Write(cIGZOStream &out)
{
	out.SetUint16(3);
	if (cSC4Advisor::Write(out))
	{
		out.SetSint32(mC4);
		out.SetSint32(mC8);
		out.SetSint32(mCC);
		out.SetSint32((int32_t)mD0.size());
		for (sRbNode *n = ((sRbMap *)&mD0)->head->left; n != ((sRbMap *)&mD0)->head;)
		{
			out.SetSint32(n->key);
			out.SetSint32(n->value);
			n = RbInc(n);
		}
	}
	return !out.GetError();
}

#pragma code_seg(".text$004123E0")
bool cSC4AdvisorCityPlanning::Read(cIGZIStream &in)
{
	uint16_t version;
	in.GetUint16(version);
	if (cSC4Advisor::Read(in))
	{
		in.GetSint32(mC4);
		in.GetSint32(mC8);
		in.GetSint32(mCC);
		if (version > 2)
		{
			mD0.clear();
			int32_t n;
			in.GetSint32(n);
			while (n != 0)
			{
				--n;
				int32_t k = 0, v = 0;
				in.GetSint32(k);
				in.GetSint32(v);
				mD0.insert(std::pair<const int32_t, int32_t>(k, v));
			}
		}
	}
	return !in.GetError();
}


#pragma code_seg(".text$00411F10")
int32_t cSC4AdvisorCityPlanning::GetLandmarkCount(int32_t key)
{
	std::map<int32_t, int32_t>::iterator it = mD0.find(key);
if (it != mD0.end())		return it->second;	return 0;
}

#pragma code_seg(".text$00411F50")
bool cSC4AdvisorCityPlanning::HasLandmark(int32_t key)
{
	std::map<int32_t, int32_t>::iterator it = mD0.find(key);
	bool r = it != mD0.end();
	return r;
}

#pragma code_seg()
