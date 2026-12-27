// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice_004121D0 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice_004121D0 interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice_004121D0, +4 cRZUnknown (vtable
// 0xA8089C), +0xC cIGZSerializable_004121D0 (vtable 0xA80884), members from +0x10.
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
class cIGZUnknownNV
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};

class cIGZString : public cIGZUnknownNV
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString &operator=(const cIGZString &other) = 0;
	virtual void Copy(const cIGZString &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Append(const cIGZString &src) = 0;
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual cIGZString &Sprintf(const char *format, ...) = 0;
};


// --- cRZString (work/w2_rzstring_v5.h)
class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}

	void MakeLower();
	cIGZString &CopyAssign_004121D0(const cIGZString &other);   // 0x0090E230 (non-virtual alias of operator=)

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual cIGZString &Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};


class cIGZIStream_004121D0;
class cIGZOStream_004121D0;

class cIGZCOM : public cIGZUnknown
{
public:
	virtual bool GetClassObject(uint32_t clsid, uint32_t iid, void **outPtr) = 0;
};
cIGZCOM *GZCOM();

class cIGZOStream_004121D0 : public cIGZUnknown
{
public:
	virtual void Flush() = 0;
	virtual bool SetSint8_004121D0(int8_t value) = 0;
	virtual bool SetUint8_004121D0(uint8_t value) = 0;
	virtual bool SetSint16_004121D0(int16_t value) = 0;
	virtual bool SetUint16_004121D0(uint16_t value) = 0;
	virtual bool SetSint32_004121D0(int32_t value) = 0;
	virtual bool SetUint32_004121D0(uint32_t value) = 0;
	virtual bool SetSint64_004121D0(int64_t value) = 0;
	virtual bool SetUint64_004121D0(uint64_t value) = 0;
	virtual bool SetFloat32_004121D0(float value) = 0;
	virtual bool SetFloat64_004121D0(double value) = 0;
	virtual bool SetRZCharStr_004121D0(const char *str) = 0;
	virtual bool SetGZStr_004121D0(const cIGZString &str) = 0;
	virtual bool SetGZSerializable_004121D0(const cIGZUnknown &data) = 0;
	virtual bool SetVoid_004121D0(const void *buffer, uint32_t size) = 0;
	virtual bool GetError() = 0;
};

class cIGZIStream_004121D0 : public cIGZUnknown
{
public:
	virtual bool Skip(uint32_t n) = 0;
	virtual bool GetSint8_004121D0(int8_t &v) = 0;
	virtual bool GetUint8_004121D0(uint8_t &v) = 0;
	virtual bool GetSint16_004121D0(int16_t &v) = 0;
	virtual bool GetUint16_004121D0(uint16_t &v) = 0;
	virtual bool GetSint32_004121D0(int32_t &v) = 0;
	virtual bool GetUint32_004121D0(uint32_t &v) = 0;
	virtual bool GetSint64_004121D0(int64_t &v) = 0;
	virtual bool GetUint64_004121D0(uint64_t &v) = 0;
	virtual bool GetFloat32_004121D0(float &v) = 0;
	virtual bool GetFloat64_004121D0(double &v) = 0;
	virtual bool GetRZCharStr_004121D0(char *p, uint32_t max) = 0;
	virtual bool GetGZStr_004121D0(cIGZString &s) = 0;
	virtual bool GetGZSerializable_004121D0(cIGZUnknown &s) = 0;
	virtual bool GetVoid_004121D0(void *p, uint32_t size) = 0;
	virtual bool GetError() = 0;
};

class cIGZSerializable_004121D0 : public cIGZUnknown
{
public:
	virtual bool Write(cIGZOStream_004121D0 &out) = 0;
	virtual bool Read(cIGZIStream_004121D0 &in) = 0;
	virtual uint32_t GetGZCLSID() = 0;
};

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)
struct sTextKey_004121D0
{
	int32_t a, b, c;
	sTextKey_004121D0() : a(0), b(0), c(0) {}
};

