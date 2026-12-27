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
	cIGZString &CopyAssign_004169E0(const cIGZString &other);   // 0x0090E230 (non-virtual alias of operator=)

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


class cIGZIStream_004169E0;
class cIGZOStream_004169E0;

class cIGZCOM : public cIGZUnknown
{
public:
	virtual bool GetClassObject(uint32_t clsid, uint32_t iid, void **outPtr) = 0;
};
cIGZCOM *GZCOM();

class cIGZOStream_004169E0 : public cIGZUnknown
{
public:
	virtual void Flush() = 0;
	virtual bool SetSint8_004169E0(int8_t value) = 0;
	virtual bool SetUint8_004169E0(uint8_t value) = 0;
	virtual bool SetSint16_004169E0(int16_t value) = 0;
	virtual bool SetUint16_004169E0(uint16_t value) = 0;
	virtual bool SetSint32_004169E0(int32_t value) = 0;
	virtual bool SetUint32_004169E0(uint32_t value) = 0;
	virtual bool SetSint64_004169E0(int64_t value) = 0;
	virtual bool SetUint64_004169E0(uint64_t value) = 0;
	virtual bool SetFloat32_004169E0(float value) = 0;
	virtual bool SetFloat64_004169E0(double value) = 0;
	virtual bool SetRZCharStr_004169E0(const char *str) = 0;
	virtual bool SetGZStr_004169E0(const cIGZString &str) = 0;
	virtual bool SetGZSerializable_004169E0(const cIGZUnknown &data) = 0;
	virtual bool SetVoid_004169E0(const void *buffer, uint32_t size) = 0;
	virtual bool GetError() = 0;
};

class cIGZIStream_004169E0 : public cIGZUnknown
{
public:
	virtual bool Skip(uint32_t n) = 0;
	virtual bool GetSint8_004169E0(int8_t &v) = 0;
	virtual bool GetUint8_004169E0(uint8_t &v) = 0;
	virtual bool GetSint16_004169E0(int16_t &v) = 0;
	virtual bool GetUint16_004169E0(uint16_t &v) = 0;
	virtual bool GetSint32_004169E0(int32_t &v) = 0;
	virtual bool GetUint32_004169E0(uint32_t &v) = 0;
	virtual bool GetSint64_004169E0(int64_t &v) = 0;
	virtual bool GetUint64_004169E0(uint64_t &v) = 0;
	virtual bool GetFloat32_004169E0(float &v) = 0;
	virtual bool GetFloat64_004169E0(double &v) = 0;
	virtual bool GetRZCharStr_004169E0(char *p, uint32_t max) = 0;
	virtual bool GetGZStr_004169E0(cIGZString &s) = 0;
	virtual bool GetGZSerializable_004169E0(cIGZUnknown &s) = 0;
	virtual bool GetVoid_004169E0(void *p, uint32_t size) = 0;
	virtual bool GetError() = 0;
};

class cIGZSerializable_004169E0 : public cIGZUnknown
{
public:
	virtual bool Write(cIGZOStream_004169E0 &out) = 0;
	virtual bool Read(cIGZIStream_004169E0 &in) = 0;
	virtual uint32_t GetGZCLSID() = 0;
};

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)
struct sTextKey_004169E0
{
	int32_t a, b, c;
	sTextKey_004169E0() : a(0), b(0), c(0) {}
};

