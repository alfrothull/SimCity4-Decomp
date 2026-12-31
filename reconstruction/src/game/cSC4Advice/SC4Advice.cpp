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

// the Lua wrapper returned by the advisor system (only the slots used here)
class cISCLua : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual int32_t S06() = 0;
	virtual void S07(int32_t top) = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual void S11(int32_t n) = 0; virtual void S12() = 0; virtual void S13() = 0; virtual bool S14(int32_t index) = 0;
	virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0; virtual bool S18(int32_t index) = 0;
	virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0;
	virtual double S23(int32_t index) = 0; virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0;
	virtual void S27() = 0; virtual void S28() = 0; virtual bool S29(int32_t index) = 0; virtual void S30() = 0;
	virtual void S31() = 0; virtual void S32() = 0; virtual void S33() = 0; virtual void S34() = 0;
	virtual void S35() = 0; virtual void S36() = 0; virtual void S37() = 0; virtual void S38() = 0;
	virtual void S39() = 0; virtual void S40() = 0; virtual void S41() = 0; virtual void S42() = 0;
	virtual void S43(int32_t ref) = 0; virtual void S44() = 0; virtual void S45() = 0; virtual void S46() = 0;
	virtual void S47() = 0; virtual void S48() = 0; virtual void S49() = 0; virtual void S50() = 0;
	virtual int32_t S51(int32_t nargs, int32_t nresults) = 0; virtual void S52() = 0; virtual void S53() = 0; virtual void S54() = 0;
	virtual void S55(const char *text, uint32_t length, const char *name) = 0; virtual void S56() = 0; virtual void S57() = 0; virtual void S58() = 0;
	virtual void S59() = 0; virtual void S60() = 0; virtual void S61() = 0; virtual void S62(int32_t id) = 0;
	virtual void S63() = 0; virtual void S64() = 0; virtual void S65() = 0; virtual void S66() = 0;
	virtual void S67() = 0; virtual void S68() = 0; virtual void S69() = 0; virtual void S70() = 0;
	virtual bool S71(int32_t index) = 0; virtual void S72() = 0; virtual void S73() = 0; virtual void S74() = 0;
	virtual void S75() = 0; virtual void S76() = 0; virtual void S77() = 0; virtual void S78() = 0;
	virtual void S79() = 0; virtual void S80() = 0; virtual void S81() = 0; virtual void S82() = 0;
	virtual void S83() = 0; virtual void S84() = 0; virtual void S85() = 0; virtual void S86() = 0;
	virtual void S87() = 0; virtual void S88() = 0; virtual void S89() = 0; virtual void S90() = 0;
	virtual void S91() = 0; virtual void S92() = 0; virtual void S93() = 0; virtual void S94() = 0;
	virtual void S95() = 0; virtual void S96() = 0; virtual void S97() = 0; virtual void S98() = 0;
	virtual void S99() = 0; virtual void S100() = 0; virtual void S101() = 0; virtual void S102() = 0;
	virtual void S103() = 0; virtual void S104() = 0; virtual void S105() = 0; virtual void S106() = 0;
	virtual void S107() = 0; virtual void S108() = 0; virtual void S109() = 0; virtual void S110() = 0;
	virtual void S111() = 0; virtual void S112() = 0; virtual void S113() = 0; virtual void S114() = 0;
	virtual void S115() = 0; virtual void S116() = 0; virtual void S117() = 0; virtual void S118() = 0;
	virtual void S119() = 0; virtual void S120() = 0; virtual void S121() = 0; virtual void S122() = 0;
	virtual void S123() = 0; virtual void S124() = 0; virtual void S125() = 0; virtual void S126() = 0;
	virtual void S127() = 0; virtual void S128() = 0; virtual void S129() = 0; virtual void S130() = 0;
	virtual void S131() = 0; virtual void S132() = 0; virtual void S133() = 0; virtual void S134() = 0;
	virtual void S135() = 0; virtual void S136() = 0; virtual void S137() = 0; virtual void S138() = 0;
	virtual void S139() = 0; virtual void S140() = 0; virtual void S141() = 0; virtual void S142() = 0;
	virtual void S143() = 0; virtual void S144() = 0; virtual void S145() = 0; virtual void S146() = 0;
	virtual void S147() = 0; virtual void S148() = 0; virtual void S149() = 0; virtual void S150() = 0;
};

