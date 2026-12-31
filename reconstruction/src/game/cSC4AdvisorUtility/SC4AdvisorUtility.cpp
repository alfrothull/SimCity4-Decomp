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

// raw red-black tree node/header (STLport _Rb_tree layout), for iteration the original inlined
struct sRbNode
{
	char color;
	sRbNode *parent, *left, *right;
	int32_t key, value;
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
class cSimSubC : public cIGZUnknown
{
public:
	virtual void T03() = 0;
	virtual void T04() = 0;
	virtual void T05() = 0;
	virtual void T06() = 0;
	virtual void T07() = 0;
	virtual void T08() = 0;
	virtual void T09() = 0;
	virtual void T10() = 0;
	virtual void T11() = 0;
	virtual void T12() = 0;
	virtual void T13() = 0;
	virtual void T14() = 0;
	virtual void T15() = 0;
	virtual void T16() = 0;
	virtual void T17() = 0;
	virtual void T18() = 0;
	virtual void T19() = 0;
	virtual void T20() = 0;
	virtual void T21() = 0;
	virtual void T22() = 0;
	virtual void T23() = 0;
	virtual void T24() = 0;
	virtual void T25() = 0;
	virtual void T26() = 0;
	virtual void T27() = 0;
	virtual void T28() = 0;
	virtual void T29() = 0;
	virtual void T30() = 0;
	virtual void T31() = 0;
	virtual void T32() = 0;
	virtual void T33() = 0;
	virtual void T34() = 0;
	virtual void T35() = 0;
	virtual void T36() = 0;
	virtual void T37() = 0;
	virtual void M38(int32_t v) = 0;   // +0x98
};
class cSvcB43C94 : public cIGZUnknown
{
public:
	virtual void U03() = 0;
	virtual void U04() = 0;
	virtual void U05() = 0;
	virtual void U06() = 0;
	virtual void U07() = 0;
	virtual void U08() = 0;
	virtual void U09() = 0;
	virtual void U10() = 0;
	virtual void U11() = 0;
	virtual void U12() = 0;
	virtual void U13() = 0;
	virtual void U14() = 0;
	virtual void U15() = 0;
	virtual void U16() = 0;
	virtual void U17() = 0;
	virtual void U18() = 0;
	virtual void U19() = 0;
	virtual void U20() = 0;
	virtual void U21() = 0;
	virtual void U22() = 0;
	virtual void U23() = 0;
	virtual void U24() = 0;
	virtual void U25() = 0;
	virtual void U26() = 0;
	virtual void U27() = 0;
	virtual void U28() = 0;
	virtual void U29() = 0;
	virtual void U30() = 0;
	virtual void U31() = 0;
	virtual void U32() = 0;
	virtual void U33() = 0;
	virtual void U34() = 0;
	virtual void U35() = 0;
	virtual cSimSubC *M36() = 0;   // +0x90
};
extern cSvcB43C94 *gSvcB43C94;   // 0x00B43C94
class cSvcB43CDC : public cIGZUnknown
{
public:
	virtual void V03() = 0;
	virtual void V04() = 0;
	virtual void V05() = 0;
	virtual void V06() = 0;
	virtual void M07(void (__cdecl *fn)(), void *arg) = 0;   // +0x1C
};
extern cSvcB43CDC *gSvcB43CDC;   // 0x00B43CDC
void __cdecl UtilNDCallback();   // 0x00421880
class cSimMgrS2 : public cIGZUnknown
{
public:
	virtual void W03() = 0;
	virtual void W04() = 0;
	virtual void W05() = 0;
	virtual void W06() = 0;
	virtual void W07() = 0;
	virtual void W08() = 0;
	virtual void W09() = 0;
	virtual void W10() = 0;
	virtual void W11() = 0;
	virtual void W12() = 0;
	virtual void W13() = 0;
	virtual void W14() = 0;
	virtual void W15() = 0;
	virtual void W16() = 0;
	virtual void W17() = 0;
	virtual void W18() = 0;
	virtual void W19() = 0;
	virtual void W20() = 0;
	virtual void W21() = 0;
	virtual void W22() = 0;
	virtual void W23() = 0;
	virtual void W24() = 0;
	virtual void W25() = 0;
	virtual void W26() = 0;
	virtual void W27() = 0;
	virtual void W28() = 0;
	virtual void W29() = 0;
	virtual void W30() = 0;
	virtual void W31() = 0;
	virtual void W32() = 0;
	virtual void W33() = 0;
	virtual void W34() = 0;
	virtual void W35() = 0;
	virtual void W36() = 0;
	virtual void W37() = 0;
	virtual void W38() = 0;
	virtual void W39() = 0;
	virtual void W40() = 0;
	virtual void W41() = 0;
	virtual void W42() = 0;
	virtual void W43() = 0;
	virtual void W44() = 0;
	virtual void W45() = 0;
	virtual void W46() = 0;
	virtual void W47() = 0;
	virtual void W48() = 0;
	virtual void W49() = 0;
	virtual void W50() = 0;
	virtual void W51() = 0;
	virtual void W52() = 0;
	virtual void W53() = 0;
	virtual void W54() = 0;
	virtual void W55() = 0;
	virtual void W56() = 0;
	virtual void W57() = 0;
	virtual void W58() = 0;
	virtual void W59() = 0;
	virtual void W60() = 0;
	virtual void W61() = 0;
	virtual void W62() = 0;
	virtual void W63() = 0;
	virtual void W64() = 0;
	virtual void W65() = 0;
	virtual void W66() = 0;
	virtual void W67() = 0;
	virtual void W68() = 0;
	virtual void W69() = 0;
	virtual void W70() = 0;
	virtual void W71() = 0;
	virtual void W72() = 0;
	virtual void W73() = 0;
	virtual void W74() = 0;
	virtual void W75() = 0;
	virtual void W76() = 0;
	virtual void W77() = 0;
	virtual void W78() = 0;
	virtual void W79() = 0;
	virtual void W80() = 0;
	virtual void *M81(int32_t v) = 0;   // +0x144
};
extern cSimMgrS2 *gSimMgrS2;   // 0x00B43CEC

// ---- cSC4AdvisorUtility (vtable 0xA83B8C); member +0xC0 (bool)
class cSC4AdvisorUtility : public cSC4AdvisorBase
{
public:
	cSC4AdvisorUtility() : mC0(false) {}       // inline in the factory (0x00420DD0)
	virtual ~cSC4AdvisorUtility() {}           // scalar deleting destructor at 0x00420E20