class cTextRefBase_004169E0 : public cRZString
{
public:
	cTextRefBase_004169E0();                  // 0x00603000 (vtable 0xA85478)
	cTextRefBase_004169E0(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	void GetKey_004169E0(sTextKey_004169E0 *key) const;   // 0x00602F70
	int32_t keyA, keyB, keyC;
};
// (vtable 0xA812F8; the constructor at 0x00417A30 takes a char*)
class cTextRef_004169E0 : public cTextRefBase_004169E0
{
public:
	cTextRef_004169E0() {}
	cTextRef_004169E0(const char *s);     // 0x00417A30
	virtual cIGZString &operator=(const cIGZString &other) { return CopyAssign_004169E0(other); }
};

extern const char *gTitleKey_004169E0;    // 0x00B07C68
extern const char *gMessageKey_004169E0;  // 0x00B07C64

class cISC4AdviceSubject_004169E0;
// interface cISC4Advice_004169E0 (0x8A09F5F5), method order as in the vtable at 0x00A808B8
class cISC4Advice_004169E0 : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual bool Clone_004169E0(cISC4Advice_004169E0 **out) = 0;
	virtual int32_t GetMood_004169E0() = 0;
	virtual int32_t GetPriority_004169E0() = 0;
	virtual bool GetTrigger_004169E0() = 0;
	virtual cIGZString *GetTriggerString_004169E0() = 0;
	virtual int32_t GetGUID_004169E0() = 0;
	virtual int32_t GetAdvisorID_004169E0() = 0;
	virtual int32_t SetAdvisorID_004169E0(int32_t id) = 0;
	virtual int32_t GetSessionID_004169E0() = 0;
	virtual bool SetFlags_004169E0(int32_t flags, bool on) = 0;
	virtual bool CheckFlags_004169E0(int32_t flags) = 0;
	virtual int32_t GetFrequencyInDays_004169E0() = 0;
	virtual int32_t GetTimeOutInDays_004169E0() = 0;
	virtual cIGZString *GetTextTitle_004169E0() = 0;
	virtual int32_t GetTextTitleGUID_004169E0() = 0;
	virtual cIGZString *GetTextMessage_004169E0() = 0;
	virtual int32_t GetTextMessageGUID_004169E0() = 0;
	virtual bool DoLink_004169E0(const cIGZString &name) = 0;
	virtual void NotifyGlobalEffectTriggerChanged_004169E0() = 0;
	virtual bool SetEventSubject_004169E0(cISC4AdviceSubject_004169E0 *subject) = 0;
	virtual cISC4AdviceSubject_004169E0 *GetEventSubject_004169E0() = 0;
	virtual int32_t GetEventID_004169E0() = 0;
	virtual int32_t GetCommandID_004169E0() = 0;
	virtual bool UpdateText_004169E0() = 0;
};


// ---- cSC4Advisor_004169E0 (Mac: cSC4Advisor_004169E0, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase_004169E0 (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor_004169E0 (0xA811B0), +0xC cIGZSerializable_004169E0
// (0xA81194), +0x10 cIGZMessageTarget_004169E0 (0xA81184), members from +0x14.
#include <map>
#include <list>


// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)
template <class T> class cAdvRef_004169E0
{
public:
	cAdvRef_004169E0() : p(0) {}
	cAdvRef_004169E0(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cAdvRef_004169E0(const cAdvRef_004169E0 &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cAdvRef_004169E0()
	{
		if (p)
			p->Release();
	}
	cAdvRef_004169E0 &operator=(const cAdvRef_004169E0 &o)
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

class cIGZMessage2_004169E0;
class cIGZMessageTarget_004169E0 : public cIGZUnknown
{
public:
	virtual bool DoMessage(cIGZMessage2_004169E0 *msg) = 0;
};

class cRZMessage2Standard_004169E0 : public cIGZUnknown
{
public:
	cRZMessage2Standard_004169E0();                    // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	char pad_0x4[0x2c - 4];
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType_004169E0(uint32_t type);                 // +0x14
	virtual bool OpEq_004169E0(const cRZMessage2Standard_004169E0 &other) const;
	virtual bool OpLess_004169E0(const cRZMessage2Standard_004169E0 &other) const;
	virtual bool GetHasData1_004169E0() const;
	virtual uint32_t GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1_004169E0(uint32_t data);                // +0x2C
	virtual void SetVoid1_004169E0(void *data);
	virtual bool GetHasData2_004169E0() const;
	virtual uint32_t GetData2() const;
	virtual void *GetVoid2_004169E0() const;
	virtual void SetData2_004169E0(uint32_t data);                // +0x40
	virtual void SetVoid2_004169E0(void *data);
	virtual bool GetHasData3_004169E0() const;
	virtual uint32_t GetData3() const;
	virtual void *GetVoid3_004169E0() const;
	virtual void SetData3_004169E0(uint32_t data);
	virtual void SetVoid3_004169E0(void *data);
	virtual bool GetHasData4_004169E0() const;
	virtual uint32_t GetData4_004169E0() const;
	virtual void *GetVoid4_004169E0() const;
	virtual void SetData4_004169E0(uint32_t data);
	virtual void SetVoid4_004169E0(void *data);
	virtual bool GetHasString_004169E0() const;
	virtual bool GetString_004169E0(uint32_t iid, void **outPtr);
	virtual void SetString_004169E0(cIGZString *str);
	virtual bool GetHasIGZUnknown_004169E0() const;
	virtual cIGZUnknown *GetIGZUnknown();
	virtual void SetIGZUnknown_004169E0(cIGZUnknown *unknown);    // +0x84
};

class cIGZMessageServer2_004169E0 : public cIGZUnknown
{
public:
	virtual bool MessageSend_004169E0(cRZMessage2Standard_004169E0 *msg) = 0;
	virtual bool MessagePost_004169E0(cRZMessage2Standard_004169E0 *msg, bool pushFront) = 0;
	virtual bool AddNotification_004169E0(cIGZMessageTarget_004169E0 *target, uint32_t msgType) = 0;
	virtual bool RemoveNotification_004169E0(cIGZMessageTarget_004169E0 *target, uint32_t msgType) = 0;
	virtual void GeneralMessagePostToTarget_004169E0(cRZMessage2Standard_004169E0 *msg, cIGZMessageTarget_004169E0 *target) = 0;
};
extern cIGZMessageServer2_004169E0 *gMessageServer_004169E0;   // 0x00B43CCC
void __cdecl WriteObjectRef_004169E0(cIGZOStream_004169E0 *out, cIGZUnknown *object);   // 0x005D99A0

class cISC4AdvisorSubjectI_004169E0;
class cISC4Advisor_004169E0 : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual int32_t GetID() const = 0;
	virtual cTextRef_004169E0 *GetName_004169E0() const = 0;
	virtual void SetName_004169E0(const cIGZString &name) = 0;
	virtual cTextRef_004169E0 *GetPersonalName_004169E0() const = 0;
	virtual void SetPersonalName_004169E0(const cIGZString &name) = 0;
	virtual void *GetCurrentAdvices_004169E0() const = 0;
	virtual void *GetCurrentAdvices_004169E0() = 0;
	virtual cISC4Advice_004169E0 *GetAdviceByGUID_004169E0(int32_t guid) = 0;
	virtual cISC4Advice_004169E0 *GetAdviceBySessionID_004169E0(int32_t sessionID) const = 0;
	virtual bool Simulate_004169E0(int32_t mode) = 0;
	virtual int32_t GetHeadAnimCount_004169E0(bool gender) = 0;
	virtual bool SetHeadAnim_004169E0(bool gender, int32_t anim) = 0;
	virtual int32_t GetHeadAnimID_004169E0(int32_t index) = 0;
	virtual bool PushEvent(int32_t guid, cIGZUnknown *subject) = 0;
	virtual bool CommandWouldTrigger_004169E0(uint32_t commandID) = 0;
	virtual bool RetireAdvice_004169E0(cISC4Advice_004169E0 *advice) = 0;

	bool InitBase_004169E0(int32_t id);               // 0x00410100 (non-virtual alias of cSC4Advisor_004169E0::Init, for calls)
	bool ShutdownBase_004169E0();                     // 0x0040ED30 (non-virtual alias of cSC4Advisor_004169E0::Shutdown, for calls)
};

// the entries of the current-advice list (16 bytes)
struct sAdviceEntry_004169E0
{
	cAdvRef_004169E0<cISC4Advice_004169E0> advice;
	int32_t f4, f8, fc;
};

class cISC4Simulator_004169E0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_004169E0() = 0; virtual void S06_004169E0() = 0;
	virtual class cICalendar_004169E0 *GetSimDate_004169E0() = 0;         // +0x1C
};
class cICalendar_004169E0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_004169E0() = 0; virtual void S06_004169E0() = 0;
	virtual void S07_004169E0() = 0; virtual void S08() = 0; virtual void S09_004169E0() = 0; virtual void S10_004169E0() = 0;
	virtual void S11_004169E0() = 0; virtual void S12() = 0; virtual void S13_004169E0() = 0; virtual void S14_004169E0() = 0;
	virtual void S15_004169E0() = 0; virtual void S16() = 0; virtual void S17_004169E0() = 0; virtual void S18() = 0;
	virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0;
	virtual void S23() = 0; virtual void S24() = 0; virtual void S25() = 0;
	virtual int32_t GetDay_004169E0() = 0;                   // +0x68
};
extern cISC4Simulator_004169E0 *gSimulator_004169E0;   // 0x00B43D5C
class cISC4AdviceSubjectX_004169E0;
class cAdvSysI_004169E0 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool AddAdvisor_004169E0(cISC4Advisor_004169E0 *a) = 0;
	virtual bool RemoveAdvisor_004169E0(int32_t id) = 0;
	virtual cISC4Advisor_004169E0 *GetAdvisor_004169E0(int32_t id) = 0;
	virtual void *GetAdvisors_004169E0() = 0;
	virtual intptr_t GetRandom_004169E0() = 0;
	virtual void *GetScriptingContext_004169E0() = 0;
	virtual bool DoLink_004169E0(const cIGZString &s) = 0;
	virtual bool SetGlobalValue(const char *name, double value) = 0;                      // +0x34
	virtual bool SetGlobalValue(const char *name, cIGZString *value) = 0;
	virtual bool SetLocalValue_004169E0(const char *name, double value, void *subject) = 0;
	virtual bool PushEvent(int32_t evt, void *subject) = 0;
	virtual bool SubscribeToEvent_004169E0(int32_t evt, cISC4Advisor_004169E0 *advisor) = 0;
	virtual bool UnsubscribeFromEvent_004169E0(int32_t evt, cISC4Advisor_004169E0 *advisor) = 0;   // +0x44
};
extern cAdvSysI_004169E0 *gAdvisorSys_004169E0;   // 0x00B207C0

