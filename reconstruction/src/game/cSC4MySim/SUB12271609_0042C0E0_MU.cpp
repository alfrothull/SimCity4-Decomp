#include <list>
#include <map>
#include <vector>
#include <string.h>
#include <string>
#include "cIGZString.h"
#include "cIGZFramework.h"

// Not cRZString.h: with one more function in the class cl exchanges the two variables of the second loop of init_balloons
// (0x0042C0E0, +0x1FB). 16 forms of the loop and of the header did not change that.
class cRZString : public cIGZString, public std::string
{
public:
	cRZString();
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1)
		: std::string(src, position, count), refCount(0) {}   // inline (ix1, 26 Nov): out-of-line COMDAT copy at 0x408BE0
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);   // 0x00408B90
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	virtual ~cRZString() {}

	void MakeLower();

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

// As cRZAutoRefCount.h, with a copy constructor and assignment: the balloon entries are copied into a vector.
// Smart pointer that releases a GZCOM interface when it goes out of scope.
template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	cRZAutoRefCount(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cRZAutoRefCount(const cRZAutoRefCount &other) : p(other.p)
	{
		if (p)
			p->AddRef();
	}
	~cRZAutoRefCount()
	{
		if (p)
			p->Release();
	}
	cRZAutoRefCount &operator=(T *q)
	{
		T *old = p;
		if (q != old)
		{
			if (q)
				q->AddRef();
			p = q;
			if (old)
				old->Release();
		}
		return *this;
	}
	cRZAutoRefCount &operator=(const cRZAutoRefCount &other) { return *this = other.p; }
	T *operator->() const { return p; }
	operator T *() const { return p; }
	// for QueryInterface(): releases the current object first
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

cIGZFramework *RZGetFramework();   // 0x008793EC

class cIGZLua5Thread_0042C0E0;
// The Lua service (cGZLua5, vtable 0x00AC8F80).
class cIGZLua5_0042C0E0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0042C0E0(); virtual void vfn_0x10_0042C0E0(); virtual void vfn_0x14_0042C0E0(); virtual void vfn_0x18_0042C0E0();
	virtual void vfn_0x1c_0042C0E0(); virtual void vfn_0x20_0042C0E0();
	virtual cIGZLua5Thread_0042C0E0 *GetThread(long id);   // +0x24
};
class cLuaServicePtr_0042C0E0
{
public:
	cLuaServicePtr_0042C0E0() : lua_0042C0E0(0)
	{
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(0xebe0e860, 0xe898ed03, (void **)&lua_0042C0E0);
	}
	~cLuaServicePtr_0042C0E0();   // 0x00424E70
	operator cIGZLua5_0042C0E0 *() const { return lua_0042C0E0; }

private:
	cIGZLua5_0042C0E0 *lua_0042C0E0;
};
typedef bool (*tScriptFieldFunction)(int, void *, char, cIGZLua5_0042C0E0 *);
int RegisterScriptObject_0042C0E0(void *object, const char *name, void *owner, int a, int b, cIGZLua5_0042C0E0 *lua_0042C0E0);   // 0x0068C180
int RegisterScriptField_0042C0E0(void *field, const char *name, tScriptFieldFunction function, void *object, int kind, void *context, cIGZLua5_0042C0E0 *lua_0042C0E0);   // 0x00524970
bool ScriptAgeField_0042C0E0(int, void *, char, cIGZLua5_0042C0E0 *);    // 0x00424A10
bool ScriptNameField_0042C0E0(int, void *, char, cIGZLua5_0042C0E0 *);   // 0x00424E30

class cIGZMessageTarget2_0042C0E0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
};
class cIGZMessageServer2_0042C0E0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0042C0E0(); virtual void vfn_0x10_0042C0E0();
	virtual bool AddNotification(cIGZMessageTarget2_0042C0E0 *target, uint32_t messageID);   // +0x14
};
extern cIGZMessageServer2_0042C0E0 *DAT_00b43ccc_0042C0E0;
cIGZMessageServer2_0042C0E0 *GetAutomataMessageServer_0042C0E0();   // 0x00602600