class cTextRefBase_004121D0 : public cRZString
{
public:
	cTextRefBase_004121D0();                  // 0x00603000 (vtable 0xA85478)
	cTextRefBase_004121D0(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	void GetKey_004121D0(sTextKey_004121D0 *key) const;   // 0x00602F70
	int32_t keyA, keyB, keyC;
};
// (vtable 0xA812F8; the constructor at 0x00417A30 takes a char*)
class cTextRef_004121D0 : public cTextRefBase_004121D0
{
public:
	cTextRef_004121D0() {}
	cTextRef_004121D0(const char *s);     // 0x00417A30
	virtual cIGZString &operator=(const cIGZString &other) { return CopyAssign_004121D0(other); }
};

extern const char *gTitleKey_004121D0;    // 0x00B07C68
extern const char *gMessageKey_004121D0;  // 0x00B07C64

class cISC4AdviceSubject_004121D0;
// interface cISC4Advice_004121D0 (0x8A09F5F5), method order as in the vtable at 0x00A808B8
class cISC4Advice_004121D0 : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual bool Clone_004121D0(cISC4Advice_004121D0 **out) = 0;
	virtual int32_t GetMood_004121D0() = 0;
	virtual int32_t GetPriority_004121D0() = 0;
	virtual bool GetTrigger_004121D0() = 0;
	virtual cIGZString *GetTriggerString_004121D0() = 0;
	virtual int32_t GetGUID_004121D0() = 0;
	virtual int32_t GetAdvisorID_004121D0() = 0;
	virtual int32_t SetAdvisorID_004121D0(int32_t id) = 0;
	virtual int32_t GetSessionID_004121D0() = 0;
	virtual bool SetFlags_004121D0(int32_t flags, bool on) = 0;
	virtual bool CheckFlags_004121D0(int32_t flags) = 0;
	virtual int32_t GetFrequencyInDays_004121D0() = 0;
	virtual int32_t GetTimeOutInDays_004121D0() = 0;
	virtual cIGZString *GetTextTitle_004121D0() = 0;
	virtual int32_t GetTextTitleGUID_004121D0() = 0;
	virtual cIGZString *GetTextMessage_004121D0() = 0;
	virtual int32_t GetTextMessageGUID_004121D0() = 0;
	virtual bool DoLink_004121D0(const cIGZString &name) = 0;
	virtual void NotifyGlobalEffectTriggerChanged_004121D0() = 0;
	virtual bool SetEventSubject_004121D0(cISC4AdviceSubject_004121D0 *subject) = 0;
	virtual cISC4AdviceSubject_004121D0 *GetEventSubject_004121D0() = 0;
	virtual int32_t GetEventID_004121D0() = 0;
	virtual int32_t GetCommandID_004121D0() = 0;
	virtual bool UpdateText_004121D0() = 0;
};


// ---- cSC4Advisor_004121D0 (Mac: cSC4Advisor_004121D0, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase_004121D0 (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor_004121D0 (0xA811B0), +0xC cIGZSerializable_004121D0
// (0xA81194), +0x10 cIGZMessageTarget_004121D0 (0xA81184), members from +0x14.
#include <map>
#include <set>
#include <list>


// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)
template <class T> class cAdvRef_004121D0
{
public:
	cAdvRef_004121D0() : p(0) {}
	cAdvRef_004121D0(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cAdvRef_004121D0(const cAdvRef_004121D0 &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cAdvRef_004121D0()
	{
		if (p)
			p->Release();
	}
	cAdvRef_004121D0 &operator=(const cAdvRef_004121D0 &o)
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

class cIGZMessage2_004121D0;
class cIGZMessageTarget_004121D0 : public cIGZUnknown
{
public:
	virtual bool DoMessage(cIGZMessage2_004121D0 *msg) = 0;
};

class cRZMessage2Standard_004121D0 : public cIGZUnknown
{
public:
	cRZMessage2Standard_004121D0();                    // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	char pad[0x2c - 4];
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType_004121D0(uint32_t type);                 // +0x14
	virtual bool OpEq_004121D0(const cRZMessage2Standard_004121D0 &other) const;
	virtual bool OpLess_004121D0(const cRZMessage2Standard_004121D0 &other) const;
	virtual bool GetHasData1_004121D0() const;
	virtual uint32_t GetData1_004121D0() const;
	virtual void *GetVoid1() const;
	virtual void SetData1_004121D0(uint32_t data);                // +0x2C
	virtual void SetVoid1_004121D0(void *data);
	virtual bool GetHasData2_004121D0() const;
	virtual uint32_t GetData2_004121D0() const;
	virtual void *GetVoid2_004121D0() const;
	virtual void SetData2_004121D0(uint32_t data);                // +0x40
	virtual void SetVoid2_004121D0(void *data);
	virtual bool GetHasData3_004121D0() const;
	virtual uint32_t GetData3_004121D0() const;
	virtual void *GetVoid3_004121D0() const;
	virtual void SetData3_004121D0(uint32_t data);
	virtual void SetVoid3_004121D0(void *data);
	virtual bool GetHasData4_004121D0() const;
	virtual uint32_t GetData4_004121D0() const;
	virtual void *GetVoid4_004121D0() const;
	virtual void SetData4_004121D0(uint32_t data);
	virtual void SetVoid4_004121D0(void *data);
	virtual bool GetHasString_004121D0() const;
	virtual bool GetString_004121D0(uint32_t iid, void **outPtr);
	virtual void SetString_004121D0(cIGZString *str);
	virtual bool GetHasIGZUnknown_004121D0() const;
	virtual cIGZUnknown *GetIGZUnknown_004121D0();
	virtual void SetIGZUnknown_004121D0(cIGZUnknown *unknown);    // +0x84
};

class cIGZMessageServer2_004121D0 : public cIGZUnknown
{
public:
	virtual bool MessageSend_004121D0(cRZMessage2Standard_004121D0 *msg) = 0;
	virtual bool MessagePost_004121D0(cRZMessage2Standard_004121D0 *msg, bool pushFront) = 0;
	virtual bool AddNotification_004121D0(cIGZMessageTarget_004121D0 *target, uint32_t msgType) = 0;
	virtual bool RemoveNotification_004121D0(cIGZMessageTarget_004121D0 *target, uint32_t msgType) = 0;
	virtual void GeneralMessagePostToTarget_004121D0(cRZMessage2Standard_004121D0 *msg, cIGZMessageTarget_004121D0 *target) = 0;
};
extern cIGZMessageServer2_004121D0 *gMessageServer_004121D0;   // 0x00B43CCC
void __cdecl WriteObjectRef_004121D0(cIGZOStream_004121D0 *out, cIGZUnknown *object);   // 0x005D99A0

class cISC4AdvisorSubjectI_004121D0;
class cISC4Advisor_004121D0 : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual int32_t GetID() const = 0;
	virtual cTextRef_004121D0 *GetName_004121D0() const = 0;
	virtual void SetName_004121D0(const cIGZString &name) = 0;
	virtual cTextRef_004121D0 *GetPersonalName_004121D0() const = 0;
	virtual void SetPersonalName_004121D0(const cIGZString &name) = 0;
	virtual void *GetCurrentAdvices_004121D0() const = 0;
	virtual void *GetCurrentAdvices_004121D0() = 0;
	virtual cISC4Advice_004121D0 *GetAdviceByGUID_004121D0(int32_t guid) = 0;
	virtual cISC4Advice_004121D0 *GetAdviceBySessionID_004121D0(int32_t sessionID) const = 0;
	virtual bool Simulate_004121D0(int32_t mode) = 0;
	virtual int32_t GetHeadAnimCount_004121D0(bool gender) = 0;
	virtual bool SetHeadAnim_004121D0(bool gender, int32_t anim) = 0;
	virtual int32_t GetHeadAnimID_004121D0(int32_t index) = 0;
	virtual bool PushEvent_004121D0(int32_t guid, cIGZUnknown *subject) = 0;
	virtual bool CommandWouldTrigger_004121D0(uint32_t commandID) = 0;
	virtual bool RetireAdvice_004121D0(cISC4Advice_004121D0 *advice) = 0;

	bool InitBase_004121D0(int32_t id);               // 0x00410100 (non-virtual alias of cSC4Advisor_004121D0::Init, for calls)
	bool ShutdownBase_004121D0();                     // 0x0040ED30 (non-virtual alias of cSC4Advisor_004121D0::Shutdown, for calls)
};

// the entries of the current-advice list (16 bytes)
struct sAdviceEntry_004121D0
{
	cAdvRef_004121D0<cISC4Advice_004121D0> advice;
	int32_t f4, f8, fc;
};

class cISC4Simulator_004121D0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_004121D0() = 0; virtual void S06_004121D0() = 0;
	virtual class cICalendar_004121D0 *GetSimDate_004121D0() = 0;         // +0x1C
};
class cICalendar_004121D0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_004121D0() = 0; virtual void S06_004121D0() = 0;
	virtual void S07_004121D0() = 0; virtual void S08() = 0; virtual void S09_004121D0() = 0; virtual void S10_004121D0() = 0;
	virtual void S11_004121D0() = 0; virtual void S12() = 0; virtual void S13_004121D0() = 0; virtual void S14_004121D0() = 0;
	virtual void S15_004121D0() = 0; virtual void S16() = 0; virtual void S17_004121D0() = 0; virtual void S18() = 0;
	virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0;
	virtual void S23() = 0; virtual void S24() = 0; virtual void S25() = 0;
	virtual int32_t GetDay_004121D0() = 0;                   // +0x68
};
extern cISC4Simulator_004121D0 *gSimulator_004121D0;   // 0x00B43D5C
class cISC4AdviceSubjectX_004121D0;
class cAdvSysI_004121D0 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool AddAdvisor_004121D0(cISC4Advisor_004121D0 *a) = 0;
	virtual bool RemoveAdvisor_004121D0(int32_t id) = 0;
	virtual cISC4Advisor_004121D0 *GetAdvisor_004121D0(int32_t id) = 0;
	virtual void *GetAdvisors_004121D0() = 0;
	virtual intptr_t GetRandom_004121D0() = 0;
	virtual void *GetScriptingContext_004121D0() = 0;
	virtual bool DoLink_004121D0(const cIGZString &s) = 0;
	virtual bool SetGlobalValue_004121D0(const char *name, double value) = 0;                      // +0x34
	virtual bool SetGlobalValue_004121D0(const char *name, cIGZString *value) = 0;
	virtual bool SetLocalValue_004121D0(const char *name, double value, void *subject) = 0;
	virtual bool PushEvent_004121D0(int32_t evt, void *subject) = 0;
	virtual bool SubscribeToEvent_004121D0(int32_t evt, cISC4Advisor_004121D0 *advisor) = 0;
	virtual bool UnsubscribeFromEvent_004121D0(int32_t evt, cISC4Advisor_004121D0 *advisor) = 0;   // +0x44
};
extern cAdvSysI_004121D0 *gAdvisorSys_004121D0;   // 0x00B207C0