class cISC4Advice;
extern "C" void __cdecl RZStringSprintf(cRZString *string, const char *format, ...);   // 0x0090F574

// the advisor system singleton (cISC4AdvisorSystem, global at 0x00B207C0)
class cSC4AdvisorSystemI : public cIGZUnknown
{
public:
	virtual bool S03() = 0; virtual bool S04() = 0; virtual bool S05() = 0; virtual bool S06() = 0;
	virtual bool S07() = 0; virtual bool S08() = 0; virtual bool S09() = 0;
	virtual cISCLua *GetScriptingContext() = 0;             // +0x28
	virtual bool DoLink(const cIGZString &s) = 0;           // +0x2C
	virtual bool S12() = 0; virtual bool S13() = 0; virtual bool S14() = 0; virtual bool S15() = 0;
	virtual bool S16() = 0; virtual bool S17() = 0;
	virtual bool PushContextAdvice(cISC4Advice *a) = 0;     // +0x48
	virtual cISC4Advice *PopContextAdvice() = 0;            // +0x4C
};

// effects manager singleton (global at 0x00B43DC4), only the used slots
class cSC4EffectsMgrI : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0;
	virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0;
	virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0;
	virtual void S23() = 0; virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0;
	virtual void S27() = 0; virtual void S28() = 0; virtual void S29() = 0; virtual void S30() = 0;
	virtual void S31() = 0; virtual void S32() = 0; virtual void S33() = 0; virtual void S34() = 0;
	virtual void S35() = 0; virtual void S36() = 0; virtual void S37() = 0; virtual void S38() = 0;
	virtual void S39() = 0; virtual void S40() = 0; virtual void S41() = 0; virtual void S42() = 0;
	virtual void S43() = 0; virtual void S44() = 0; virtual void S45() = 0; virtual void S46() = 0;
	virtual void S47(int32_t id) = 0; virtual void S48(int32_t id) = 0; virtual void S49() = 0; virtual void S50() = 0;
	virtual void S51() = 0; virtual void S52() = 0; virtual void S53() = 0; virtual void S54() = 0;
	virtual void S55() = 0; virtual void S56() = 0; virtual void S57() = 0; virtual void S58() = 0;
	virtual void S59() = 0; virtual void S60() = 0; virtual void S61() = 0; virtual void S62() = 0;
	virtual void S63() = 0; virtual void S64() = 0; virtual void S65() = 0; virtual void S66() = 0;
	virtual void S67() = 0; virtual void S68() = 0; virtual void S69() = 0; virtual void S70() = 0;
	virtual void S71() = 0; virtual void S72() = 0; virtual void S73() = 0; virtual void S74() = 0;
	virtual void S75() = 0; virtual void S76() = 0; virtual void S77() = 0; virtual void S78() = 0;
	virtual void S79() = 0; virtual void S80() = 0; virtual void S81() = 0; virtual void S82() = 0;
	virtual void S83() = 0; virtual void S84() = 0; virtual void S85() = 0; virtual void S86() = 0;
	virtual void S87() = 0; virtual void S88() = 0; virtual void S89() = 0; virtual void S90() = 0;
	virtual void S91() = 0; virtual void S92() = 0; virtual void S93() = 0; virtual void S94() = 0;
	virtual void S95() = 0; virtual void S96() = 0; virtual void S97() = 0; virtual void S98() = 0;
	virtual void S99() = 0; virtual void S100() = 0; virtual void S101() = 0; virtual void S102() = 0;
	virtual void S103() = 0; virtual void S104() = 0; virtual void S105() = 0; virtual void S106() = 0;
	virtual void S107() = 0; virtual void S108() = 0; virtual void S109() = 0; virtual void S110() = 0;
	virtual void S111() = 0; virtual void S112() = 0; virtual void S113() = 0; virtual void S114() = 0;
	virtual void S115() = 0; virtual void S116() = 0; virtual void S117() = 0; virtual void S118() = 0;
	virtual void S119() = 0; virtual void S120() = 0; virtual void S121() = 0; virtual void S122() = 0;
	virtual void S123() = 0; virtual void S124() = 0; virtual void S125() = 0; virtual void S126() = 0;
	virtual void S127() = 0; virtual void S128() = 0; virtual void S129() = 0; virtual void S130() = 0;
	virtual void S131() = 0; virtual void S132() = 0; virtual void S133() = 0; virtual void S134() = 0;
	virtual void S135() = 0; virtual void S136() = 0; virtual void S137() = 0; virtual void S138() = 0;
	virtual void S139() = 0; virtual void S140() = 0; virtual void S141() = 0; virtual void S142() = 0;
	virtual void S143() = 0; virtual void S144() = 0; virtual void S145() = 0; virtual void S146() = 0;
	virtual void S147() = 0; virtual void S148() = 0; virtual void S149() = 0; virtual void S150() = 0;
};