	virtual bool Init(int32_t id);             // 0x004229C0
	virtual bool Shutdown();                   // 0x00422AA0
	virtual uint32_t GetGZCLSID();             // 0x00420D30
	virtual bool DoMessage(cIGZMessage2 *msg); // 0x00422770
	virtual void simulate_day_events();        // 0x00422B40
	virtual void update_variables();           // 0x004220A0

protected:
	bool mC0;                                  // +0xC0
};

#pragma code_seg(".text$00420D30")
uint32_t cSC4AdvisorUtility::GetGZCLSID()
{
	return 0xCA2C2A2F;
}

#pragma code_seg(".text$00420DD0")
cISC4Advisor *CreateAdvisorUtility()
{
	return new cSC4AdvisorUtility;
}


#pragma code_seg(".text$004229C0")
bool cSC4AdvisorUtility::Init(int32_t id)
{
	if (cSC4AdvisorBase::Init(id))
	{
		mB8 = true;
		if (!mC0)
		{
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget *>(this), 0xEA418D8F);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget *>(this), 0xCA358F85);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget *>(this), 0xCA358F9C);
			gSvcB43C94->M36()->M38((int32_t)GetPersonalName());
			cSimMgrS2 *sm = gSimMgrS2;
			cSvcB43CDC *ev = gSvcB43CDC;
			ev->M07(UtilNDCallback, sm->M81(1));
			mC0 = true;
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$00422AA0")
bool cSC4AdvisorUtility::Shutdown()
{
	if (mC0)
	{
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget *>(this), 0xEA418D8F);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget *>(this), 0xCA358F85);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget *>(this), 0xCA358F9C);
		cSimMgrS2 *sm = gSimMgrS2;
		cSvcB43CDC *ev = gSvcB43CDC;
		ev->M07(UtilNDCallback, sm->M81(0));
		mC0 = false;
	}
	return cSC4AdvisorBase::Shutdown();
}

#pragma code_seg()
