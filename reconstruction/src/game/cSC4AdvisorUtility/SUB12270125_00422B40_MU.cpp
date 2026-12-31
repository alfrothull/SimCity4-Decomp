#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZMessageTarget.h"
#include "cIGZSerializable.h"
#include "cISC4AdviceSubject.h"
#include "cISC4NeighborDeal.h"

class cIGZIStream;
class cIGZOStream;

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)
struct sTextKey_00422B40
{
	int32_t a, b, c;
	sTextKey_00422B40() : a(0), b(0), c(0) {}
};

class cTextRefBase_00422B40 : public cRZString
{
public:
	cTextRefBase_00422B40();                  // 0x00603000 (vtable 0xA85478)
	cTextRefBase_00422B40(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	void GetKey_00422B40(sTextKey_00422B40 *key) const;   // 0x00602F70
	int32_t keyA, keyB, keyC;
};
// (vtable 0xA812F8; the constructor at 0x00417A30 takes a char*)
class cTextRef_00422B40 : public cTextRefBase_00422B40
{
public:
	cTextRef_00422B40() {}
	cTextRef_00422B40(const char *s);     // 0x00417A30
	virtual cIGZString &operator=(const cIGZString &other) { return cRZString::operator=(other); }
};

// what an advice event is about
// interface cISC4Advice_00422B40 (0x8A09F5F5), method order as in the vtable at 0x00A808B8
class cISC4Advice_00422B40 : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual bool Clone(cISC4Advice_00422B40 **out) = 0;
	virtual int32_t GetMood_00422B40() = 0;
	virtual int32_t GetPriority_00422B40() = 0;
	virtual bool GetTrigger() = 0;
	virtual cIGZString *GetTriggerString_00422B40() = 0;
	virtual int32_t GetGUID_00422B40() = 0;
	virtual int32_t GetAdvisorID_00422B40() = 0;
	virtual int32_t SetAdvisorID_00422B40(int32_t id) = 0;
	virtual int32_t GetSessionID_00422B40() = 0;
	virtual bool SetFlags(int32_t flags, bool on) = 0;
	virtual bool CheckFlags(int32_t flags) = 0;
	virtual int32_t GetFrequencyInDays_00422B40() = 0;
	virtual int32_t GetTimeOutInDays_00422B40() = 0;
	virtual cIGZString *GetTextTitle_00422B40() = 0;
	virtual int32_t GetTextTitleGUID_00422B40() = 0;
	virtual cIGZString *GetTextMessage_00422B40() = 0;
	virtual int32_t GetTextMessageGUID_00422B40() = 0;
	virtual bool DoLink_00422B40(const cIGZString &name) = 0;
	virtual void NotifyGlobalEffectTriggerChanged_00422B40() = 0;
	virtual bool SetEventSubject(cISC4AdviceSubject *subject) = 0;
	virtual cISC4AdviceSubject *GetEventSubject() = 0;
	virtual int32_t GetEventID() = 0;
	virtual int32_t GetCommandID_00422B40() = 0;
	virtual bool UpdateText_00422B40() = 0;
};

// interface 0xEA3848BA of cSC4AdviceNeghborDeal
class cISC4AdviceNeighborDeal_00422B40 : public cISC4Advice_00422B40
{
public:
	virtual void vfn_0x74_00422B40() = 0;
	virtual void vfn_0x78_00422B40() = 0;
	virtual int32_t GetNDType() = 0;                      // +0x7C
};