extern cSC4AdvisorSystemI *gAdvisorSystem;   // 0x00B207C0
extern cSC4EffectsMgrI *gEffectsMgr;         // 0x00B43DC4
void __cdecl WriteSubject(cIGZOStream *out, cISC4AdviceSubject *subject);        // 0x005D99A0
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
	virtual cIGZString *GetTriggerString();
	virtual int32_t GetGUID();
	virtual int32_t GetAdvisorID();
	virtual int32_t SetAdvisorID(int32_t id);
	virtual int32_t GetSessionID();
	virtual bool SetFlags(int32_t flags, bool on);
	virtual bool CheckFlags(int32_t flags);
	virtual int32_t GetFrequencyInDays();
	virtual int32_t GetTimeOutInDays();
	virtual cIGZString *GetTextTitle();
	virtual int32_t GetTextTitleGUID();
	virtual cIGZString *GetTextMessage();
	virtual int32_t GetTextMessageGUID();
	virtual bool DoLink(const cIGZString &name);
	virtual void NotifyGlobalEffectTriggerChanged();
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

#pragma code_seg(".text$00407A90")
uint32_t cSC4Advice::GetGZCLSID()
{
	return 0x8A09F5F4;
}

#pragma code_seg(".text$00407AA0")
int32_t cSC4Advice::GetMood()
{
	return mMood;
}

#pragma code_seg(".text$00407AB0")
int32_t cSC4Advice::GetPriority()
{
	return mPriority;
}

#pragma code_seg(".text$00407AC0")
int32_t cSC4Advice::GetAdvisorID()
{
	return mAdvisorID;
}

#pragma code_seg(".text$00407AD0")
int32_t cSC4Advice::SetAdvisorID(int32_t id)
{
	return mAdvisorID = id;
}

#pragma code_seg(".text$00407AE0")
bool cSC4Advice::SetFlags(int32_t flags, bool on)
{
	bool wasCurrent = ((uint32_t)mFlags >> 1) & 1;
	if (on)
	{
		mFlags |= flags;
		if (flags & 2)
		{
			if (CheckFlags(0x10))
				refresh_text();
			if (!wasCurrent)
				NotifyGlobalEffectTriggerChanged();
		}
	}
	else
	{
		mFlags &= ~flags;
		if (flags & 2)
		{
			SetFlags(0x10, true);
			if (wasCurrent)
				NotifyGlobalEffectTriggerChanged();
		}
	}
	if (flags & 0x200)
		SetFlags(0x10, true);
	return true;
}

#pragma code_seg(".text$00407B70")
bool cSC4Advice::CheckFlags(int32_t flags)
{
	return (mFlags & flags) == flags;
}

#pragma code_seg(".text$00407B90")
bool cSC4Advice::IsCurrent()
{
	return CheckFlags(2);
}

#pragma code_seg(".text$00407BA0")
int32_t cSC4Advice::GetFrequencyInDays()
{
	return mFrequency;
}

#pragma code_seg(".text$00407BB0")
cIGZString *cSC4Advice::GetTextMessage()
{
	return &mMessage;
}

#pragma code_seg(".text$00407BC0")
bool cSC4Advice::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 0x8A09F5F5:
		*outPtr = this;
		AddRef();
		return true;
	case 0xE4FDA3D4:
		*outPtr = static_cast<cIGZSerializable *>(this);
		AddRef();
		return true;
	}
	return cRZUnknown::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$00407C20")
int32_t cSC4Advice::GetCommandID()
{
	return mCommandID;
}

