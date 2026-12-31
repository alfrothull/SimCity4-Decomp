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
#include "cISC4Advisor.h"
class __declspec(novtable) cIGZUnknownNV_00415A00_00415A00
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};

class __declspec(novtable) cIGZString : public cIGZUnknownNV_00415A00_00415A00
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

// --- cRZString_00415A00_00415A00 (work/w2_rzstring_v5.h)
class cRZString_00415A00_00415A00 : public cIGZString, public std::string
{
public:
	cRZString_00415A00_00415A00() : refCount(0) {}
	// (with its default arguments, also the copy constructor)
	cRZString_00415A00_00415A00(const cRZString_00415A00_00415A00 &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString_00415A00_00415A00(const char *src) : std::string(src), refCount(0) {}
	cRZString_00415A00_00415A00(const char *src, uint32_t length);
	cRZString_00415A00_00415A00(const cIGZString &src);
	cRZString_00415A00_00415A00(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString_00415A00_00415A00(const std::string &src);
	cRZString_00415A00_00415A00 &operator=(const cRZString_00415A00_00415A00 &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString_00415A00_00415A00() {}

	void MakeLower();
	cIGZString &CopyAssign_00415A00(const cIGZString &other);   // 0x0090E230 (non-virtual alias of operator=)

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

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString_00415A00_00415A00 plus a three-word key (class derived_00415A00 from cRZString_00415A00_00415A00,
// vtable 0x00A812F8; constructor at 0x00417A30)
struct sTextKey_00415A00_00415A00
{
	int32_t a, b, c;
	sTextKey_00415A00_00415A00() : a(0), b(0), c(0) {}
};

class cTextRefBase_00415A00_00415A00 : public cRZString_00415A00_00415A00
{
public:
	cTextRefBase_00415A00_00415A00();                  // 0x00603000 (vtable 0xA85478)
	cTextRefBase_00415A00_00415A00(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	void GetKey_00415A00(sTextKey_00415A00_00415A00 *key) const;   // 0x00602F70
	int32_t keyA, keyB, keyC;
};
// (vtable 0xA812F8; the constructor at 0x00417A30 takes a char*)
class cRZString : public cTextRefBase_00415A00_00415A00
{
public:
	cRZString() {}
	cRZString(const char *s);     // 0x00417A30
	virtual cIGZString &operator=(const cIGZString &other) { return CopyAssign_00415A00(other); }
};

// interface cISC4Advice_00415A00_00415A00 (0x8A09F5F5), method order as in the vtable at 0x00A808B8
// ---- cSC4Advisor_00415A00_00415A00 (Mac: cSC4Advisor_00415A00_00415A00, 0x40D380-0x411000) and its derived_00415A00 class
// cSC4AdvisorBase_00415A00_00415A00 (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget (0xA81184), members from +0x14.
#include <map>
#include <list>

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)
template <class T_00415A00_00415A00> class cAdvRef_00415A00_00415A00
{
public:
	cAdvRef_00415A00_00415A00() : p(0) {}
	cAdvRef_00415A00_00415A00(T_00415A00_00415A00 *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cAdvRef_00415A00_00415A00(const cAdvRef_00415A00_00415A00 &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cAdvRef_00415A00_00415A00()
	{
		if (p)
			p->Release();
	}
	cAdvRef_00415A00_00415A00 &operator=(const cAdvRef_00415A00_00415A00 &o)
	{
		if (&o != this)
		{
			T_00415A00_00415A00 *q = o.p;
			T_00415A00_00415A00 *old = p;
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
	T_00415A00_00415A00 *operator->() const { return p; }
	operator T_00415A00_00415A00 *() const { return p; }
	void **AsPPVoid()
	{
		if (p)
		{
			T_00415A00_00415A00 *old = p;
			p = 0;
			old->Release();
		}
		return (void **)&p;
	}
	T_00415A00_00415A00 *p;
};

class cGZMessage;

// the entries of the current-advice list (16 bytes)
struct sAdviceEntry_00415A00_00415A00
{
	cAdvRef_00415A00_00415A00<cISC4Advice> advice;
	int32_t f4, f8, fc;
};

struct cAdviceLess_00415A00_00415A00
{
	bool operator()(const cAdvRef_00415A00_00415A00<cISC4Advice> &a, const cAdvRef_00415A00_00415A00<cISC4Advice> &b) const;   // 0x0040D990
};

class cSC4Advisor_00415A00_00415A00 : public cRZUnknown, public cISC4Advisor, public cIGZSerializable, public cIGZMessageTarget
{
public:
	cSC4Advisor_00415A00_00415A00();                           // 0x0040FEA0
	virtual ~cSC4Advisor_00415A00_00415A00();                  // 0x0040F250

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual int32_t GetID() const;
	virtual cRZString *GetName_00415A00() const;
	virtual void SetName_00415A00(const cIGZString &name);
	virtual cRZString *GetPersonalName_00415A00() const;
	virtual void SetPersonalName_00415A00(const cIGZString &name);
	virtual void *GetCurrentAdvices_00415A00() const;
	virtual void *GetCurrentAdvices_00415A00();
	virtual cISC4Advice *GetAdviceByGUID_00415A00(int32_t guid);
	virtual cISC4Advice *GetAdviceBySessionID_00415A00(int32_t sessionID) const;
	virtual bool Simulate_00415A00(int32_t mode);
	virtual int32_t GetHeadAnimCount_00415A00(bool gender);
	virtual bool SetHeadAnim_00415A00(bool gender, int32_t anim);
	virtual int32_t GetHeadAnimID_00415A00(int32_t index);
	virtual bool PushEvent_00415A00(int32_t guid, cIGZUnknown *subject);
	virtual bool CommandWouldTrigger_00415A00(uint32_t commandID);
	virtual bool RetireAdvice_00415A00(cISC4Advice *advice);

	virtual bool Write(cIGZOStream &out);
	virtual bool Read(cIGZIStream &in);
	virtual uint32_t GetGZCLSID();

	virtual bool DoMessage(cGZMessage *msg);

	virtual void simulate_day_00415A00();             // Mac names
	virtual void simulate_day_events_00415A00();
	virtual void simulate_month_00415A00();

	void PostAdvisorMessage_00415A00(uint32_t a, uint32_t b);   // 0x0040D910 (inferred name)
	void OnAdviceActivation_00415A00(sAdviceEntry_00415A00_00415A00 *entry);     // 0x0040DF20 (Mac: on_advice_activation)
	void OnAdviceDeactivation_00415A00(sAdviceEntry_00415A00_00415A00 *entry);   // 0x0040DF90 (Mac: on_advice_deactivation)
	void SimulateDayBase_00415A00();                  // 0x0040F460 (non-virtual alias of simulate_day_00415A00, for calls)

protected:
	int32_t m14;                              // +0x14
	cRZString mName;                           // +0x18
	cRZString mPersonalName;                   // +0x38
	int32_t m58, mDay, mID, mCursor, m68;     // +0x58 .. +0x68 (+0x5C = current day, +0x60 = id)
	std::map<uint32_t, int32_t> m6c;          // +0x6C
	std::map<cAdvRef_00415A00_00415A00<cISC4Advice>, int32_t, cAdviceLess_00415A00_00415A00> mPending;   // +0x78
	std::vector<sAdviceEntry_00415A00_00415A00> mAdvices;       // +0x84
	int32_t mHeadIndex;                       // +0x90
	bool mHeadGender;                         // +0x94
	std::vector<int32_t> mHeads0;             // +0x98
	std::vector<int32_t> mHeads1;             // +0xA4
	std::list<std::pair<int32_t, cAdvRef_00415A00_00415A00<cIGZUnknown> > > mB0;   // +0xB0
	bool mB4;                                 // +0xB4
};

// the derived_00415A00 advisor class (Mac name: cSC4AdvisorBase_00415A00_00415A00; vtable 0xA812CC)
class cSC4AdvisorBase_00415A00_00415A00 : public cSC4Advisor_00415A00_00415A00
{
public:
	cSC4AdvisorBase_00415A00_00415A00();                       // 0x0040FFF0
	virtual ~cSC4AdvisorBase_00415A00_00415A00();              // 0x0040FCC0

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool DoMessage(cGZMessage *msg);
	virtual void simulate_day_00415A00();
	virtual void simulate_month_00415A00();
	virtual void update_variables_00415A00();

protected:
	bool mB8;                                 // +0xB8
	bool mB9;                                 // +0xB9
	int32_t mBC;                              // +0xBC
};

// raw red-black tree node/header (STLport _Rb_tree layout), for iteration the original inlined
struct sRbNode_00415A00_00415A00
{
	char color;
	sRbNode_00415A00_00415A00 *parent, *left, *right;
	int32_t key, value;
};
inline sRbNode_00415A00_00415A00 *RbInc_00415A00(sRbNode_00415A00_00415A00 *x)
{
	if (x->right != 0)
	{
		x = x->right;
		while (x->left != 0)
			x = x->left;
	}
	else
	{
		sRbNode_00415A00_00415A00 *y = x->parent;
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
template <class T_00415A00_00415A00> class cAdvKeyRef_00415A00_00415A00
{
public:
	cAdvKeyRef_00415A00_00415A00(T_00415A00_00415A00 *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	~cAdvKeyRef_00415A00_00415A00()
	{
		if (p)
			p->Release();
	}
	T_00415A00_00415A00 *const p;
};
inline const cAdvRef_00415A00_00415A00<cISC4Advice> &AdvKey_00415A00(const cAdvKeyRef_00415A00_00415A00<cISC4Advice> &k)
{
	return *(const cAdvRef_00415A00_00415A00<cISC4Advice> *)&k;
}

// ---- cSC4AdvisorHQ_00415A00_00415A00 (vtable 0xA81FDC); member +0xC0 (bool)
extern std::vector<int32_t> gHQVec0_00415A00;    // 0x00B207E8
extern std::vector<int32_t> gHQVec1_00415A00;    // 0x00B207F4
extern std::vector<int32_t> gHQVec2_00415A00;    // 0x00B20800
extern std::vector<int32_t> gHQVec3_00415A00;    // 0x00B2080C
extern std::vector<int32_t> gHQVec4_00415A00;    // 0x00B20818
extern std::vector<int32_t> gHQVec5_00415A00;    // 0x00B20824
extern std::vector<int32_t> gHQVec6_00415A00;    // 0x00B20830
extern std::vector<int32_t> gHQVec7_00415A00;    // 0x00B2083C
extern std::vector<int32_t> gHQVec8_00415A00;    // 0x00B20848
extern std::vector<int32_t> gHQVec9_00415A00;    // 0x00B20854

extern const int32_t gHQA_00415A00[];   // 0x00A81F10 (static data arrays of the vectors' initial contents)

class cSC4AdvisorHQ_00415A00_00415A00 : public cSC4AdvisorBase_00415A00_00415A00
{
public:
	cSC4AdvisorHQ_00415A00_00415A00() : mC0_00415A00(false) {}            // inline in the factory (0x00413D40)
	virtual ~cSC4AdvisorHQ_00415A00_00415A00() {}                // scalar deleting destructor at 0x00413D90

	virtual bool Init(int32_t id);             // 0x00415A00
	virtual bool Shutdown();                   // 0x00413EE0
	virtual uint32_t GetGZCLSID();             // 0x00413D30
	virtual bool DoMessage(cGZMessage *msg); // 0x00415960
	virtual void update_variables_00415A00();           // 0x00415480
	void update_occupant_variables_00415A00();          // 0x00414290
protected:
	bool mC0_00415A00;                                  // +0xC0
};

#pragma code_seg(".text$00415A00")
bool cSC4AdvisorHQ_00415A00_00415A00::Init(int32_t id)
{
	if (cSC4AdvisorBase_00415A00_00415A00::Init(id))
	{
		mB8 = true;
		if (!mC0_00415A00)
		{
			mC0_00415A00 = true;
			gHQVec0_00415A00.insert(gHQVec0_00415A00.end(), gHQA_00415A00 + 0, gHQA_00415A00 + 1);
			gHQVec1_00415A00.insert(gHQVec1_00415A00.end(), gHQA_00415A00 + 1, gHQA_00415A00 + 2);
			gHQVec2_00415A00.insert(gHQVec2_00415A00.end(), gHQA_00415A00 + 2, gHQA_00415A00 + 3);
			gHQVec4_00415A00.insert(gHQVec4_00415A00.end(), gHQA_00415A00 + 7, gHQA_00415A00 + 13);
			gHQVec3_00415A00.insert(gHQVec3_00415A00.end(), gHQA_00415A00 + 3, gHQA_00415A00 + 7);
			gHQVec5_00415A00.insert(gHQVec5_00415A00.end(), gHQA_00415A00 + 13, gHQA_00415A00 + 14);
			gHQVec6_00415A00.insert(gHQVec6_00415A00.end(), gHQA_00415A00 + 14, gHQA_00415A00 + 15);
			gHQVec7_00415A00.insert(gHQVec7_00415A00.end(), gHQA_00415A00 + 15, gHQA_00415A00 + 16);
			gHQVec8_00415A00.insert(gHQVec8_00415A00.end(), gHQA_00415A00 + 16, gHQA_00415A00 + 17);
			gHQVec9_00415A00.insert(gHQVec9_00415A00.end(), gHQA_00415A00 + 17, gHQA_00415A00 + 19);
		}
		return true;
	}
	return false;
}

#pragma code_seg()
