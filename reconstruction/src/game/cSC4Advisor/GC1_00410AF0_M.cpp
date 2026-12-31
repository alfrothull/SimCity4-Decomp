//@@block 00410AF0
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
#include "cIGZMessageTarget.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"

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

class cGZMessage;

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

	virtual bool DoMessage(cGZMessage *msg);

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
	std::multimap<int32_t, int32_t> m6c;          // +0x6C
	std::map<cAdvRef<cISC4Advice>, int32_t, cAdviceLess> mPending;   // +0x78
	std::vector<sAdviceEntry> mAdvices;       // +0x84
	int32_t mHeadIndex;                       // +0x90
	bool mHeadGender;                         // +0x94
	std::vector<int32_t> mHeads0;             // +0x98
	std::vector<int32_t> mHeads1;             // +0xA4
	std::list<std::pair<int32_t, cAdvRef<cIGZUnknown> > > mB0;   // +0xB0
	bool mB4;                                 // +0xB4
};

void __cdecl ReadObjectRef(cIGZIStream *in, uint32_t iid, void *outPtr, int flags);   // 0x005D9730
// Table reader (no Mac name; names inferred): +0 Lua stack top, +4 stack index, +8 Lua wrapper,
// +0xC valid flag, +0x10 a cRZString holding the last string read.

#pragma code_seg(".text$00410AF0")
bool cSC4Advisor::Read(cIGZIStream &in)
{
    uint16_t version;
    int8_t cur;
    in.GetUint16(version);
    if (version != 3)
    {
        return false;
    }
    in.GetSint32(m14);
    in.GetGZStr(mName);
    in.GetGZStr(mPersonalName);
    in.GetSint32(m58);
    in.GetSint32(mDay);
    in.GetSint32(mID);
    in.GetSint32(mCursor);
    sAdviceEntry e;
    int32_t n;
    in.GetSint32(n);
    while (n--)
    {
        int32_t index = (int32_t)mAdvices.size();
        ReadObjectRef(&in, 0x8A09F5F5, e.advice.AsPPVoid(), 0);
        in.GetSint32(e.f8);
        in.GetSint32(e.fc);
        in.GetSint32(e.f4);
        mAdvices.push_back(e);
        in.GetSint8(cur);
        if (cur)
        {
            mPending[e.advice] = index;
        }
        int32_t evt;
        in.GetSint32(evt);
        if (evt)
        {
            m6c.insert(std::pair<const int32_t, int32_t>(evt, index));
        }
    }
    int32_t n2;
    in.GetSint32(n2);
    while (n2--)
    {
        int32_t first;
        in.GetSint32(first);
        cAdvRef<cIGZUnknown> subject;
        ReadObjectRef(&in, 0x6A26D050, subject.AsPPVoid(), 0);
        mB0.push_back(std::pair<int32_t, cAdvRef<cIGZUnknown> >(first, subject));
    }
    return !in.GetError();
}
#pragma code_seg()
