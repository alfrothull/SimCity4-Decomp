//@@block 00407C50
// near misses of w22_advice.cpp: Clone (0x407C50, register allocation of the zero constant), Read (0x4082F0, loop registers), constructor (0x4085D0, interleaving of the inlined cRZString member constructors)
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
#include "cIGZCOM.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cISC4Advice.h"

cIGZCOM *GZCOM();

// event subject (location/object) of an advice; only the used slots
class cISC4AdviceSubject : public cIGZUnknown
{
public:
	virtual bool Slot3() = 0;
	virtual bool Slot4() = 0;
	virtual bool Slot5() = 0;
	virtual bool Slot6() = 0;
	virtual bool Slot7() = 0;
	virtual bool Slot8() = 0;
	virtual bool Slot9() = 0;
	virtual bool Slot10() = 0;
	virtual bool Slot11() = 0;
	virtual bool Slot12() = 0;
	virtual bool Clone(cISC4AdviceSubject **out) = 0;   // +0x34
};

// gAdviceCounter: 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)
struct sTextKey
{
	int32_t a, b, c;
	sTextKey() : a(0), b(0), c(0) {}
};

class cTextRef : public cRZString
{
public:
	cTextRef(const char *s);     // 0x00417A30
	cTextRef(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	bool GetKey(sTextKey *key) const;   // 0x00602F70
	int32_t keyA, keyB, keyC;
};

// interface cISC4Advice (0x8A09F5F5), method order as in the vtable at 0x00A808B8
class cSC4Advice : public cISC4Advice, public cRZUnknown, public cIGZSerializable
{
public:
	cSC4Advice();                    // 0x004085D0
	virtual ~cSC4Advice();           // 0x00408750

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool Clone(cISC4Advice **out);
	virtual int32_t GetMood();
	virtual int32_t GetPriority();
	virtual bool GetTrigger();
	virtual char *GetTriggerString();
	virtual uint32_t GetGUID();
	virtual int32_t GetAdvisorID();
	virtual void SetAdvisorID(int32_t id);
	virtual int32_t GetSessionID();
	virtual bool SetFlags(int32_t flags, bool on);
	virtual bool CheckFlags(int32_t flags);
	virtual int32_t GetFrequencyInDays();
	virtual int32_t GetTimeOutInDays();
	virtual char *GetTextTitle();
	virtual int32_t GetTextTitleGUID();
	virtual char *GetTextMessage();
	virtual int32_t GetTextMessageGUID();
	virtual bool DoLink(const cIGZString &name);
	virtual void *NotifyGlobalEffectTriggerChanged();
	virtual bool SetEventSubject(cISC4AdviceSubject *subject);
	virtual cISC4AdviceSubject *GetEventSubject();
	virtual int32_t GetEventID();
	virtual int32_t GetCommandID();
	virtual bool UpdateText();
	virtual bool IsCurrent();
	virtual bool refresh_text();

	virtual bool Write(cIGZOStream &out);
	virtual bool Read(cIGZIStream &in);
	virtual uint32_t GetGZCLSID();

	bool get_raw_trigger();          // 0x00408800

protected:
	std::vector<int> m10;
	cRZString m1c;
	cTextRef mTitle;                 // +0x30
	cTextRef mMessage;               // +0x50
	int32_t mFlags;                  // +0x70
	int32_t mAdvisorID;              // +0x74
	int32_t mPriority;               // +0x78
	int32_t mFrequency;              // +0x7C
	int32_t mTimeOut;                // +0x80
	int32_t mMood;                   // +0x84
	int32_t m88;
	int32_t mGUID;                   // +0x8C
	cRZString mTrigger;              // +0x90
	bool mA4;
	int32_t mEventID;                // +0xA8
	cRZAutoRefCount<cISC4AdviceSubject> mSubject;   // +0xAC
	int32_t mSessionID;              // +0xB0
	int32_t mCommandID;              // +0xB4
	int32_t mLuaRef;                 // +0xB8
	std::list<int> mEffects;         // +0xBC
};

#pragma code_seg(".text$00407C50")
bool cSC4Advice::Clone(cISC4Advice **out)
{
    if (m88 && out)
    {
        *out = 0;
        cRZAutoRefCount<cISC4Advice> copy;
        cIGZCOM *com = GZCOM();
        void ** a_2 = copy.AsPPVoid();
        com->GetClassObject(static_cast<cIGZSerializable *>(this)->GetGZCLSID(), 0x8A09F5F5, a_2);
        if (copy)
        {
            if (copy->Init(m88))
            {
                copy->SetAdvisorID(GetAdvisorID());
                cISC4AdviceSubject *subject = GetEventSubject();
                cRZAutoRefCount<cIGZUnknown> clone;
                if (!subject || subject->Clone((cISC4AdviceSubject **)clone.AsPPVoid()))
                {
                    copy->SetEventSubject((cISC4AdviceSubject *)(cIGZUnknown *)clone);
                    *out = copy;
                    copy->AddRef();
                    return true;
                }
            }
        }
    }
    return false;
}
#pragma code_seg()