struct cAdviceLess_004169E0
{
	bool operator()(const cAdvRef_004169E0<cISC4Advice_004169E0> &a, const cAdvRef_004169E0<cISC4Advice_004169E0> &b) const;   // 0x0040D990
};

class cSC4Advisor_004169E0 : public cRZUnknown, public cISC4Advisor_004169E0, public cIGZSerializable_004169E0, public cIGZMessageTarget_004169E0
{
public:
	cSC4Advisor_004169E0();                           // 0x0040FEA0
	virtual ~cSC4Advisor_004169E0();                  // 0x0040F250

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual int32_t GetID() const;
	virtual cTextRef_004169E0 *GetName_004169E0() const;
	virtual void SetName_004169E0(const cIGZString &name);
	virtual cTextRef_004169E0 *GetPersonalName_004169E0() const;
	virtual void SetPersonalName_004169E0(const cIGZString &name);
	virtual void *GetCurrentAdvices_004169E0() const;
	virtual void *GetCurrentAdvices_004169E0();
	virtual cISC4Advice_004169E0 *GetAdviceByGUID_004169E0(int32_t guid);
	virtual cISC4Advice_004169E0 *GetAdviceBySessionID_004169E0(int32_t sessionID) const;
	virtual bool Simulate_004169E0(int32_t mode);
	virtual int32_t GetHeadAnimCount_004169E0(bool gender);
	virtual bool SetHeadAnim_004169E0(bool gender, int32_t anim);
	virtual int32_t GetHeadAnimID_004169E0(int32_t index);
	virtual bool PushEvent(int32_t guid, cIGZUnknown *subject);
	virtual bool CommandWouldTrigger_004169E0(uint32_t commandID);
	virtual bool RetireAdvice_004169E0(cISC4Advice_004169E0 *advice);

	virtual bool Write(cIGZOStream_004169E0 &out);
	virtual bool Read(cIGZIStream_004169E0 &in);
	virtual uint32_t GetGZCLSID();

	virtual bool DoMessage(cIGZMessage2_004169E0 *msg);

	virtual void simulate_day_004169E0();             // Mac names
	virtual void simulate_day_events_004169E0();
	virtual void simulate_month_004169E0();

	void PostAdvisorMessage_004169E0(uint32_t a, uint32_t b);   // 0x0040D910 (inferred name)
	void OnAdviceActivation_004169E0(sAdviceEntry_004169E0 *entry);     // 0x0040DF20 (Mac: on_advice_activation)
	void OnAdviceDeactivation_004169E0(sAdviceEntry_004169E0 *entry);   // 0x0040DF90 (Mac: on_advice_deactivation)
	void SimulateDayBase_004169E0();                  // 0x0040F460 (non-virtual alias of simulate_day_004169E0, for calls)

protected:
	int32_t m14;                              // +0x14
	cTextRef_004169E0 mName;                           // +0x18
	cTextRef_004169E0 mPersonalName;                   // +0x38
	int32_t m58, mDay, mID, mCursor, m68;     // +0x58 .. +0x68 (+0x5C = current day, +0x60 = id)
	std::map<uint32_t, int32_t> m6c;          // +0x6C
	std::map<cAdvRef_004169E0<cISC4Advice_004169E0>, int32_t, cAdviceLess_004169E0> mPending;   // +0x78
	std::vector<sAdviceEntry_004169E0> mAdvices;       // +0x84
	int32_t mHeadIndex;                       // +0x90
	bool mHeadGender;                         // +0x94
	std::vector<int32_t> mHeads0;             // +0x98
	std::vector<int32_t> mHeads1;             // +0xA4
	std::list<std::pair<int32_t, cAdvRef_004169E0<cIGZUnknown> > > mB0;   // +0xB0
	bool mB4;                                 // +0xB4
};