class cISC4City_0042C0E0
{
public:
#define SLOTS4_0042C0E0(a) virtual void a##0(); virtual void a##4(); virtual void a##8(); virtual void a##c();
	SLOTS4_0042C0E0(vfn_0x00_0042C0E0) SLOTS4_0042C0E0(vfn_0x01) SLOTS4_0042C0E0(vfn_0x02) SLOTS4_0042C0E0(vfn_0x03) SLOTS4_0042C0E0(vfn_0x04_0042C0E0) SLOTS4_0042C0E0(vfn_0x05)
	SLOTS4_0042C0E0(vfn_0x06) SLOTS4_0042C0E0(vfn_0x07) SLOTS4_0042C0E0(vfn_0x08_0042C0E0) SLOTS4_0042C0E0(vfn_0x09) SLOTS4_0042C0E0(vfn_0x0a) SLOTS4_0042C0E0(vfn_0x0b)
	SLOTS4_0042C0E0(vfn_0x0c_0042C0E0) SLOTS4_0042C0E0(vfn_0x0d) SLOTS4_0042C0E0(vfn_0x0e) SLOTS4_0042C0E0(vfn_0x0f) SLOTS4_0042C0E0(vfn_0x10_0042C0E0)
	virtual void vfn_0x110_0042C0E0(); virtual void vfn_0x114_0042C0E0(); virtual void vfn_0x118_0042C0E0();
	virtual void *GetMySimAgentSimulator();   // +0x11c
#undef SLOTS4
};
extern cISC4City_0042C0E0 *DAT_00b43cec_0042C0E0;

class cISC4MySimBalloonAdvice_0042C0E0 : public cIGZUnknown   // iid 0x6b70e6d9
{
public:
	virtual void vfn_0x0c_0042C0E0(); virtual void vfn_0x10_0042C0E0(); virtual void vfn_0x14_0042C0E0(); virtual void vfn_0x18_0042C0E0();
	virtual void vfn_0x1c_0042C0E0(); virtual void vfn_0x20_0042C0E0(); virtual void vfn_0x24_0042C0E0(); virtual void vfn_0x28_0042C0E0();
	virtual void vfn_0x2c_0042C0E0(); virtual void vfn_0x30_0042C0E0();
	virtual void SetState(int state, int value);   // +0x34
};

class cSC4MySim_0042C0E0;
class cISC4MySim_0042C0E0
{
public:
	virtual void vfn_0x00_0042C0E0();
};
class cSC4MySimDispatch_0042C0E0 : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	cSC4MySimDispatch_0042C0E0(cSC4MySim_0042C0E0 *sim);   // 0x00433A60
	char pad_0x04[0x18c - 4];
};
class cSC4MySimBalloonWinProc_0042C0E0 : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	cSC4MySimBalloonWinProc_0042C0E0(cISC4MySim_0042C0E0 *sim);   // 0x00430B60
	bool Init();                                // 0x00430680
	char pad_0x04[0x58 - 4];
};

struct cAdvisorState_0042C0E0
{
	cIGZUnknown *object;
	int field_0x04[3];
};
typedef std::map<long, long> tIndexMap_0042C0E0;

class cSC4AdvisorObject_0042C0E0 : public cIGZUnknown
{
protected:
	uint32_t mRefCount;
};
class cISC4Advisor_0042C0E0 { public: virtual void vfn_0x00_0042C0E0(); };
class cISC4AdvisorBase0c_0042C0E0 { public: virtual void vfn_0x00_0042C0E0(); };
class cSC4Advisor_0042C0E0 : public cSC4AdvisorObject_0042C0E0, public cISC4Advisor_0042C0E0, public cISC4AdvisorBase0c_0042C0E0, public cIGZMessageTarget2_0042C0E0
{
protected:
	int pad_0x14;
	cRZString mName;                           // +0x18
	char pad_0x2c[0x5c - 0x2c];
	int mTime;                                 // +0x5c
	char pad_0x60[0x6c - 0x60];
	tIndexMap_0042C0E0 mMessageStates;                  // +0x6c, message to index in mStates
	char pad_0x78[0x84 - 0x78];
	std::vector<cAdvisorState_0042C0E0> mStates;        // +0x84
	char pad_0x90[0xb8 - 0x90];
};
class cSC4MySim_0042C0E0 : public cSC4Advisor_0042C0E0, public cISC4MySim_0042C0E0
{
public:
	struct cBalloonInfo_0042C0E0
	{
		cRZAutoRefCount<cISC4MySimBalloonAdvice_0042C0E0> balloon;
		int time;
		int field_0x08;
	};
	void init_balloons();

private:
	char pad_0xbc[0x128 - 0xbc];
	int mAge;                                             // +0x128
	char pad_0x12c[0x1e4 - 0x12c];
	bool mIsInitialized;                                  // +0x1e4
	char pad_0x1e8[0x20c - 0x1e8];
	cRZAutoRefCount<cSC4MySimDispatch_0042C0E0> mDispatch;         // +0x20c
	int pad_0x210;
	std::vector<cBalloonInfo_0042C0E0> mBalloons;                  // +0x214
	std::multimap<long, long> mMessageBalloons;           // +0x220, message to index in mBalloons
	std::list<int> mBalloonQueue;                         // +0x22c
	std::list<int> mActiveBalloons;                       // +0x230
	int pad_0x234;
	cRZAutoRefCount<cSC4MySimBalloonWinProc_0042C0E0> mBalloonWin; // +0x238
};

