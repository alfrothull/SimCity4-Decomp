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
#include "cIGZIStream.h"
#include "cIGZMessageTarget.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cISC4Advice.h"
class __declspec(novtable) cIGZUnknownNV_00413EE0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};

class __declspec(novtable) cIGZString_00413EE0 : public cIGZUnknownNV_00413EE0
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString_00413EE0 *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString_00413EE0 &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString_00413EE0 &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString_00413EE0 &operator=(const cIGZString_00413EE0 &other) = 0;
	virtual void Copy(const cIGZString_00413EE0 &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString_00413EE0 &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString_00413EE0 &Append(const cIGZString_00413EE0 &src) = 0;
	virtual cIGZString_00413EE0 &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString_00413EE0 &Insert(uint32_t position, const cIGZString_00413EE0 &src) = 0;
	virtual cIGZString_00413EE0 &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString_00413EE0 &Replace(uint32_t position, const cIGZString_00413EE0 &src) = 0;
	virtual cIGZString_00413EE0 &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString_00413EE0 &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString_00413EE0 &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual cIGZString_00413EE0 &Sprintf(const char *format, ...) = 0;
};

// --- cRZString_00413EE0 (work/w2_rzstring_v5.h)
class cRZString_00413EE0 : public cIGZString_00413EE0, public std::string
{
public:
	cRZString_00413EE0() : refCount(0) {}
	// (with its default arguments, also the copy constructor)
	cRZString_00413EE0(const cRZString_00413EE0 &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString_00413EE0(const char *src) : std::string(src), refCount(0) {}
	cRZString_00413EE0(const char *src, uint32_t length);
	cRZString_00413EE0(const cIGZString_00413EE0 &src);
	cRZString_00413EE0(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString_00413EE0(const std::string &src);
	cRZString_00413EE0 &operator=(const cRZString_00413EE0 &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString_00413EE0() {}

	void MakeLower();
	cIGZString_00413EE0 &CopyAssign(const cIGZString_00413EE0 &other);   // 0x0090E230 (non-virtual alias of operator=)

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString_00413EE0 *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString_00413EE0 &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString_00413EE0 &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString_00413EE0 &operator=(const cIGZString_00413EE0 &other);
	virtual void Copy(const cIGZString_00413EE0 &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString_00413EE0 &Append(const char *src, uint32_t srcLen);
	virtual cIGZString_00413EE0 &Append(const cIGZString_00413EE0 &src);
	virtual cIGZString_00413EE0 &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString_00413EE0 &Insert(uint32_t position, const cIGZString_00413EE0 &src);
	virtual cIGZString_00413EE0 &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString_00413EE0 &Replace(uint32_t position, const cIGZString_00413EE0 &src);
	virtual cIGZString_00413EE0 &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString_00413EE0 &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString_00413EE0 &needle, uint32_t position, bool caseSensitive) const;
	virtual cIGZString_00413EE0 &Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString_00413EE0 plus a three-word key (class derived_00413EE0 from cRZString_00413EE0,
// vtable 0x00A812F8; constructor at 0x00417A30)
struct sTextKey_00413EE0
{
	int32_t a, b, c;
	sTextKey_00413EE0() : a(0), b(0), c(0) {}
};

class cTextRefBase_00413EE0 : public cRZString_00413EE0
{
public:
	cTextRefBase_00413EE0();                  // 0x00603000 (vtable 0xA85478)
	cTextRefBase_00413EE0(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	void GetKey(sTextKey_00413EE0 *key) const;   // 0x00602F70
	int32_t keyA, keyB, keyC;
};
// (vtable 0xA812F8; the constructor at 0x00417A30 takes a char*)
class cTextRef_00413EE0 : public cTextRefBase_00413EE0
{
public:
	cTextRef_00413EE0() {}
	cTextRef_00413EE0(const char *s);     // 0x00417A30
	virtual cIGZString_00413EE0 &operator=(const cIGZString_00413EE0 &other) { return CopyAssign(other); }
};

// interface cISC4Advice_00413EE0 (0x8A09F5F5), method order as in the vtable at 0x00A808B8
// ---- cSC4Advisor_00413EE0 (Mac: cSC4Advisor_00413EE0, 0x40D380-0x411000) and its derived_00413EE0 class
// cSC4AdvisorBase_00413EE0 (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor_00413EE0 (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget (0xA81184), members from +0x14.
#include <map>
#include <list>

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)
template <class T_00413EE0> class cAdvRef_00413EE0
{
public:
	cAdvRef_00413EE0() : p(0) {}
	cAdvRef_00413EE0(T_00413EE0 *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cAdvRef_00413EE0(const cAdvRef_00413EE0 &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cAdvRef_00413EE0()
	{
		if (p)
			p->Release();
	}
	cAdvRef_00413EE0 &operator=(const cAdvRef_00413EE0 &o)
	{
		if (&o != this)
		{
			T_00413EE0 *q = o.p;
			T_00413EE0 *old = p;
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
	T_00413EE0 *operator->() const { return p; }
	operator T_00413EE0 *() const { return p; }
	void **AsPPVoid()
	{
		if (p)
		{
			T_00413EE0 *old = p;
			p = 0;
			old->Release();
		}
		return (void **)&p;
	}
	T_00413EE0 *p;
};

class cGZMessage;

class cISC4Advisor_00413EE0 : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual int32_t GetID() const = 0;
	virtual cTextRef_00413EE0 *GetName() const = 0;
	virtual void SetName(const cIGZString_00413EE0 &name) = 0;
	virtual cTextRef_00413EE0 *GetPersonalName() const = 0;
	virtual void SetPersonalName(const cIGZString_00413EE0 &name) = 0;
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

	bool InitBase(int32_t id);               // 0x00410100 (non-virtual alias of cSC4Advisor_00413EE0::Init, for calls)
	bool ShutdownBase();                     // 0x0040ED30 (non-virtual alias of cSC4Advisor_00413EE0::Shutdown, for calls)
};

// the entries of the current-advice list (16 bytes)
struct sAdviceEntry_00413EE0
{
	cAdvRef_00413EE0<cISC4Advice> advice;
	int32_t f4, f8, fc;
};

struct cAdviceLess_00413EE0
{
	bool operator()(const cAdvRef_00413EE0<cISC4Advice> &a, const cAdvRef_00413EE0<cISC4Advice> &b) const;   // 0x0040D990
};

class cSC4Advisor_00413EE0 : public cRZUnknown, public cISC4Advisor_00413EE0, public cIGZSerializable, public cIGZMessageTarget
{
public:
	cSC4Advisor_00413EE0();                           // 0x0040FEA0
	virtual ~cSC4Advisor_00413EE0();                  // 0x0040F250

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual int32_t GetID() const;
	virtual cTextRef_00413EE0 *GetName() const;
	virtual void SetName(const cIGZString_00413EE0 &name);
	virtual cTextRef_00413EE0 *GetPersonalName() const;
	virtual void SetPersonalName(const cIGZString_00413EE0 &name);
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
	void OnAdviceActivation(sAdviceEntry_00413EE0 *entry);     // 0x0040DF20 (Mac: on_advice_activation)
	void OnAdviceDeactivation(sAdviceEntry_00413EE0 *entry);   // 0x0040DF90 (Mac: on_advice_deactivation)
	void SimulateDayBase();                  // 0x0040F460 (non-virtual alias of simulate_day, for calls)

protected:
	int32_t m14;                              // +0x14
	cTextRef_00413EE0 mName;                           // +0x18
	cTextRef_00413EE0 mPersonalName;                   // +0x38
	int32_t m58, mDay, mID, mCursor, m68;     // +0x58 .. +0x68 (+0x5C = current day, +0x60 = id)
	std::map<uint32_t, int32_t> m6c;          // +0x6C
	std::map<cAdvRef_00413EE0<cISC4Advice>, int32_t, cAdviceLess_00413EE0> mPending;   // +0x78
	std::vector<sAdviceEntry_00413EE0> mAdvices;       // +0x84
	int32_t mHeadIndex;                       // +0x90
	bool mHeadGender;                         // +0x94
	std::vector<int32_t> mHeads0;             // +0x98
	std::vector<int32_t> mHeads1;             // +0xA4
	std::list<std::pair<int32_t, cAdvRef_00413EE0<cIGZUnknown> > > mB0;   // +0xB0
	bool mB4;                                 // +0xB4
};

// the derived_00413EE0 advisor class (Mac name: cSC4AdvisorBase_00413EE0; vtable 0xA812CC)
class cSC4AdvisorBase_00413EE0 : public cSC4Advisor_00413EE0
{
public:
	cSC4AdvisorBase_00413EE0();                       // 0x0040FFF0
	virtual ~cSC4AdvisorBase_00413EE0();              // 0x0040FCC0

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool DoMessage(cGZMessage *msg);
	virtual void simulate_day();
	virtual void simulate_month();
	virtual void update_variables();

protected:
	bool mB8;                                 // +0xB8
	bool mB9;                                 // +0xB9
	int32_t mBC;                              // +0xBC
};

// raw red-black tree node/header (STLport _Rb_tree layout), for iteration the original inlined
struct sRbNode_00413EE0
{
	char color;
	sRbNode_00413EE0 *parent, *left, *right;
	int32_t key, value;
};
inline sRbNode_00413EE0 *RbInc(sRbNode_00413EE0 *x)
{
	if (x->right != 0)
	{
		x = x->right;
		while (x->left != 0)
			x = x->left;
	}
	else
	{
		sRbNode_00413EE0 *y = x->parent;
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
template <class T_00413EE0> class cAdvKeyRef_00413EE0
{
public:
	cAdvKeyRef_00413EE0(T_00413EE0 *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	~cAdvKeyRef_00413EE0()
	{
		if (p)
			p->Release();
	}
	T_00413EE0 *const p;
};
inline const cAdvRef_00413EE0<cISC4Advice> &AdvKey(const cAdvKeyRef_00413EE0<cISC4Advice> &k)
{
	return *(const cAdvRef_00413EE0<cISC4Advice> *)&k;
}

// ---- cSC4AdvisorHQ_00413EE0 (vtable 0xA81FDC); member +0xC0 (bool)
extern std::vector<int32_t> gHQVec0;    // 0x00B207E8
extern std::vector<int32_t> gHQVec1;    // 0x00B207F4
extern std::vector<int32_t> gHQVec2;    // 0x00B20800
extern std::vector<int32_t> gHQVec3;    // 0x00B2080C
extern std::vector<int32_t> gHQVec4;    // 0x00B20818
extern std::vector<int32_t> gHQVec5;    // 0x00B20824
extern std::vector<int32_t> gHQVec6;    // 0x00B20830
extern std::vector<int32_t> gHQVec7;    // 0x00B2083C
extern std::vector<int32_t> gHQVec8;    // 0x00B20848
extern std::vector<int32_t> gHQVec9;    // 0x00B20854

class cSC4AdvisorHQ_00413EE0 : public cSC4AdvisorBase_00413EE0
{
public:
	cSC4AdvisorHQ_00413EE0() : mC0(false) {}            // inline in the factory (0x00413D40)
	virtual ~cSC4AdvisorHQ_00413EE0() {}                // scalar deleting destructor at 0x00413D90

	virtual bool Init(int32_t id);             // 0x00415A00
	virtual bool Shutdown();                   // 0x00413EE0
	virtual uint32_t GetGZCLSID();             // 0x00413D30
	virtual bool DoMessage(cGZMessage *msg); // 0x00415960
	virtual void update_variables();           // 0x00415480
	void update_occupant_variables();          // 0x00414290
protected:
	bool mC0;                                  // +0xC0
};

#pragma code_seg(".text$00413EE0")
bool cSC4AdvisorHQ_00413EE0::Shutdown()
{
	if (mC0)
	{
		mC0 = false;
		gHQVec0.clear();
		gHQVec1.clear();
		gHQVec2.clear();
		gHQVec3.clear();
		gHQVec4.clear();
		gHQVec5.clear();
		gHQVec6.clear();
		gHQVec7.clear();
		gHQVec8.clear();
		gHQVec9.clear();
	}
	return cSC4AdvisorBase_00413EE0::Shutdown();
}



#pragma code_seg()