struct cAdviceLess_004121D0
{
	bool operator()(const cAdvRef_004121D0<cISC4Advice_004121D0> &a, const cAdvRef_004121D0<cISC4Advice_004121D0> &b) const;   // 0x0040D990
};

class cSC4Advisor_004121D0 : public cRZUnknown, public cISC4Advisor_004121D0, public cIGZSerializable_004121D0, public cIGZMessageTarget_004121D0
{
public:
	cSC4Advisor_004121D0();                           // 0x0040FEA0
	virtual ~cSC4Advisor_004121D0();                  // 0x0040F250

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual int32_t GetID() const;
	virtual cTextRef_004121D0 *GetName_004121D0() const;
	virtual void SetName_004121D0(const cIGZString &name);
	virtual cTextRef_004121D0 *GetPersonalName_004121D0() const;
	virtual void SetPersonalName_004121D0(const cIGZString &name);
	virtual void *GetCurrentAdvices_004121D0() const;
	virtual void *GetCurrentAdvices_004121D0();
	virtual cISC4Advice_004121D0 *GetAdviceByGUID_004121D0(int32_t guid);
	virtual cISC4Advice_004121D0 *GetAdviceBySessionID_004121D0(int32_t sessionID) const;
	virtual bool Simulate_004121D0(int32_t mode);
	virtual int32_t GetHeadAnimCount_004121D0(bool gender);
	virtual bool SetHeadAnim_004121D0(bool gender, int32_t anim);
	virtual int32_t GetHeadAnimID_004121D0(int32_t index);
	virtual bool PushEvent_004121D0(int32_t guid, cIGZUnknown *subject);
	virtual bool CommandWouldTrigger_004121D0(uint32_t commandID);
	virtual bool RetireAdvice_004121D0(cISC4Advice_004121D0 *advice);

	virtual bool Write(cIGZOStream_004121D0 &out);
	virtual bool Read(cIGZIStream_004121D0 &in);
	virtual uint32_t GetGZCLSID();

	virtual bool DoMessage(cIGZMessage2_004121D0 *msg);

	virtual void simulate_day_004121D0();             // Mac names
	virtual void simulate_day_events_004121D0();
	virtual void simulate_month_004121D0();

	void PostAdvisorMessage_004121D0(uint32_t a, uint32_t b);   // 0x0040D910 (inferred name)
	void OnAdviceActivation_004121D0(sAdviceEntry_004121D0 *entry);     // 0x0040DF20 (Mac: on_advice_activation)
	void OnAdviceDeactivation_004121D0(sAdviceEntry_004121D0 *entry);   // 0x0040DF90 (Mac: on_advice_deactivation)
	void SimulateDayBase_004121D0();                  // 0x0040F460 (non-virtual alias of simulate_day_004121D0, for calls)

protected:
	int32_t m14;                              // +0x14
	cTextRef_004121D0 mName;                           // +0x18
	cTextRef_004121D0 mPersonalName;                   // +0x38
	int32_t m58, mDay, mID, mCursor, m68;     // +0x58 .. +0x68 (+0x5C = current day, +0x60 = id)
	std::map<uint32_t, int32_t> m6c;          // +0x6C
	std::map<cAdvRef_004121D0<cISC4Advice_004121D0>, int32_t, cAdviceLess_004121D0> mPending;   // +0x78
	std::vector<sAdviceEntry_004121D0> mAdvices;       // +0x84
	int32_t mHeadIndex;                       // +0x90
	bool mHeadGender;                         // +0x94
	std::vector<int32_t> mHeads0;             // +0x98
	std::vector<int32_t> mHeads1;             // +0xA4
	std::list<std::pair<int32_t, cAdvRef_004121D0<cIGZUnknown> > > mB0;   // +0xB0
	bool mB4;                                 // +0xB4
};



// (stand-in for the cISC4Advisor_004121D0 sub-object, to call cSC4Advisor_004121D0's secondary-vtable
// functions with the adjusted this pointer, as the original's qualified calls do)
struct sAdvisorIface_004121D0
{
	bool InitBase_004121D0(int32_t id);               // 0x00410100
	bool ShutdownBase_004121D0();                     // 0x0040ED30
};

// the derived advisor class (Mac name: cSC4AdvisorBase_004121D0; vtable 0xA812CC)
class cSC4AdvisorBase_004121D0 : public cSC4Advisor_004121D0
{
public:
	cSC4AdvisorBase_004121D0();                       // 0x0040FFF0
	virtual ~cSC4AdvisorBase_004121D0();              // 0x0040FCC0

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool DoMessage(cIGZMessage2_004121D0 *msg);
	virtual void simulate_day_004121D0();
	virtual void simulate_month_004121D0();
	virtual void update_variables_004121D0();

protected:
	bool mB8;                                 // +0xB8
	bool mB9;                                 // +0xB9
	int32_t mBC;                              // +0xBC
};

