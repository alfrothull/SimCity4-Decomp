#ifndef SC4_CISC4ADVICE_H
#define SC4_CISC4ADVICE_H
// cISC4Advice: 29 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 8, 12 is not the one of gzcom-dll: the program returns something else, or nothing.
#include "gzcom.h"

class cIGZString;
class cISC4AdviceSubject;

class cISC4Advice : public cIGZUnknown
{
public:
	virtual bool Init(int32_t dwUnknown) = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool Clone(cISC4Advice **ppAdvice) = 0;
	virtual int32_t GetMood() = 0;
	virtual int32_t GetPriority() = 0;
	virtual bool GetTrigger() = 0;
	virtual char *GetTriggerString() = 0;
	virtual uint32_t GetGUID() = 0;   // slot 10
	virtual int32_t GetAdvisorID() = 0;
	virtual void SetAdvisorID(int32_t dwAdvisorID) = 0;
	virtual int32_t GetSessionID() = 0;
	virtual bool SetFlags(int32_t dwFlags, bool bStatus) = 0;
	virtual bool CheckFlags(int32_t dwFlags) = 0;
	virtual int32_t GetFrequencyInDays() = 0;
	virtual int32_t GetTimeOutInDays() = 0;
	virtual char *GetTextTitle() = 0;
	virtual int32_t GetTextTitleGUID() = 0;
	virtual char *GetTextMessage() = 0;   // slot 20
	virtual int32_t GetTextMessageGUID() = 0;
	virtual bool DoLink(const cIGZString &szLinkName) = 0;
	virtual void *NotifyGlobalEffectTriggerChanged() = 0;
	virtual bool SetEventSubject(cISC4AdviceSubject *pSubject) = 0;
	virtual cISC4AdviceSubject *GetEventSubject() = 0;
	virtual int32_t GetEventID() = 0;
	virtual int32_t GetCommandID() = 0;
	virtual bool UpdateText() = 0;
};

#endif