#pragma code_seg(".text$00407C30")
bool cSC4Advice::UpdateText()
{
	return refresh_text();
}

#pragma code_seg(".text$00407D70")
int32_t cSC4Advice::GetTextTitleGUID()
{
	sTextKey key;
	mTitle.GetKey(&key);
	return key.c;
}

#pragma code_seg(".text$00407DA0")
int32_t cSC4Advice::GetTextMessageGUID()
{
	sTextKey key;
	mMessage.GetKey(&key);
	return key.c;
}

#pragma code_seg(".text$00407DD0")
bool cSC4Advice::SetEventSubject(cISC4AdviceSubject *subject)
{
	SetFlags(0x10, true);
	mSubject = subject;
	return true;
}

#pragma code_seg(".text$00407E90")
bool cSC4Advice::Shutdown()
{
	if (mLuaRef != -2 && gAdvisorSystem)
	{
		cISCLua *lua = gAdvisorSystem->GetScriptingContext();
		if (lua)
			lua->S62(mLuaRef);
		mLuaRef = -2;
	}
	return true;
}

#pragma code_seg(".text$00407ED0")
bool cSC4Advice::DoLink(const cIGZString &name)
{
	if (!CheckFlags(8) && CheckFlags(2))
	{
		cSC4AdvisorSystemI *sys = gAdvisorSystem;
		sys->PushContextAdvice(this);
		cISCLua *lua = sys->GetScriptingContext();
		const char *text = name.ToChar();
		lua->S55(text, strlen(text), text);
		sys->PopContextAdvice();
	}
	return true;
}

#pragma code_seg(".text$00407F40")
void cSC4Advice::NotifyGlobalEffectTriggerChanged()
{
	if (!mEffects.empty())
	{
		cSC4EffectsMgrI *mgr = gEffectsMgr;
		if (mgr)
		{
			bool current = CheckFlags(2);
			for (std::list<int>::iterator it = mEffects.begin(); it != mEffects.end(); ++it)
			{
				if (current)
					mgr->S47(*it);
				else
					mgr->S48(*it);
			}
		}
	}
}

#pragma code_seg(".text$00408090")
bool cSC4Advice::Write(cIGZOStream &out)
{
	out.SetUint16(4);
	out.SetSint32(m88);
	out.SetSint32(mGUID);
	out.SetSint32(mFlags);
	out.SetSint32(mAdvisorID);
	out.SetSint32(mPriority);
	out.SetSint32(mFrequency);
	out.SetSint32(mTimeOut);
	out.SetSint32(mMood);
	out.SetSint32(mEffects.size());
	for (std::list<int>::iterator it = mEffects.begin(); it != mEffects.end(); )
		out.SetSint32(*it++);
	WriteSubject(&out, mSubject);
	return !out.GetError();
}

#pragma code_seg(".text$00408970")
bool cSC4Advice::GetTrigger()
{
	if (CheckFlags(0x400))
		return true;
	bool r = get_raw_trigger();
	if (r)
		r = !CheckFlags(0x80);
	return r;
}

#pragma code_seg(".text$00408750")
cSC4Advice::~cSC4Advice()
{
}

#pragma code_seg(".text$00408A50")
cSC4Advice *CreateAdvice()
{
	return new cSC4Advice;
}

#pragma code_seg(".text$00408800")
bool cSC4Advice::get_raw_trigger()
{
	cSC4AdvisorSystemI *sys = gAdvisorSystem;
	sys->PushContextAdvice(this);
	bool result = false;
	cISCLua *lua = sys->GetScriptingContext();
	if (mLuaRef != -2)
	{
		lua->S43(mLuaRef);
		if (lua->S71(-1) && lua->S51(0, 1) == 0)
		{
			if (lua->S18(-1))
			{
				result = lua->S29(-1);
			}
			else if (lua->S14(-1))
			{
				result = lua->S23(-1) != 0.0;
			}
			lua->S11(1);
		}
		else
		{
			cRZString msg;
			RZStringSprintf(&msg, "cSC4Advice::GetTrigger() -- error while executing a trigger script.\n Script GUID %0X.", mGUID);
		}
	}
	sys->PopContextAdvice();
	return result;
}

#pragma code_seg()
