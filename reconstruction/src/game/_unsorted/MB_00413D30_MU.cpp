// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice_00413D30 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice_00413D30 interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice_00413D30, +4 cRZUnknown (vtable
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
#include "cIGZMessageTarget.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)
struct sTextKey_00413D30
{
	int32_t a, b, c;
	sTextKey_00413D30() : a(0), b(0), c(0) {}
};

class cTextRefBase_00413D30 : public cRZString
{
public:
	cTextRefBase_00413D30();                  // 0x00603000 (vtable 0xA85478)
	cTextRefBase_00413D30(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	void GetKey_00413D30(sTextKey_00413D30 *key) const;   // 0x00602F70
	int32_t keyA, keyB, keyC;
};
// (vtable 0xA812F8; the constructor at 0x00417A30 takes a char*)
class cTextRef_00413D30 : public cTextRefBase_00413D30
{
public:
	cTextRef_00413D30() {}
	cTextRef_00413D30(const char *s);     // 0x00417A30
	virtual cIGZString &operator=(const cIGZString &other) { return cRZString::operator=(other); }
};

class cISC4AdviceSubject_00413D30;
// interface cISC4Advice_00413D30 (0x8A09F5F5), method order as in the vtable at 0x00A808B8
class cISC4Advice_00413D30 : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual bool Clone_00413D30(cISC4Advice_00413D30 **out) = 0;
	virtual int32_t GetMood_00413D30() = 0;
	virtual int32_t GetPriority_00413D30() = 0;
	virtual bool GetTrigger_00413D30() = 0;
	virtual cIGZString *GetTriggerString_00413D30() = 0;
	virtual int32_t GetGUID_00413D30() = 0;
	virtual int32_t GetAdvisorID_00413D30() = 0;
	virtual int32_t SetAdvisorID_00413D30(int32_t id) = 0;
	virtual int32_t GetSessionID_00413D30() = 0;
	virtual bool SetFlags_00413D30(int32_t flags, bool on) = 0;
	virtual bool CheckFlags_00413D30(int32_t flags) = 0;
	virtual int32_t GetFrequencyInDays_00413D30() = 0;
	virtual int32_t GetTimeOutInDays_00413D30() = 0;
	virtual cIGZString *GetTextTitle_00413D30() = 0;
	virtual int32_t GetTextTitleGUID_00413D30() = 0;
	virtual cIGZString *GetTextMessage_00413D30() = 0;
	virtual int32_t GetTextMessageGUID_00413D30() = 0;
	virtual bool DoLink_00413D30(const cIGZString &name) = 0;
	virtual void NotifyGlobalEffectTriggerChanged_00413D30() = 0;
	virtual bool SetEventSubject_00413D30(cISC4AdviceSubject_00413D30 *subject) = 0;
	virtual cISC4AdviceSubject_00413D30 *GetEventSubject_00413D30() = 0;
	virtual int32_t GetEventID_00413D30() = 0;
	virtual int32_t GetCommandID_00413D30() = 0;
	virtual bool UpdateText_00413D30() = 0;
};

