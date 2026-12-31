#ifndef SC4_CISC4ADVISORSYSTEM_H
#define SC4_CISC4ADVISORSYSTEM_H
// cISC4AdvisorSystem: 23 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <map>
#include "gzcom.h"

class cIGZString;
class cISC4Advice;
class cISC4AdviceSubject;
class cISC4Advisor;
class cISCLua;
template <class T> class cRZAutoRefCount;

class cISC4AdvisorSystem : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool AddAdvisor(cISC4Advisor *pAdvisor) = 0;
	virtual bool RemoveAdvisor(int32_t dwAdvisorID) = 0;
	virtual cISC4Advisor *GetAdvisor(int32_t dwAdvisorID) = 0;
	virtual std::map<int32_t, cRZAutoRefCount<cISC4Advisor> > &GetAdvisors() = 0;
	virtual void *GetRandom() = 0;
	virtual cISCLua *GetScriptingContext() = 0;   // slot 10
	virtual bool DoLink(const cIGZString &szUnknown) = 0;
	virtual bool SetGlobalValue(const char *pszTuningVar, double dValue) = 0;   // slot 13
	virtual bool SetGlobalValue(const char *pszTuningVar, cIGZString *pszValue) = 0;   // slot 12
	virtual bool SetLocalValue(const char *pszTuningVar, double dValue, cISC4AdviceSubject *pSubject) = 0;
	virtual bool PushEvent(int32_t dwEventId, cISC4AdviceSubject *pSubject) = 0;
	virtual bool SubscribeToEvent(int32_t dwEventId, cISC4Advisor *pAdvisor) = 0;
	virtual bool UnsubscribeFromEvent(int32_t dwEventId, cISC4Advisor *pAdvisor) = 0;
	virtual bool PushContextAdvice(cISC4Advice *pAdvice) = 0;
	virtual cISC4Advice *PopContextAdvice() = 0;
	virtual cISC4Advice *GetContextAdvice() = 0;   // slot 20
	virtual int32_t GetAdvicePopupPriorityThreshold() = 0;
	virtual int32_t GetDataTag(int32_t dwUnknown) = 0;
};

#endif