// (stand-in for the cISC4Advisor_004169E0 sub-object, to call cSC4Advisor_004169E0's secondary-vtable
// functions with the adjusted this pointer, as the original's qualified calls do)
struct sAdvisorIface_004169E0
{
	bool InitBase_004169E0(int32_t id);               // 0x00410100
	bool ShutdownBase_004169E0();                     // 0x0040ED30
};

// the derived advisor class (Mac name: cSC4AdvisorBase_004169E0; vtable 0xA812CC)
class cSC4AdvisorBase_004169E0 : public cSC4Advisor_004169E0
{
public:
	cSC4AdvisorBase_004169E0();                       // 0x0040FFF0
	virtual ~cSC4AdvisorBase_004169E0();              // 0x0040FCC0

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool DoMessage(cIGZMessage2_004169E0 *msg);
	virtual void simulate_day_004169E0();
	virtual void simulate_month_004169E0();
	virtual void update_variables_004169E0();

protected:
	bool mB8;                                 // +0xB8
	bool mB9;                                 // +0xB9
	int32_t mBC;                              // +0xBC
};

class cISC4SimpleOccupant_004169E0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_004169E0() = 0; virtual void vfn_0x10_004169E0() = 0; virtual void vfn_0x14_004169E0() = 0; virtual void vfn_0x18_004169E0() = 0;
	virtual uint32_t GetType() = 0;                     // +0x1C
};
// interface 0x6A26D050 of the advice subject (clsid 0x6A26D049); names inferred from the arguments
class cISC4AdviceSubject_004169E0 : public cIGZUnknown
{
public:
	virtual void SetLocation(float x, float z) = 0;     // +0x0C
	virtual void vfn_0x10_004169E0() = 0; virtual void vfn_0x14_004169E0() = 0; virtual void vfn_0x18_004169E0() = 0;
	virtual void SetObject(cIGZUnknown *object) = 0;    // +0x1C
};
class cISC4DisasterManagerBase_004169E0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_004169E0() = 0; virtual void vfn_0x10_004169E0() = 0;
	virtual uint32_t GetDisasterType() = 0;             // +0x14 (name inferred)
};
class cISC4DisasterInstance_004169E0 : public cIGZUnknown        // 0x22223BA4
{
public:
	virtual void vfn_0x0C_004169E0() = 0;
	virtual cISC4DisasterManagerBase_004169E0 *GetManager() const = 0;   // +0x10
};
class cISC4DisasterInstanceFire_004169E0 : public cIGZUnknown    // 0x49B43F58
{
public:
	virtual void vfn_0x0C_004169E0() = 0; virtual void vfn_0x10_004169E0() = 0; virtual void vfn_0x14_004169E0() = 0; virtual void vfn_0x18_004169E0() = 0;
	virtual void vfn_0x1C_004169E0() = 0; virtual void vfn_0x20_004169E0() = 0; virtual void vfn_0x24_004169E0() = 0; virtual void vfn_0x28_004169E0() = 0;
	virtual void vfn_0x2C_004169E0() = 0; virtual void vfn_0x30_004169E0() = 0; virtual void vfn_0x34_004169E0() = 0;
	virtual int32_t GetCause() = 0;                     // +0x38 (name inferred)
};
struct sDisasterReport_004169E0
{
	uint32_t damagedBuildings;
	int32_t pad_0x04;
	int64_t damageCost;
	char pad_0x10[0x4c];
	float fireEffectiveness;                            // +0x5C
	float policeEffectiveness;                          // +0x60
};
class cISC4DisasterLayer_004169E0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_004169E0() = 0; virtual void vfn_0x10_004169E0() = 0; virtual void vfn_0x14_004169E0() = 0; virtual void vfn_0x18_004169E0() = 0;
	virtual void vfn_0x1C_004169E0() = 0; virtual void vfn_0x20_004169E0() = 0; virtual void vfn_0x24_004169E0() = 0; virtual void vfn_0x28_004169E0() = 0;
	virtual void vfn_0x2C_004169E0() = 0; virtual void vfn_0x30_004169E0() = 0; virtual void vfn_0x34_004169E0() = 0; virtual void vfn_0x38_004169E0() = 0;
	virtual void vfn_0x3C_004169E0() = 0; virtual void vfn_0x40_004169E0() = 0; virtual void vfn_0x44_004169E0() = 0;
	virtual sDisasterReport_004169E0 *GetDisasterCost() = 0;           // +0x48 (name inferred)
};
class cISC4City_004169E0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_004169E0(); virtual void vfn_0x10_004169E0(); virtual void vfn_0x14_004169E0(); virtual void vfn_0x18_004169E0();
	virtual void vfn_0x1C_004169E0(); virtual void vfn_0x20_004169E0(); virtual void vfn_0x24_004169E0(); virtual void vfn_0x28_004169E0();
	virtual void vfn_0x2C_004169E0(); virtual void vfn_0x30_004169E0(); virtual void vfn_0x34_004169E0(); virtual void vfn_0x38_004169E0();
	virtual void vfn_0x3C_004169E0(); virtual void vfn_0x40_004169E0(); virtual void vfn_0x44_004169E0(); virtual void vfn_0x48_004169E0();
	virtual void vfn_0x4C_004169E0(); virtual void vfn_0x50_004169E0(); virtual void vfn_0x54_004169E0(); virtual void vfn_0x58_004169E0();
	virtual void vfn_0x5C_004169E0(); virtual void vfn_0x60_004169E0(); virtual void vfn_0x64_004169E0(); virtual void vfn_0x68_004169E0();
	virtual void vfn_0x6C_004169E0(); virtual void vfn_0x70_004169E0(); virtual void vfn_0x74_004169E0(); virtual void vfn_0x78_004169E0();
	virtual void vfn_0x7C_004169E0(); virtual void vfn_0x80_004169E0(); virtual void vfn_0x84_004169E0(); virtual void vfn_0x88_004169E0();
	virtual void vfn_0x8C_004169E0(); virtual void vfn_0x90_004169E0(); virtual void vfn_0x94_004169E0(); virtual void vfn_0x98_004169E0();
	virtual void vfn_0x9C_004169E0(); virtual void vfn_0xA0_004169E0(); virtual void vfn_0xA4_004169E0(); virtual void vfn_0xA8_004169E0();
	virtual void vfn_0xAC_004169E0(); virtual void vfn_0xB0_004169E0(); virtual void vfn_0xB4_004169E0(); virtual void vfn_0xB8_004169E0();
	virtual void vfn_0xBC_004169E0(); virtual void vfn_0xC0_004169E0(); virtual void vfn_0xC4_004169E0(); virtual void vfn_0xC8_004169E0();
	virtual void vfn_0xCC_004169E0(); virtual void vfn_0xD0_004169E0(); virtual void vfn_0xD4_004169E0(); virtual void vfn_0xD8_004169E0();
	virtual void vfn_0xDC_004169E0(); virtual void vfn_0xE0_004169E0(); virtual void vfn_0xE4_004169E0(); virtual void vfn_0xE8_004169E0();
	virtual void vfn_0xEC_004169E0(); virtual void vfn_0xF0_004169E0(); virtual void vfn_0xF4_004169E0(); virtual void vfn_0xF8_004169E0();
	virtual void vfn_0xFC_004169E0(); virtual void vfn_0x100_004169E0(); virtual void vfn_0x104_004169E0(); virtual void vfn_0x108_004169E0();
	virtual void vfn_0x10C_004169E0(); virtual void vfn_0x110_004169E0(); virtual void vfn_0x114_004169E0(); virtual void vfn_0x118_004169E0();
	virtual void vfn_0x11C_004169E0();
	virtual cISC4DisasterLayer_004169E0 *GetDisasterLayer();   // +0x120
};
extern cISC4City_004169E0 *gCity_004169E0;                                // 0x00B43CEC
uint32_t CombineGuids_004177B0_004169E0(uint32_t a, uint32_t b);