#pragma code_seg(".text$0042C0E0")
void cSC4MySim_0042C0E0::init_balloons()
{
	mBalloons.clear();
	mBalloonQueue.clear();
	mActiveBalloons.clear();
	mMessageBalloons.clear();

	std::map<long, long> stateBalloons;   // index in mStates to index in mBalloons
	std::vector<cAdvisorState_0042C0E0>::iterator state = mStates.begin();
	std::vector<cAdvisorState_0042C0E0>::iterator first = state;
	while (state != mStates.end())
	{
		cRZAutoRefCount<cISC4MySimBalloonAdvice_0042C0E0> balloon;
		if (state->object->QueryInterface(0x6b70e6d9, balloon.AsPPVoid()))
		{
			stateBalloons[state - first] = mBalloons.size();
			cBalloonInfo_0042C0E0 info;
			balloon->SetState(7, 0);
			info.balloon = balloon;
			info.field_0x08 = 0;
			info.time = mTime;
			mBalloons.push_back(info);
		}
		++state;
	}

	std::vector<tIndexMap_0042C0E0::iterator> balloonMessages;
	for (tIndexMap_0042C0E0::iterator it = mMessageStates.begin(); it != mMessageStates.end(); )
	{
		tIndexMap_0042C0E0::value_type &entry = *it;   // one reference for both members, as in the integrated map walk 0x00702DF0
		long message = entry.first;
		long stateIndex = entry.second;
		cRZAutoRefCount<cISC4MySimBalloonAdvice_0042C0E0> balloon;
		if (mStates[stateIndex].object->QueryInterface(0x6b70e6d9, balloon.AsPPVoid()))
		{
			balloonMessages.push_back(it);
			std::map<long, long>::iterator found = stateBalloons.find(stateIndex);
			if (found != stateBalloons.end())
				mMessageBalloons.insert(std::pair<const long, long>(message, found->second));
		}
		++it;
	}
	while (!balloonMessages.empty())
	{
		mMessageStates.erase(balloonMessages.back());
		balloonMessages.pop_back();
	}

	if (!mIsInitialized)
	{
		if (!mDispatch)
			mDispatch = new cSC4MySimDispatch_0042C0E0(this);
		mBalloonWin = new cSC4MySimBalloonWinProc_0042C0E0(this);
		mBalloonWin->Init();

		cIGZMessageServer2_0042C0E0 *server = DAT_00b43ccc_0042C0E0;
		server->AddNotification(this, 0x0b6f3e27);
		server->AddNotification(this, 0xab6f3e2d);
		server->AddNotification(this, 0x4b6f3ebf);
		server->AddNotification(this, 0x0bb04126);
		server->AddNotification(this, 0x4bc42c48);
		server->AddNotification(this, 0x26d31ec1);
		cIGZMessageServer2_0042C0E0 *automataServer = GetAutomataMessageServer_0042C0E0();
		if (automataServer)
			automataServer->AddNotification(this, 0xff);
		mIsInitialized = true;

		void *agentSimulator = DAT_00b43cec_0042C0E0->GetMySimAgentSimulator();
		cIGZLua5_0042C0E0 *lua_0042C0E0 = cLuaServicePtr_0042C0E0();
		if (!lua_0042C0E0->GetThread(reinterpret_cast<long>(agentSimulator)))
			RegisterScriptObject_0042C0E0(agentSimulator, "mysims", 0, 0, 0, cLuaServicePtr_0042C0E0());
		RegisterScriptObject_0042C0E0(this, "", agentSimulator, 0, 0, cLuaServicePtr_0042C0E0());
		RegisterScriptField_0042C0E0(&mAge, "age", ScriptAgeField_0042C0E0, this, 0, 0, cLuaServicePtr_0042C0E0());
		RegisterScriptField_0042C0E0(&mName, "name", ScriptNameField_0042C0E0, this, 2, this, cLuaServicePtr_0042C0E0());
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
