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
#include "cISC4AdviceSubject.h"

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
	void GetKey(sTextKey *key) const;   // 0x00602F70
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

// ---- cSC4AdviceNeghborDeal (Mac name, sic): advice with a neighbor-deal type; vtable 0xA83BE8
class cSC4AdviceNeghborDeal : public cSC4Advice
{
public:
	cSC4AdviceNeghborDeal() {}                 // inline in the factory (0x00420E60)
	virtual ~cSC4AdviceNeghborDeal() {}        // scalar deleting destructor at 0x00420EA0

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x00420D60
	virtual bool Init(int32_t id);             // 0x004217C0
	virtual bool Shutdown();                   // 0x00420D50
	virtual bool Clone(cISC4Advice **out);     // 0x00420EE0
	virtual bool Write(cIGZOStream &out);      // 0x00420F40
	virtual bool Read(cIGZIStream &in);        // 0x00420F80
	virtual uint32_t GetGZCLSID();             // 0x00420D40
	virtual int32_t GetNDType();               // 0x00420D90
	virtual void SetNDType(int32_t v);         // 0x006D6E70 (folded)
protected:
	int32_t mND;                               // +0xC0
};

#pragma code_seg(".text$00420D40")
uint32_t cSC4AdviceNeghborDeal::GetGZCLSID()
{
	return 0x6A3848DB;
}

#pragma code_seg(".text$00420D50")
bool cSC4AdviceNeghborDeal::Shutdown()
{
	return cSC4Advice::Shutdown();
}

#pragma code_seg(".text$00420D60")
bool cSC4AdviceNeghborDeal::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 0xEA3848BA:
		*outPtr = this;
		AddRef();
		return true;
	}
	return cSC4Advice::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$00420D90")
int32_t cSC4AdviceNeghborDeal::GetNDType()
{
	return mND;
}

#pragma code_seg(".text$00420E60")
cISC4Advice *CreateAdviceNeghborDeal()
{
	return new cSC4AdviceNeghborDeal;
}

#pragma code_seg(".text$00420EE0")
bool cSC4AdviceNeghborDeal::Clone(cISC4Advice **out)
{
	if (cSC4Advice::Clone(out))
	{
		cRZAutoRefCount<cSC4AdviceNeghborDeal> nd;
		(*out)->QueryInterface(0xEA3848BA, (void **)&nd.p);
		nd->SetNDType(GetNDType());
		return true;
	}
	return false;
}

#pragma code_seg(".text$00420F40")
bool cSC4AdviceNeghborDeal::Write(cIGZOStream &out)
{
	out.SetUint16(2);
	cSC4Advice::Write(out);
	out.SetSint32(mND);
	return !out.GetError();
}

#pragma code_seg(".text$00420F80")
bool cSC4AdviceNeghborDeal::Read(cIGZIStream &in)
{
	uint16_t version;
	in.GetUint16(version);
	if (version != 2)
		return false;
	cSC4Advice::Read(in);
	in.GetSint32(mND);
	return !in.GetError();
}

#pragma code_seg()