// ---- cSC4Advisor_00422B40 (Mac: cSC4Advisor_00422B40, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase_00422B40 (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor_00422B40 (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget (0xA81184), members from +0x14.
#include <map>
#include <set>
#include <list>

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)
template <class T> class cAdvRef_00422B40
{
public:
	cAdvRef_00422B40() : p(0) {}
	cAdvRef_00422B40(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cAdvRef_00422B40(const cAdvRef_00422B40 &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cAdvRef_00422B40()
	{
		if (p)
			p->Release();
	}
	cAdvRef_00422B40 &operator=(const cAdvRef_00422B40 &o)
	{
		if (&o != this)
		{
			T *q = o.p;
			if (q != p)
			{
				T *old = p;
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

class cISC4AdvisorSubjectI_00422B40;
class cISC4Advisor_00422B40 : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual int32_t GetID() const = 0;
	virtual cTextRef_00422B40 *GetName_00422B40() const = 0;
	virtual void SetName_00422B40(const cIGZString &name) = 0;
	virtual cTextRef_00422B40 *GetPersonalName_00422B40() const = 0;
	virtual void SetPersonalName_00422B40(const cIGZString &name) = 0;
	virtual void *GetCurrentAdvices_00422B40() const = 0;
	virtual void *GetCurrentAdvices_00422B40() = 0;
	virtual cISC4Advice_00422B40 *GetAdviceByGUID_00422B40(int32_t guid) = 0;
	virtual cISC4Advice_00422B40 *GetAdviceBySessionID_00422B40(int32_t sessionID) const = 0;
	virtual bool Simulate_00422B40(int32_t mode) = 0;
	virtual int32_t GetHeadAnimCount_00422B40(bool gender) = 0;
	virtual bool SetHeadAnim_00422B40(bool gender, int32_t anim) = 0;
	virtual int32_t GetHeadAnimID_00422B40(int32_t index) = 0;
	virtual bool PushEvent_00422B40(int32_t guid, cIGZUnknown *subject) = 0;
	virtual bool CommandWouldTrigger_00422B40(uint32_t commandID) = 0;
	virtual bool RetireAdvice_00422B40(cISC4Advice_00422B40 *advice) = 0;

	bool InitBase_00422B40(int32_t id);               // 0x00410100 (non-virtual alias of cSC4Advisor_00422B40::Init, for calls)
	bool ShutdownBase_00422B40();                     // 0x0040ED30 (non-virtual alias of cSC4Advisor_00422B40::Shutdown, for calls)
};

// the entries of the current-advice list (16 bytes)
struct sAdviceEntry_00422B40
{
	cAdvRef_00422B40<cISC4Advice_00422B40> advice;
	int32_t f4, f8, fc;
};

class cISC4AdviceSubjectX_00422B40;

struct cAdviceLess_00422B40
{
	bool operator()(const cAdvRef_00422B40<cISC4Advice_00422B40> &a, const cAdvRef_00422B40<cISC4Advice_00422B40> &b) const;   // 0x0040D990
};

class cSC4Advisor_00422B40 : public cRZUnknown, public cISC4Advisor_00422B40, public cIGZSerializable, public cIGZMessageTarget
{
public:
	cSC4Advisor_00422B40();                           // 0x0040FEA0
	virtual ~cSC4Advisor_00422B40();                  // 0x0040F250

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual int32_t GetID() const;
	virtual cTextRef_00422B40 *GetName_00422B40() const;
	virtual void SetName_00422B40(const cIGZString &name);
	virtual cTextRef_00422B40 *GetPersonalName_00422B40() const;
	virtual void SetPersonalName_00422B40(const cIGZString &name);
	virtual void *GetCurrentAdvices_00422B40() const;
	virtual void *GetCurrentAdvices_00422B40();
	virtual cISC4Advice_00422B40 *GetAdviceByGUID_00422B40(int32_t guid);
	virtual cISC4Advice_00422B40 *GetAdviceBySessionID_00422B40(int32_t sessionID) const;
	virtual bool Simulate_00422B40(int32_t mode);
	virtual int32_t GetHeadAnimCount_00422B40(bool gender);
	virtual bool SetHeadAnim_00422B40(bool gender, int32_t anim);
	virtual int32_t GetHeadAnimID_00422B40(int32_t index);
	virtual bool PushEvent_00422B40(int32_t guid, cIGZUnknown *subject);
	virtual bool CommandWouldTrigger_00422B40(uint32_t commandID);
	virtual bool RetireAdvice_00422B40(cISC4Advice_00422B40 *advice);

	virtual bool Write(cIGZOStream &out);
	virtual bool Read(cIGZIStream &in);
	virtual uint32_t GetGZCLSID();

	virtual bool DoMessage(cGZMessage *msg);

	virtual void simulate_day_00422B40();             // Mac names
	virtual void simulate_day_events();
	virtual void simulate_month_00422B40();

	void PostAdvisorMessage_00422B40(uint32_t a, uint32_t b);   // 0x0040D910 (inferred name)
	void OnAdviceActivation_00422B40(sAdviceEntry_00422B40 *entry);     // 0x0040DF20 (Mac: on_advice_activation)
	void OnAdviceDeactivation_00422B40(sAdviceEntry_00422B40 *entry);   // 0x0040DF90 (Mac: on_advice_deactivation)
	void SimulateDayBase_00422B40();                  // 0x0040F460 (non-virtual alias of simulate_day_00422B40, for calls)

protected:
	int32_t m14;                              // +0x14
	cTextRef_00422B40 mName;                           // +0x18
	cTextRef_00422B40 mPersonalName;                   // +0x38
	int32_t m58, mDay, mID, mCursor, m68;     // +0x58 .. +0x68 (+0x5C = current day, +0x60 = id)
	std::multimap<int32_t, int32_t> m6c;      // event -> index in mAdvices, +0x6C
	std::map<cAdvRef_00422B40<cISC4Advice_00422B40>, int32_t, cAdviceLess_00422B40> mPending;   // +0x78
	std::vector<sAdviceEntry_00422B40> mAdvices;       // +0x84
	int32_t mHeadIndex;                       // +0x90
	bool mHeadGender;                         // +0x94
	std::vector<int32_t> mHeads0;             // +0x98
	std::vector<int32_t> mHeads1;             // +0xA4
	std::list<std::pair<int32_t, cAdvRef_00422B40<cIGZUnknown> > > mB0;   // +0xB0
	bool mB4;                                 // +0xB4
};

// the derived advisor class (Mac name: cSC4AdvisorBase_00422B40; vtable 0xA812CC)
class cSC4AdvisorBase_00422B40 : public cSC4Advisor_00422B40
{
public:
	cSC4AdvisorBase_00422B40();                       // 0x0040FFF0
	virtual ~cSC4AdvisorBase_00422B40();              // 0x0040FCC0

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool DoMessage(cGZMessage *msg);
	virtual void simulate_day_00422B40();
	virtual void simulate_month_00422B40();
	virtual void update_variables_00422B40();

protected:
	bool mB8;                                 // +0xB8
	bool mB9;                                 // +0xB9
	int32_t mBC;                              // +0xBC
};

class cSC4AdvisorUtility_00422B40 : public cSC4AdvisorBase_00422B40
{
public:
	cSC4AdvisorUtility_00422B40() : mC0_00422B40(false) {}       // inline in the factory (0x00420DD0)
	virtual ~cSC4AdvisorUtility_00422B40() {}           // scalar deleting destructor at 0x00420E20

	virtual bool Init(int32_t id);             // 0x004229C0
	virtual bool Shutdown();                   // 0x00422AA0
	virtual uint32_t GetGZCLSID();             // 0x00420D30
	virtual bool DoMessage(cGZMessage *msg); // 0x00422770
	virtual void simulate_day_events();        // 0x00422B40
	virtual void update_variables_00422B40();           // 0x004220A0

protected:
	bool mC0_00422B40;                                  // +0xC0
};

#pragma code_seg(".text$00422B40")
void cSC4AdvisorUtility_00422B40::simulate_day_events()
{
	int count = (int)mB0.size();
	std::multimap<int32_t, int32_t>::iterator it;
	std::multimap<int32_t, int32_t>::iterator end;
	while (count)
	{
		std::pair<int32_t, cAdvRef_00422B40<cIGZUnknown> > &event = mB0.front();
		bool handled = false;
		bool isDealEvent = event.first == 0x4a383049 || event.first == 0xaa383052 || event.first == 0x3a383059 || event.first == 0x0a383053;
		it = m6c.lower_bound(event.first);
		end = m6c.upper_bound(event.first);
		cISC4AdviceSubject *subject = (cISC4AdviceSubject *)(cIGZUnknown *)event.second;
		cAdvRef_00422B40<cISC4Advice_00422B40> usedAdvice;   // the last advice of this deal type that already shows another deal
		while (it != end)
		{
			int32_t index = (*it).second;
			sAdviceEntry_00422B40 *entry = &mAdvices[index];
			if (!isDealEvent)
			{
				if (!entry->advice->CheckFlags(2))
				{
					entry->fc = m58;
					if (entry->advice->GetTrigger())
					{
						mPending[entry->advice] = index;
						entry->advice->SetEventSubject(subject);
						OnAdviceActivation_00422B40(entry);
					}
				}
				else
				{
					cAdvRef_00422B40<cISC4AdviceSubject> oldSubject_00422B40(entry->advice->GetEventSubject());
					entry->advice->SetFlags(0x10, true);
					entry->advice->SetEventSubject(subject);
					if (!entry->advice->GetTrigger())
						entry->advice->SetEventSubject(oldSubject_00422B40);
				}
			}
			else if (!handled)
			{
				cAdvRef_00422B40<cISC4NeighborDeal> deal;
				cAdvRef_00422B40<cISC4AdviceNeighborDeal_00422B40> dealAdvice;
				entry->advice->QueryInterface(0xea3848ba, dealAdvice.AsPPVoid());
				dealAdvice->GetNDType();   // the original calls this here and drops the result
				if (subject && subject->GetObjectA() && subject->GetObjectA()->QueryInterface(0x0773fef1, deal.AsPPVoid())
					&& deal->GetType() == dealAdvice->GetNDType())
				{
					if (!entry->advice->CheckFlags(2))
					{
						entry->fc = m58;
						if (entry->advice->GetTrigger())
						{
							entry->fc = m58;
							mPending[entry->advice] = index;
							entry->advice->SetEventSubject(subject);
							OnAdviceActivation_00422B40(entry);
						}
						handled = true;
					}
					else
					{
						cISC4AdviceSubject *oldSubject_00422B40 = entry->advice->GetEventSubject();
						if (oldSubject_00422B40 && subject->GetObjectA() == oldSubject_00422B40->GetObjectA())
						{
							entry->advice->SetFlags(0x10, true);
							entry->advice->SetEventSubject(subject);
							handled = true;
						}
						else
						{
							usedAdvice = entry->advice;
						}
					}
				}
			}
			++it;
		}
		// a second deal of the same type gets a copy of the advice
		if (isDealEvent && !handled)
		{
			cAdvRef_00422B40<cISC4Advice_00422B40> newAdvice;
			if (usedAdvice && usedAdvice->Clone(&newAdvice.p))
			{
				cAdvRef_00422B40<cISC4AdviceNeighborDeal_00422B40> newDealAdvice;
				if (newAdvice->GetTrigger())
				{
					if (newAdvice->QueryInterface(0xea3848ba, newDealAdvice.AsPPVoid()))
					{
						mAdvices.push_back(sAdviceEntry_00422B40());
						m6c.insert(std::pair<const int32_t, int32_t>(newAdvice->GetEventID(), mAdvices.size() - 1));
						sAdviceEntry_00422B40 &entry = mAdvices.back();
						entry.advice = newAdvice;
						entry.fc = m58;
						mPending[entry.advice] = mAdvices.size() - 1;
						entry.advice->SetEventSubject(subject);
						OnAdviceActivation_00422B40(&entry);
					}
				}
			}
		}
		mB0.pop_front();
		--count;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