class cSC4AdvisorSafety_004169E0 : public cSC4AdvisorBase_004169E0
{
public:
	virtual bool DoMessage(cIGZMessage2_004169E0 *msg);
	void update_occupant_variables_004169E0();                   // 0x00416030
private:
	bool mC0;
	bool mFireReported;                                 // +0xC1
	bool mRiotReported;                                 // +0xC2
	bool mDisasterSeen;                                 // +0xC3
};

#pragma code_seg(".text$004169E0")
bool cSC4AdvisorSafety_004169E0::DoMessage(cIGZMessage2_004169E0 *msg2)
{
	cRZMessage2Standard_004169E0 *msg = reinterpret_cast<cRZMessage2Standard_004169E0 *>(msg2);
	cAdvSysI_004169E0 *system = gAdvisorSys_004169E0;
	// Case order is inferred: the original expands AsPPVoid only in the fire and police strike cases, which it does
	// when these two come first. The compiler lays the cases out by value, so the listing does not show the order.
	switch (msg->GetType())
	{
	case 0x68F54CE1:
	{
		system->SetGlobalValue("g_fire_strike", 1.0);
		cRZAutoRefCount<cISC4AdviceSubject_004169E0> subject;
		GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
		subject->SetObject(msg->GetIGZUnknown());
		system->PushEvent(0x0A31A314, subject);
		break;
	}
	case 0x68F54CE2:
		system->SetGlobalValue("g_fire_strike", 0.0);
		system->PushEvent(0x6A31A319, 0);
		break;
	case 0xA8DAF511:
	{
		system->SetGlobalValue("g_police_strike", 1.0);
		cRZAutoRefCount<cISC4AdviceSubject_004169E0> subject;
		GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
		subject->SetObject(msg->GetIGZUnknown());
		system->PushEvent(0x6A31A2FE, subject);
		break;
	}
	case 0xA8DAF512:
		system->SetGlobalValue("g_police_strike", 0.0);
		system->PushEvent(0x8A31A303, 0);
		break;
	case 0x69247DC4:
		system->SetGlobalValue("g_transit_strike", 1.0);
		system->PushEvent(0x69247DC4, 0);
		break;
	case 0x69247DC5:
		system->SetGlobalValue("g_transit_strike", 0.0);
		system->PushEvent(0x69247DC5, 0);
		break;
	case 0x077ACCD2:
	{
		int32_t onStrike = msg->GetData2() != 0;
		system->SetGlobalValue("g_health_strike", onStrike);
		cRZAutoRefCount<cISC4AdviceSubject_004169E0> subject;
		if (onStrike)
		{
			GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
			subject->SetObject(msg->GetIGZUnknown());
		}
		system->PushEvent(onStrike ? 0xAA60FACA : 0x2A60FACF, subject);
		break;
	}
	case 0x077ACCD0:
	{
		int32_t onStrike = msg->GetData2() != 0;
		system->SetGlobalValue("g_school_strike", onStrike);
		cRZAutoRefCount<cISC4AdviceSubject_004169E0> subject;
		if (onStrike)
		{
			GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
			subject->SetObject(msg->GetIGZUnknown());
		}
		system->PushEvent(onStrike ? 0xEA60FABF : 0x2A60FAC7, subject);
		break;
	}
	case 0xCA1B1E64:
	{
		cRZAutoRefCount<cIGZUnknown> object(msg->GetIGZUnknown());
		cRZAutoRefCount<cISC4DisasterInstance_004169E0> disaster;
		if (object && object->QueryInterface(0x22223BA4, (void **)&disaster.p))
		{
			system->SetGlobalValue("g_disasters_in_progress", 1.0);
			cRZAutoRefCount<cISC4AdviceSubject_004169E0> subject;
			GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
			uint32_t disasterType = disaster->GetManager()->GetDisasterType();
			uint32_t event = CombineGuids_004177B0_004169E0(0xCA1B1E64, disasterType);
			subject->SetLocation((float)msg->GetData2(), (float)msg->GetData3());
			bool isFire = disasterType == 0x621CDA33;
			system->SetGlobalValue("g_disasters_fire_started", isFire ? 1.0f : 0.0f);
			system->SetGlobalValue("g_disasters_fire_ended", 0.0);
			if (isFire)
			{
				mFireReported = true;
				cRZAutoRefCount<cISC4DisasterInstanceFire_004169E0> fire;
				disaster->QueryInterface(0x49B43F58, fire.AsPPVoid());
				system->SetGlobalValue("g_disasters_fire_cause_arson", 0.0);
				system->SetGlobalValue("g_disasters_fire_cause_effects", 0.0);
				system->SetGlobalValue("g_disasters_fire_cause_flammability", 0.0);
				switch (fire->GetCause())
				{
				case 2:
					system->SetGlobalValue("g_disasters_fire_cause_arson", 1.0);
					break;
				case 4:
					system->SetGlobalValue("g_disasters_fire_cause_effects", 1.0);
					mDisasterSeen = true;
					break;
				case 5:
					system->SetGlobalValue("g_disasters_fire_cause_flammability", 1.0);
					break;
				case 1:
					mDisasterSeen = true;
					break;
				case 3:
					mDisasterSeen = true;
					break;
				}
			}
			bool isRiot = disasterType == 0xCA380B06;
			if (isRiot)
				mRiotReported = true;
			system->SetGlobalValue("g_disasters_riot_started", isRiot ? 1.0f : 0.0f);
			system->SetGlobalValue("g_disasters_riot_ended", 0.0);
			if (!mDisasterSeen && !isFire && !isRiot && disasterType != 0x4A1332E8)
				mDisasterSeen = true;
			if (!mDisasterSeen)
				system->PushEvent(event, subject);
			else
			{
				uint32_t secondaryEvent = CombineGuids_004177B0_004169E0(0xCC3298DC, disasterType);
				system->PushEvent(secondaryEvent, subject);
			}
		}
		if (!mDisasterSeen)
			system->PushEvent(0xCA3C0412, 0);
		break;
	}
	case 0xAA1B2002:
	{
		// read again here: the original loads the global a second time in this case
		cAdvSysI_004169E0 *system = gAdvisorSys_004169E0;
		sDisasterReport_004169E0 *report = gCity_004169E0->GetDisasterLayer()->GetDisasterCost();
		if (report)
		{
			double damagedBuildings = report->damagedBuildings;   // read before the first call, kept in its own slot
			system->SetGlobalValue("g_disasters_in_progress", 0.0);
			system->SetGlobalValue("g_disasters_damage_building_count", damagedBuildings);
			system->SetGlobalValue("g_disasters_damage_cost", (double)report->damageCost);
			system->SetGlobalValue("g_disasters_police_dispatch_effectiveness", report->policeEffectiveness * 100.0f);
			system->SetGlobalValue("g_disasters_fire_dispatch_effectiveness", report->fireEffectiveness * 100.0f);
			if (mFireReported)
			{
				system->SetGlobalValue("g_disasters_fire_ended", 1.0);
				system->SetGlobalValue("g_disasters_fire_started", 0.0);
			}
			if (mRiotReported)
			{
				system->SetGlobalValue("g_disasters_riot_ended", 1.0);
				system->SetGlobalValue("g_disasters_riot_started", 0.0);
			}
			mFireReported = false;
			mRiotReported = false;
		}
		system->PushEvent(0xAA31A2F7, 0);
		mDisasterSeen = false;
		break;
	}
	case 0x2A614891:
	{
		cIGZUnknown *object = msg->GetIGZUnknown();
		if (object)
		{
			cRZAutoRefCount<cISC4AdviceSubject_004169E0> subject;
			GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
			system->SetGlobalValue("g_jailbreak", 1.0);
			subject->SetObject(object);
			system->PushEvent(0xCA616650, subject);
		}
		break;
	}
	case 0x2A614892:
	{
		cIGZUnknown *object = msg->GetIGZUnknown();
		if (object)
		{
			cRZAutoRefCount<cISC4AdviceSubject_004169E0> subject;
			GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
			system->SetGlobalValue("g_jailbreak", 0.0);
			subject->SetObject(object);
			system->PushEvent(0x6A61665A, subject);
		}
		break;
	}
	case 0xAA667CE2:
	{
		cIGZUnknown *object = msg->GetIGZUnknown();
		if (object)
		{
			cRZAutoRefCount<cISC4AdviceSubject_004169E0> subject;
			GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
			subject->SetObject(object);
			system->PushEvent(0x2A667FC3, subject);
		}
		break;
	}
	case 0xAA552F77:
	{
		cRZAutoRefCount<cISC4AdviceSubject_004169E0> subject;
		GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
		subject->SetObject(msg->GetIGZUnknown());
		system->PushEvent(0xAA552F77, subject);
		break;
	}
	case 0xEA1F0DCD:
	{
		cRZAutoRefCount<cISC4AdviceSubject_004169E0> subject;
		GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
		subject->SetLocation((float)msg->GetData1(), (float)msg->GetData2());
		if (!mDisasterSeen)
			system->PushEvent(0x4A31CF15, subject);
		break;
	}
	case 0x99EF1142:
	case 0x99EF1143:
		if (static_cast<cISC4SimpleOccupant_004169E0 *>(msg->GetVoid1())->GetType() == 0x278128A0)
		{
			if (mBC == 0)
				PostAdvisorMessage_004169E0(0, 0);
			mBC |= 1;
		}
		cSC4AdvisorBase_004169E0::DoMessage(msg2);
		break;
	case 0xCA8F3DB6:
		if (mBC & 1)
			update_occupant_variables_004169E0();
		mBC = 0;
		cSC4AdvisorBase_004169E0::DoMessage(msg2);
		break;
	case 0xCA8DCDB4:
	{
		uint32_t kind = msg->GetData1();
		uint32_t count = msg->GetData2();
		if (msg->GetIGZUnknown())
		{
			switch (kind)
			{
			case 0:
				if (count > 2)
					system->PushEvent(0xCA3FCEFA, 0);
				break;
			case 1:
				if (count > 2)
					system->PushEvent(0xCA3FCEF4, 0);
				break;
			}
		}
		break;
	}
	default:
		return cSC4AdvisorBase_004169E0::DoMessage(msg2);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