// ---- cSC4Advisor_00413D30 (Mac: cSC4Advisor_00413D30, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase_00413D30 (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor_00413D30 (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget (0xA81184), members from +0x14.
#include <map>
#include <list>

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)
template <class T> class cAdvRef_00413D30
{
public:
	cAdvRef_00413D30() : p(0) {}
	cAdvRef_00413D30(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cAdvRef_00413D30(const cAdvRef_00413D30 &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cAdvRef_00413D30()
	{
		if (p)
			p->Release();
	}
	cAdvRef_00413D30 &operator=(const cAdvRef_00413D30 &o)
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

class cGZMessage;

class cISC4Advisor_00413D30 : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual int32_t GetID() const = 0;
	virtual cTextRef_00413D30 *GetName_00413D30() const = 0;
	virtual void SetName_00413D30(const cIGZString &name) = 0;
	virtual cTextRef_00413D30 *GetPersonalName_00413D30() const = 0;
	virtual void SetPersonalName_00413D30(const cIGZString &name) = 0;
	virtual void *GetCurrentAdvices_00413D30() const = 0;
	virtual void *GetCurrentAdvices_00413D30() = 0;
	virtual cISC4Advice_00413D30 *GetAdviceByGUID_00413D30(int32_t guid) = 0;
	virtual cISC4Advice_00413D30 *GetAdviceBySessionID_00413D30(int32_t sessionID) const = 0;
	virtual bool Simulate_00413D30(int32_t mode) = 0;
	virtual int32_t GetHeadAnimCount_00413D30(bool gender) = 0;
	virtual bool SetHeadAnim_00413D30(bool gender, int32_t anim) = 0;
	virtual int32_t GetHeadAnimID_00413D30(int32_t index) = 0;
	virtual bool PushEvent_00413D30(int32_t guid, cIGZUnknown *subject) = 0;
	virtual bool CommandWouldTrigger_00413D30(uint32_t commandID) = 0;
	virtual bool RetireAdvice_00413D30(cISC4Advice_00413D30 *advice) = 0;

	bool InitBase_00413D30(int32_t id);               // 0x00410100 (non-virtual alias of cSC4Advisor_00413D30::Init, for calls)
	bool ShutdownBase_00413D30();                     // 0x0040ED30 (non-virtual alias of cSC4Advisor_00413D30::Shutdown, for calls)
};

// the entries of the current-advice list (16 bytes)
struct sAdviceEntry_00413D30
{
	cAdvRef_00413D30<cISC4Advice_00413D30> advice;
	int32_t f4, f8, fc;
};

struct cAdviceLess_00413D30
{
	bool operator()(const cAdvRef_00413D30<cISC4Advice_00413D30> &a, const cAdvRef_00413D30<cISC4Advice_00413D30> &b) const;   // 0x0040D990
};

class cSC4Advisor_00413D30 : public cRZUnknown, public cISC4Advisor_00413D30, public cIGZSerializable, public cIGZMessageTarget
{
public:
	cSC4Advisor_00413D30();                           // 0x0040FEA0
	virtual ~cSC4Advisor_00413D30();                  // 0x0040F250

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual int32_t GetID() const;
	virtual cTextRef_00413D30 *GetName_00413D30() const;
	virtual void SetName_00413D30(const cIGZString &name);
	virtual cTextRef_00413D30 *GetPersonalName_00413D30() const;
	virtual void SetPersonalName_00413D30(const cIGZString &name);
	virtual void *GetCurrentAdvices_00413D30() const;
	virtual void *GetCurrentAdvices_00413D30();
	virtual cISC4Advice_00413D30 *GetAdviceByGUID_00413D30(int32_t guid);
	virtual cISC4Advice_00413D30 *GetAdviceBySessionID_00413D30(int32_t sessionID) const;
	virtual bool Simulate_00413D30(int32_t mode);
	virtual int32_t GetHeadAnimCount_00413D30(bool gender);
	virtual bool SetHeadAnim_00413D30(bool gender, int32_t anim);
	virtual int32_t GetHeadAnimID_00413D30(int32_t index);
	virtual bool PushEvent_00413D30(int32_t guid, cIGZUnknown *subject);
	virtual bool CommandWouldTrigger_00413D30(uint32_t commandID);
	virtual bool RetireAdvice_00413D30(cISC4Advice_00413D30 *advice);

	virtual bool Write(cIGZOStream &out);
	virtual bool Read(cIGZIStream &in);
	virtual uint32_t GetGZCLSID();

	virtual bool DoMessage(cGZMessage *msg);

	virtual void simulate_day_00413D30();             // Mac names
	virtual void simulate_day_events_00413D30();
	virtual void simulate_month_00413D30();

	void PostAdvisorMessage_00413D30(uint32_t a, uint32_t b);   // 0x0040D910 (inferred name)
	void OnAdviceActivation_00413D30(sAdviceEntry_00413D30 *entry);     // 0x0040DF20 (Mac: on_advice_activation)
	void OnAdviceDeactivation_00413D30(sAdviceEntry_00413D30 *entry);   // 0x0040DF90 (Mac: on_advice_deactivation)
	void SimulateDayBase_00413D30();                  // 0x0040F460 (non-virtual alias of simulate_day_00413D30, for calls)

protected:
	int32_t m14;                              // +0x14
	cTextRef_00413D30 mName;                           // +0x18
	cTextRef_00413D30 mPersonalName;                   // +0x38
	int32_t m58, mDay, mID, mCursor, m68;     // +0x58 .. +0x68 (+0x5C = current day, +0x60 = id)
	std::map<uint32_t, int32_t> m6c;          // +0x6C
	std::map<cAdvRef_00413D30<cISC4Advice_00413D30>, int32_t, cAdviceLess_00413D30> mPending;   // +0x78
	std::vector<sAdviceEntry_00413D30> mAdvices;       // +0x84
	int32_t mHeadIndex;                       // +0x90
	bool mHeadGender;                         // +0x94
	std::vector<int32_t> mHeads0;             // +0x98
	std::vector<int32_t> mHeads1;             // +0xA4
	std::list<std::pair<int32_t, cAdvRef_00413D30<cIGZUnknown> > > mB0;   // +0xB0
	bool mB4;                                 // +0xB4
};

// the derived advisor class (Mac name: cSC4AdvisorBase_00413D30; vtable 0xA812CC)
class cSC4AdvisorBase_00413D30 : public cSC4Advisor_00413D30
{
public:
	cSC4AdvisorBase_00413D30();                       // 0x0040FFF0
	virtual ~cSC4AdvisorBase_00413D30();              // 0x0040FCC0

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool DoMessage(cGZMessage *msg);
	virtual void simulate_day_00413D30();
	virtual void simulate_month_00413D30();
	virtual void update_variables_00413D30();

protected:
	bool mB8;                                 // +0xB8
	bool mB9;                                 // +0xB9
	int32_t mBC;                              // +0xBC
};

// raw red-black tree node/header (STLport _Rb_tree layout), for iteration the original inlined
struct sRbNode_00413D30
{
	char color;
	sRbNode_00413D30 *parent, *left, *right;
	int32_t key, value;
};
inline sRbNode_00413D30 *RbInc_00413D30(sRbNode_00413D30 *x)
{
	if (x->right != 0)
	{
		x = x->right;
		while (x->left != 0)
			x = x->left;
	}
	else
	{
		sRbNode_00413D30 *y = x->parent;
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
template <class T> class cAdvKeyRef_00413D30
{
public:
	cAdvKeyRef_00413D30(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	~cAdvKeyRef_00413D30()
	{
		if (p)
			p->Release();
	}
	T *const p;
};
inline const cAdvRef_00413D30<cISC4Advice_00413D30> &AdvKey_00413D30(const cAdvKeyRef_00413D30<cISC4Advice_00413D30> &k)
{
	return *(const cAdvRef_00413D30<cISC4Advice_00413D30> *)&k;
}

// ---- cSC4AdvisorHQ_00413D30 (vtable 0xA81FDC); member +0xC0 (bool)
class cSC4AdvisorHQ_00413D30 : public cSC4AdvisorBase_00413D30
{
public:
	cSC4AdvisorHQ_00413D30() : mC0_00413D30(false) {}            // inline in the factory (0x00413D40)
	virtual ~cSC4AdvisorHQ_00413D30() {}                // scalar deleting destructor at 0x00413D90

	virtual bool Init(int32_t id);             // 0x00415A00
	virtual bool Shutdown();                   // 0x00413EE0
	virtual uint32_t GetGZCLSID();             // 0x00413D30
	virtual bool DoMessage(cGZMessage *msg); // 0x00415960
	virtual void update_variables_00413D30();           // 0x00415480
	void update_occupant_variables_00413D30();          // 0x00414290
protected:
	bool mC0_00413D30;                                  // +0xC0
};

#pragma code_seg(".text$00413D30")
uint32_t cSC4AdvisorHQ_00413D30::GetGZCLSID()
{
	return 0x6A5F8755;
}





#pragma code_seg()