// ---- stand-in service interfaces (only the used slots)
class cIGZMessage2Std_004121D0 : public cRZMessage2Standard_004121D0 {};
class cISC4SimpleOccupant_004121D0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_004121D0() = 0; virtual void *AsPropertyHolder_004121D0() = 0;
	virtual int32_t GetType() = 0;                      // +0x1C
	virtual void S08() = 0; virtual void S09_004121D0() = 0; virtual void S10_004121D0() = 0; virtual void S11_004121D0() = 0;
	virtual void S12() = 0; virtual void S13_004121D0() = 0; virtual void S14_004121D0() = 0; virtual void S15_004121D0() = 0;
	virtual void S16() = 0; virtual void S17_004121D0() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0;
	virtual bool IsOccupantGroup(uint32_t group) = 0;   // +0x58
};
struct sBuf3_004121D0
{
	int32_t a, b, c;
};
class cISC4BuildingOccS_004121D0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void *M4_004121D0(sBuf3_004121D0 *b) = 0;   // +0x10
};
class cISC4DeptBudget_004121D0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_004121D0() = 0; virtual void S06_004121D0() = 0;
	virtual void S07_004121D0() = 0; virtual void S08() = 0; virtual void S09_004121D0() = 0;
	virtual float *GetFundingPercentage_004121D0() = 0;          // +0x28
};
class cISC4CivicBuildingSimulator_004121D0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_004121D0() = 0;
	virtual const unsigned char *GetConditionalBuildingStatus_004121D0(int guid) = 0;   // +0x18
};
extern cISC4CivicBuildingSimulator_004121D0 *gCivicBuildingSimulator_004121D0;       // 0x00B43DB4
// property-holder bool getter (0x005FD390)
bool __cdecl GetPropBool_004121D0(void *holder, uint32_t id, bool *out);
// reference-counted pointer whose AsPPVoid is the shared out-of-line function at 0x004F20A0
template <class T> class cAutoRefX_004121D0
{
public:
	cAutoRefX_004121D0() : p(0) {}
	~cAutoRefX_004121D0()
	{
		if (p)
			p->Release();
	}
	void **AsPPVoid();                       // 0x004F20A0
	T *operator->() const { return p; }
	T *p;
};
class cIMySimQ_004121D0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_004121D0() = 0; virtual void S06_004121D0() = 0;
	virtual void S07_004121D0() = 0; virtual void S08() = 0; virtual void S09_004121D0() = 0; virtual void S10_004121D0() = 0;
	virtual void S11_004121D0() = 0; virtual void S12() = 0; virtual void S13_004121D0() = 0;
	virtual uint32_t GetFlagsX_004121D0() = 0;    // +0x38
};
class cISC4BudgetSimulator_004121D0 : public cIGZUnknown
{
public:
	virtual void B03_004121D0() = 0;
	virtual void B04_004121D0() = 0;
	virtual void B05_004121D0() = 0;
	virtual int64_t GetTotalFunds_004121D0() = 0;                     // +0x18
	virtual void B07_004121D0() = 0;
	virtual void B08_004121D0() = 0;
	virtual void B09_004121D0() = 0;
	virtual void B10_004121D0() = 0;
	virtual void B11_004121D0() = 0;
	virtual void B12_004121D0() = 0;
	virtual void B13_004121D0() = 0;
	virtual int64_t GetTotalMonthlyExpense_004121D0() = 0;            // +0x38
	virtual void B15_004121D0() = 0;
	virtual int64_t GetTotalMonthlyIncome_004121D0() = 0;             // +0x40
	virtual void B17_004121D0() = 0;
	virtual void B18_004121D0() = 0;
	virtual int64_t GetTaxIncome_004121D0() = 0;                      // +0x4C
	virtual void B20_004121D0() = 0;
	virtual void B21_004121D0() = 0;
	virtual void B22_004121D0() = 0;
	virtual void B23_004121D0() = 0;
	virtual void B24_004121D0() = 0;
	virtual void B25_004121D0() = 0;
	virtual void B26_004121D0() = 0;
	virtual void B27_004121D0() = 0;
	virtual cISC4DeptBudget_004121D0 *GetDepartmentBudget_004121D0(uint32_t id) = 0;   // +0x70
	virtual void B29_004121D0() = 0;
	virtual void B30_004121D0() = 0;
	virtual void B31_004121D0() = 0;
	virtual void B32_004121D0() = 0;
	virtual void B33_004121D0() = 0;
	virtual void B34_004121D0() = 0;
	virtual void B35_004121D0() = 0;
	virtual float GetTaxRate_004121D0(uint32_t group) = 0;            // +0x90
	virtual void B37_004121D0() = 0;
	virtual void B38_004121D0() = 0;
	virtual void B39_004121D0() = 0;
	virtual void B40_004121D0() = 0;
	virtual int64_t GetTotalBorrowed_004121D0() = 0;                  // +0xA4
	virtual int64_t GetCurrentBorrowingLimit_004121D0() = 0;          // +0xA8
	virtual void B43_004121D0() = 0;
	virtual void B44_004121D0() = 0;
	virtual int64_t GetTotalMonthlyBondPayments_004121D0() = 0;       // +0xB4
};
extern cISC4BudgetSimulator_004121D0 *gBudgetSim_004121D0;   // 0x00B43D64
class cISC4NeighborsSimulator_004121D0 : public cIGZUnknown
{
public:
	virtual void N03_004121D0() = 0;
	virtual void N04_004121D0() = 0;
	virtual void N05_004121D0() = 0;
	virtual void N06_004121D0() = 0;
	virtual void N07_004121D0() = 0;
	virtual void N08_004121D0() = 0;
	virtual void N09_004121D0() = 0;
	virtual void N10_004121D0() = 0;
	virtual void N11_004121D0() = 0;
	virtual void N12_004121D0() = 0;
	virtual void N13_004121D0() = 0;
	virtual void N14_004121D0() = 0;
	virtual void N15_004121D0() = 0;
	virtual void N16_004121D0() = 0;
	virtual void N17_004121D0() = 0;
	virtual void N18_004121D0() = 0;
	virtual void N19_004121D0() = 0;
	virtual void N20_004121D0() = 0;
	virtual void N21_004121D0() = 0;
	virtual void N22_004121D0() = 0;
	virtual void N23_004121D0() = 0;
	virtual void N24_004121D0() = 0;
	virtual void N25_004121D0() = 0;
	virtual void N26_004121D0() = 0;
	virtual void N27_004121D0() = 0;
	virtual void N28_004121D0() = 0;
	virtual void N29_004121D0() = 0;
	virtual void N30_004121D0() = 0;
	virtual void N31_004121D0() = 0;
	virtual int64_t GetTotalMonthlyNeighborDealIncome_004121D0() = 0;    // +0x80
	virtual int64_t GetTotalMonthlyNeighborDealExpense_004121D0() = 0;   // +0x84
};
extern cISC4NeighborsSimulator_004121D0 *gSvcB43D8C_004121D0;   // 0x00B43D8C

