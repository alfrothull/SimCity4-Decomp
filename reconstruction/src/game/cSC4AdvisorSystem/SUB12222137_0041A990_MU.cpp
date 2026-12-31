// cSC4AdvisorSystem_0041A990 constructor.
#include <map>
#include <set>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cRZTimer.h"
#include "cRZRandom.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4Advisor.h"
#include "cISC4AdvisorSystem.h"
#include "cISCLua.h"

class cIGZString;
class cIGZIStream;
class cIGZOStream;
class cIGZMessage2;
class cISC4Advice_0041A990;

class cSC4WinAdvisors_0041A990 : public cIGZUnknown {};   // the window object at +0x5C (name inferred)

// second interface at +8; its only method is a folded one-line body (0x004FC900)
class cIAdvisorSystemInterface8_0041A990 : public cIGZUnknown
{
public:
	virtual bool vfn_0x0c_0041A990(uint32_t value) = 0;
};

// interface of the advisor system, method order as in the vtable at 0x00A82AC8
class cSC4AdvisorSystem_0041A990;
extern cSC4AdvisorSystem_0041A990 *gAdvisorSystem_0041A990;   // 0x00B207C0

// keeps gAdvisorSystem_0041A990 pointing at the one instance (vtable 0x00A829AC, destructor at 0x00418A10)
class cAdvisorSystemSingleton_0041A990
{
public:
	cAdvisorSystemSingleton_0041A990();
	virtual ~cAdvisorSystemSingleton_0041A990();
};

struct sEventIdLess_0041A990 : std::less<unsigned int> {};

class cSC4AdvisorSystem_0041A990 : public cISC4AdvisorSystem, public cIGZMessageTarget2, public cIAdvisorSystemInterface8_0041A990,
	public cAdvisorSystemSingleton_0041A990, public cIGZSerializable, public cRZUnknown
{
public:
	cSC4AdvisorSystem_0041A990();   // 0x0041A990

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool AddAdvisor(cISC4Advisor *pAdvisor);
	virtual bool RemoveAdvisor(int32_t dwAdvisorID);
	virtual cISC4Advisor *GetAdvisor(int32_t dwAdvisorID);
	virtual std::map<int32_t, cRZAutoRefCount<cISC4Advisor> > &GetAdvisors();
	virtual void *GetRandom();
	virtual cISCLua *GetScriptingContext();
	virtual bool DoLink(const cIGZString &szUnknown);
	virtual bool SetGlobalValue(const char *pszTuningVar, double dValue);
	virtual bool SetGlobalValue(const char *pszTuningVar, cIGZString *pszValue);
	virtual bool SetLocalValue(const char *pszTuningVar, double dValue, cISC4AdviceSubject *pSubject);
	virtual bool PushEvent(int32_t dwEventId, cISC4AdviceSubject *pSubject);
	virtual bool SubscribeToEvent(int32_t dwEventId, cISC4Advisor *pAdvisor);
	virtual bool UnsubscribeFromEvent(int32_t dwEventId, cISC4Advisor *pAdvisor);
	virtual bool PushContextAdvice(cISC4Advice *pAdvice);
	virtual cISC4Advice *PopContextAdvice();
	virtual cISC4Advice *GetContextAdvice();
	virtual int32_t GetAdvicePopupPriorityThreshold();
	virtual int32_t GetDataTag(int32_t dwUnknown);
	virtual int vfn_0x5c_0041A990();
	virtual bool startAdvisorWindow_0041A990();
	virtual bool vfn_0x64_0041A990();
	virtual bool HideAdvisorWindow_0041A990();
	virtual bool vfn_0x6c_0041A990();
	virtual bool IsAdvisorWindowVisible_0041A990();

	virtual bool DoMessage(cIGZMessage2 *message);
	virtual bool vfn_0x0c_0041A990(uint32_t value);
	virtual bool Write(cIGZOStream &out);
	virtual bool Read(cIGZIStream &in);
	virtual uint32_t GetGZCLSID();
	virtual ~cSC4AdvisorSystem_0041A990();

protected:
	int32_t field_0x1c;                          // +0x1C
	int32_t field_0x20;
	int32_t field_0x24;
	bool field_0x28_0041A990;
	bool field_0x29_0041A990;
	int32_t field_0x2c;
	cRZRandom mRandom_0041A990;                                        // +0x30
	int32_t mLastDate_0041A990;                                        // +0x48
	std::map<long, cRZAutoRefCount<cISC4Advisor> > mAdvisors;   // +0x4C
	cRZAutoRefCount<cISCLua> mScriptingContext;               // +0x58
	cRZAutoRefCount<cSC4WinAdvisors_0041A990> mAdvisorWindow;                  // +0x5C
	bool mReloadPending_0041A990;                                      // +0x60
	int32_t field_0x64_0041A990;
	std::map<unsigned int, std::set<unsigned int>, sEventIdLess_0041A990> mEvents;   // +0x68
	std::vector<int> field_0x74;
	std::vector<cISC4Advice_0041A990 *> mContextAdvice;                // +0x80
	int32_t field_0x8c;
	cRZTimer mReloadTimer_0041A990;                                  // +0x90
};

inline cAdvisorSystemSingleton_0041A990::cAdvisorSystemSingleton_0041A990()
{
	gAdvisorSystem_0041A990 = static_cast<cSC4AdvisorSystem_0041A990 *>(this);
}

#pragma code_seg(".text$0041A990")
cSC4AdvisorSystem_0041A990::cSC4AdvisorSystem_0041A990()
	: field_0x28_0041A990(false), field_0x29_0041A990(false), mRandom_0041A990(-1), mLastDate_0041A990(0), mReloadPending_0041A990(false), field_0x64_0041A990(0),
	  mReloadTimer_0041A990(4)
{
	mReloadTimer_0041A990.Start();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
