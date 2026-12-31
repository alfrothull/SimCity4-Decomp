// codegen-only: plain form tested (8 bytes longer: extra vtable stores, each novtable tested alone).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZLanguageManager.h"
#include "cIGZLanguageUtility.h"
#include "cISC4Advice.h"
#include "cISC4AdviceSubject.h"
#include "cISC4NeighborDeal.h"
#include "cISC4RegionalCity.h"

class cISC4DetokenizerContext_00421880
{
public:
	virtual void vfn_0x00_00421880();
	virtual void vfn_0x04_00421880();
	virtual void vfn_0x08_00421880();
	virtual void vfn_0x0c_00421880();
	virtual void vfn_0x10_00421880();
	virtual void vfn_0x14_00421880();
	virtual void vfn_0x18_00421880();
	virtual void vfn_0x1c_00421880();
	virtual void vfn_0x20_00421880();
	virtual void vfn_0x24_00421880();
	virtual void vfn_0x28_00421880();
	virtual void vfn_0x2c_00421880();
	virtual void vfn_0x30_00421880();
	virtual void vfn_0x34_00421880();
	virtual void vfn_0x38_00421880();
	virtual void vfn_0x3c_00421880();
	virtual void vfn_0x40_00421880();
	virtual void vfn_0x44_00421880();
	virtual void vfn_0x48_00421880();
	virtual void vfn_0x4c_00421880();
	virtual cISC4Advice *GetAdvice();   // 0x50
};
cIGZLanguageManager *RZ_LM_00421880();
void SC4MakeMoneyString_00421880(__int64 amount, cIGZString &out);
extern cRZString DAT_00b20d5c_00421880;   // token of the neighbour's name
extern cRZString DAT_00b20d70_00421880;   // token of the amount
extern cRZString DAT_00b20d84_00421880;   // token of the monthly cost
#pragma code_seg(".text$00421880")
// replaces a token in the text of a neighbour deal's advice
bool gNeighborDealAdviceDetokenizerFunction_00421880(cIGZString &token, cIGZString &out, cISC4DetokenizerContext_00421880 *context)
{
	bool done = false;
	cRZString name(token);
	name.MakeLower();
	cIGZLanguageUtility *formatter = RZ_LM_00421880()->GetLanguageUtility(0);
	cRZAutoRefCount<cIGZUnknown> dealAdvice;
	cISC4Advice *advice = context->GetAdvice();
	if (!advice || !advice->QueryInterface(0xea3848ba, dealAdvice.AsPPVoid()))
		return false;
	cRZAutoRefCount<cISC4NeighborDeal> deal;
	cISC4AdviceSubject *subject = advice->GetEventSubject();
	if (!subject || !subject->GetObjectA() || !subject->GetObjectA()->QueryInterface(0x773fef1, deal.AsPPVoid()))
		return false;
	if (name.IsEqual(&DAT_00b20d5c_00421880, false))
	{
		cISC4RegionalCity *neighbor = deal->GetCityOnOtherSideOfConnection();
		if (neighbor)
		{
			neighbor->GetCityName(out);
			done = true;
		}
	}
	else if (name.IsEqual(&DAT_00b20d70_00421880, false))
	{
		formatter->MakeNumberString(deal->GetAmount(), out);
		done = true;
	}
	else if (name.IsEqual(&DAT_00b20d84_00421880, false))
	{
		SC4MakeMoneyString_00421880(deal->GetCost(), out);
		done = true;
	}
	return done;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