// raw red-black tree node/header (STLport _Rb_tree layout), for iteration the original inlined
struct sRbNode_004121D0
{
	char color;
	sRbNode_004121D0 *parent, *left, *right;
	int32_t key, value;
};
struct sRbMap_004121D0
{
	sRbNode_004121D0 *head;
	uint32_t count;
};
inline sRbNode_004121D0 *RbInc_004121D0(sRbNode_004121D0 *x)
{
	if (x->right != 0)
	{
		x = x->right;
		while (x->left != 0)
			x = x->left;
	}
	else
	{
		sRbNode_004121D0 *y = x->parent;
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
template <class T> class cAdvKeyRef_004121D0
{
public:
	cAdvKeyRef_004121D0(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	~cAdvKeyRef_004121D0()
	{
		if (p)
			p->Release();
	}
	T *const p;
};
inline const cAdvRef_004121D0<cISC4Advice_004121D0> &AdvKey_004121D0(const cAdvKeyRef_004121D0<cISC4Advice_004121D0> &k)
{
	return *(const cAdvRef_004121D0<cISC4Advice_004121D0> *)&k;
}
class cSimSubB_004121D0 : public cIGZUnknown
{
public:
	virtual void R03_004121D0() = 0;
	virtual void R04_004121D0() = 0;
	virtual void R05_004121D0() = 0;
	virtual void R06_004121D0() = 0;
	virtual void R07_004121D0() = 0;
	virtual void R08_004121D0() = 0;
	virtual void R09_004121D0() = 0;
	virtual void R10_004121D0() = 0;
	virtual void R11_004121D0() = 0;
	virtual void R12_004121D0() = 0;
	virtual void R13_004121D0() = 0;
	virtual void R14_004121D0() = 0;
	virtual void R15_004121D0() = 0;
	virtual void R16_004121D0() = 0;
	virtual void R17_004121D0() = 0;
	virtual void R18_004121D0() = 0;
	virtual void R19_004121D0() = 0;
	virtual void R20_004121D0() = 0;
	virtual void R21_004121D0() = 0;
	virtual void R22_004121D0() = 0;
	virtual void R23_004121D0() = 0;
	virtual void R24_004121D0() = 0;
	virtual void R25_004121D0() = 0;
	virtual void R26_004121D0() = 0;
	virtual void R27_004121D0() = 0;
	virtual void R28_004121D0() = 0;
	virtual void R29_004121D0() = 0;
	virtual void R30_004121D0() = 0;
	virtual void R31_004121D0() = 0;
	virtual void R32_004121D0() = 0;
	virtual void R33_004121D0() = 0;
	virtual void R34_004121D0() = 0;
	virtual void R35_004121D0() = 0;
	virtual void R36_004121D0() = 0;
	virtual void R37_004121D0() = 0;
	virtual void R38_004121D0() = 0;
	virtual void R39_004121D0() = 0;
	virtual void R40_004121D0() = 0;
	virtual void R41_004121D0() = 0;
	virtual void R42_004121D0() = 0;
	virtual void R43_004121D0() = 0;
	virtual void R44_004121D0() = 0;
	virtual void R45_004121D0() = 0;
	virtual void R46_004121D0() = 0;
	virtual void R47_004121D0() = 0;
	virtual void R48_004121D0() = 0;
	virtual void R49_004121D0() = 0;
	virtual void R50_004121D0() = 0;
	virtual void R51_004121D0() = 0;
	virtual void R52_004121D0() = 0;
	virtual void R53_004121D0() = 0;
	virtual void R54_004121D0() = 0;
	virtual void R55_004121D0() = 0;
	virtual void R56_004121D0() = 0;
	virtual void R57_004121D0() = 0;
	virtual void R58_004121D0() = 0;
	virtual void R59_004121D0() = 0;
	virtual void R60_004121D0() = 0;
	virtual void R61_004121D0() = 0;
	virtual void R62_004121D0() = 0;
	virtual void R63_004121D0() = 0;
	virtual void R64_004121D0() = 0;
	virtual void R65_004121D0() = 0;
	virtual void R66_004121D0() = 0;
	virtual void R67_004121D0() = 0;
	virtual void Q68_004121D0() = 0;   // +0x110
};
class cSimSubA_004121D0 : public cIGZUnknown
{
public:
	virtual void R03_004121D0() = 0;
	virtual void R04_004121D0() = 0;
	virtual void R05_004121D0() = 0;
	virtual void R06_004121D0() = 0;
	virtual void R07_004121D0() = 0;
	virtual void R08_004121D0() = 0;
	virtual void R09_004121D0() = 0;
	virtual void R10_004121D0() = 0;
	virtual void R11_004121D0() = 0;
	virtual cSimSubB_004121D0 *M12_004121D0(void *out) = 0;   // +0x30
};
class cISC4City_004121D0 : public cIGZUnknown
{
public:
	virtual void P03_004121D0() = 0;
	virtual void P04_004121D0() = 0;
	virtual void P05_004121D0() = 0;
	virtual void P06_004121D0() = 0;
	virtual void P07_004121D0() = 0;
	virtual void P08_004121D0() = 0;
	virtual void P09_004121D0() = 0;
	virtual void P10_004121D0() = 0;
	virtual void P11_004121D0() = 0;
	virtual void P12_004121D0() = 0;
	virtual void P13_004121D0() = 0;
	virtual void P14_004121D0() = 0;
	virtual void P15_004121D0() = 0;
	virtual void P16_004121D0() = 0;
	virtual void P17_004121D0() = 0;
	virtual void P18_004121D0() = 0;
	virtual void P19_004121D0() = 0;
	virtual void P20_004121D0() = 0;
	virtual void P21_004121D0() = 0;
	virtual void P22_004121D0() = 0;
	virtual void P23_004121D0() = 0;
	virtual void P24_004121D0() = 0;
	virtual void P25_004121D0() = 0;
	virtual void P26_004121D0() = 0;
	virtual void P27_004121D0() = 0;
	virtual void P28_004121D0() = 0;
	virtual void P29_004121D0() = 0;
	virtual void P30_004121D0() = 0;
	virtual void P31_004121D0() = 0;
	virtual void P32_004121D0() = 0;
	virtual void P33_004121D0() = 0;
	virtual void P34_004121D0() = 0;
	virtual void P35_004121D0() = 0;
	virtual void P36_004121D0() = 0;
	virtual void P37_004121D0() = 0;
	virtual void P38_004121D0() = 0;
	virtual void P39_004121D0() = 0;
	virtual void P40_004121D0() = 0;
	virtual void P41_004121D0() = 0;
	virtual void P42_004121D0() = 0;
	virtual void P43_004121D0() = 0;
	virtual void P44_004121D0() = 0;
	virtual void P45_004121D0() = 0;
	virtual void P46_004121D0() = 0;
	virtual void P47_004121D0() = 0;
	virtual void P48_004121D0() = 0;
	virtual void P49_004121D0() = 0;
	virtual void P50_004121D0() = 0;
	virtual void P51_004121D0() = 0;
	virtual void P52_004121D0() = 0;
	virtual void P53_004121D0() = 0;
	virtual void P54_004121D0() = 0;
	virtual void P55_004121D0() = 0;
	virtual void P56_004121D0() = 0;
	virtual void P57_004121D0() = 0;
	virtual void P58_004121D0() = 0;
	virtual void P59_004121D0() = 0;
	virtual void P60_004121D0() = 0;
	virtual void P61_004121D0() = 0;
	virtual void P62_004121D0() = 0;
	virtual void P63_004121D0() = 0;
	virtual void P64_004121D0() = 0;
	virtual void P65_004121D0() = 0;
	virtual void P66_004121D0() = 0;
	virtual void P67_004121D0() = 0;
	virtual void P68_004121D0() = 0;
	virtual void P69_004121D0() = 0;
	virtual void P70_004121D0() = 0;
	virtual cSimSubA_004121D0 *P71_004121D0() = 0;   // +0x11C
};
extern cISC4City_004121D0 *gCity_004121D0;   // 0x00B43CEC

class cSC4AdvisorCityPlanning_004121D0 : public cSC4AdvisorBase_004121D0
{
public:
	cSC4AdvisorCityPlanning_004121D0();                       // 0x00412100
	virtual ~cSC4AdvisorCityPlanning_004121D0();              // 0x00411E70

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x00411810
	virtual bool Init(int32_t id);                   // 0x004118C0
	virtual bool Shutdown();                         // 0x004119F0
	virtual bool Write(cIGZOStream_004121D0 &out);            // 0x00411C80
	virtual bool Read(cIGZIStream_004121D0 &in);              // 0x004123E0
	virtual uint32_t GetGZCLSID();                   // 0x00411800
	virtual bool DoMessage(cIGZMessage2_004121D0 *msg);       // 0x004121D0
	virtual void update_variables_004121D0();                 // 0x00412530

	void update_occupant_variables_004121D0();                // 0x00411BC0
	int32_t GetLandmarkCount_004121D0(int32_t key);           // 0x00411F10
	bool HasLandmark_004121D0(int32_t key);                   // 0x00411F50

protected:
	bool mC0;                                         // +0xC0
	int32_t mC4, mC8, mCC;                            // +0xC4 buildings, parks, recreation counts
	std::map<int32_t, int32_t> mD0;                   // +0xD0
};

struct cGZPersistResourceKey
{
	uint32_t type, group, instance;
	cGZPersistResourceKey() : type(0), group(0), instance(0) {}
};
class cISC4BuildingOccupant_004121D0 : public cIGZUnknown    // iid 0x87DDA3A9, the slot used here
{
public:
	virtual void vfn_0x0c_004121D0() = 0;
	virtual uint32_t GetBuildingType() = 0;           // +0x10
};
class cISC4BuildingDevelopmentSimulator_004121D0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004121D0() = 0; virtual void vfn_0x10_004121D0() = 0; virtual void vfn_0x14_004121D0() = 0; virtual void vfn_0x18_004121D0() = 0;
	virtual void vfn_0x1c_004121D0() = 0; virtual void vfn_0x20_004121D0() = 0; virtual void vfn_0x24_004121D0() = 0; virtual void vfn_0x28_004121D0() = 0;
	virtual void vfn_0x2c_004121D0() = 0; virtual void vfn_0x30_004121D0() = 0; virtual void vfn_0x34_004121D0() = 0;
	virtual bool GetBuildingKeyFromType(uint32_t buildingType, cGZPersistResourceKey &key) = 0;   // +0x38
};
extern cISC4BuildingDevelopmentSimulator_004121D0 *gBuildingDevelopmentSimulator_004121D0;   // 0x00B43D68

#pragma code_seg(".text$004121D0")
bool cSC4AdvisorCityPlanning_004121D0::DoMessage(cIGZMessage2_004121D0 *message2)
{
	cRZMessage2Standard_004121D0 *message = reinterpret_cast<cRZMessage2Standard_004121D0 *>(message2);
	int32_t type = message->GetType();
	switch (type)
	{
	case 0xCA8F3DB6:
		if (mBC & 1)
			update_occupant_variables_004121D0();
		mBC = 0;
		cSC4AdvisorBase_004121D0::DoMessage(message2);
		break;
	case 0x99EF1142:
	case 0x99EF1143:
		{
			cISC4SimpleOccupant_004121D0 *occupant = static_cast<cISC4SimpleOccupant_004121D0 *>(message->GetVoid1());
			if (occupant->GetType() == 0x278128A0)
			{
				if (type == (int32_t)0x99EF1142)
					++mC4;
				else
					--mC4;
				if (occupant->IsOccupantGroup(0x1006))
				{
					if (type == (int32_t)0x99EF1142)
						++mC8;
					else
						--mC8;
				}
				if (occupant->IsOccupantGroup(0x1006))
				{
					if (type == (int32_t)0x99EF1142)
						++mCC;
					else
						--mCC;
				}
				if (occupant->IsOccupantGroup(0x150A))
				{
					cRZAutoRefCount<cISC4BuildingOccupant_004121D0> building;
					cGZPersistResourceKey key;
					if (occupant->QueryInterface(0x87DDA3A9, building.AsPPVoid()))
					{
						cISC4BuildingDevelopmentSimulator_004121D0 *simulator = gBuildingDevelopmentSimulator_004121D0;
						if (simulator && simulator->GetBuildingKeyFromType(building->GetBuildingType(), key))
						{
							std::map<int32_t, int32_t>::iterator it = mD0.find(key.instance);
							if (type == (int32_t)0x99EF1143)
							{
								if (it != mD0.end())
									--it->second;
							}
							else
							{
								if (it == mD0.end())
									it = mD0.insert(std::pair<const int32_t, int32_t>(key.instance, 0)).first;
								++it->second;
							}
						}
					}
				}
				if (mBC == 0)
					PostAdvisorMessage_004121D0(0, 0);
				mBC |= 1;
				cSC4AdvisorBase_004121D0::DoMessage(message2);
			}
			break;
		}
	default:
		return cSC4AdvisorBase_004121D0::DoMessage(message2);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
