// near misses of w22_advice.cpp: Clone_004082F0 (0x407C50, register allocation of the zero constant), Read (0x4082F0, loop registers), constructor (0x4085D0, interleaving of the inlined cRZString member constructors)
// cSC4Advice_004082F0 (clsid 0x8A09F5F4, interface cISC4Advice 0x8A09F5F5; Mac: cSC4Advice_004082F0 in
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
#include "cISC4AdviceSubject.h"

void __cdecl ReadSubject_004082F0(cIGZIStream *in, uint32_t iid, void *outPtr, int flags); // 0x005D9730
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)
struct sTextKey_004082F0
{
	int32_t a, b, c;
	sTextKey_004082F0() : a(0), b(0), c(0) {}
};

class cTextRef_004082F0 : public cRZString
{
public:
	cTextRef_004082F0(const char *s);     // 0x00417A30
	cTextRef_004082F0(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	void GetKey_004082F0(sTextKey_004082F0 *key) const;   // 0x00602F70
	int32_t keyA, keyB, keyC;
};

class cSC4Advice_004082F0 : public cISC4Advice, public cRZUnknown, public cIGZSerializable
{
public:
	cSC4Advice_004082F0();                    // 0x004085D0
	virtual ~cSC4Advice_004082F0();           // 0x00408750

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool Clone(cISC4Advice **ppAdvice);
	virtual int32_t GetMood();
	virtual int32_t GetPriority();
	virtual bool GetTrigger();
	virtual char *GetTriggerString();
	virtual uint32_t GetGUID();
	virtual int32_t GetAdvisorID();
	virtual void SetAdvisorID(int32_t dwAdvisorID);
	virtual int32_t GetSessionID();
	virtual bool SetFlags(int32_t dwFlags, bool bStatus);
	virtual bool CheckFlags(int32_t dwFlags);
	virtual int32_t GetFrequencyInDays();
	virtual int32_t GetTimeOutInDays();
	virtual char *GetTextTitle();
	virtual int32_t GetTextTitleGUID();
	virtual char *GetTextMessage();
	virtual int32_t GetTextMessageGUID();
	virtual bool DoLink(const cIGZString &szLinkName);
	virtual void *NotifyGlobalEffectTriggerChanged();
	virtual bool SetEventSubject(cISC4AdviceSubject *pSubject);
	virtual cISC4AdviceSubject *GetEventSubject();
	virtual int32_t GetEventID();
	virtual int32_t GetCommandID();
	virtual bool UpdateText();
	virtual bool IsCurrent_004082F0();
	virtual bool refresh_text_004082F0();

	virtual bool Write(cIGZOStream &out);
	virtual bool Read(cIGZIStream &in);
	virtual uint32_t GetGZCLSID();

	bool get_raw_trigger_004082F0();          // 0x00408800

protected:
	std::vector<int> m10;
	cRZString m1c;
	cTextRef_004082F0 mTitle;                 // +0x30
	cTextRef_004082F0 mMessage;               // +0x50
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

// interface cISC4Advice_004082F0 (0x8A09F5F5), method order as in the vtable at 0x00A808B8
template <class T> inline T *W_addr_004082F0(T &r) { return &r; }
#pragma code_seg(".text$004082F0")
bool cSC4Advice_004082F0::Read(cIGZIStream &in)
{
    uint16_t version;
    version = version;
    in.GetUint16(version);
    in.GetSint32(m88);
    in.GetSint32(mGUID);
    in.GetSint32(mFlags);
    in.GetSint32(mAdvisorID);
    in.GetSint32(mPriority);
    in.GetSint32(mFrequency);
    in.GetSint32(mTimeOut);
    in.GetSint32(mMood);
    if (version > 3)
    {
        int32_t count;
        in.GetSint32(count);
        while (count)
        {
            int32_t item;
            --count;
            in.GetSint32(item);
            int32_t c_10 = item;
            mEffects.push_back(c_10);
        }
    }
    if (mSubject.p != 0)
    {
        cISC4AdviceSubject *old = mSubject.p;
        *W_addr_004082F0(mSubject.p) = 0;
        old->Release();
    }
    ReadSubject_004082F0(&in, 0x6A26D050, &mSubject.p, 0);
    SetFlags(0x10, true);
    return mA4 = !in.GetError();
}
#pragma code_seg()
