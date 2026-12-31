// flags: /O2 /G6
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cISC43DRender.h"
#include "cISC4Occupant.h"
class cISC4ViewObject3D : public cIGZUnknown
{
public:
	void Hide(); // 0x53C940
};
extern cISC43DRender *DAT_00b43dd0_004CAC50;
class cSC4ViewInputControlQuery_004CAC50_004CAC50
{
public:
	bool Query();
	bool QueryBuilding_004CAC50(); // 0x4CAA60
	bool QueryOther_004CAC50(); // 0x4CAAE0
	char pad_0x00[0x2c];
	cISC4Occupant *occupant;
	char pad_0x30[0x9c - 0x30];
	cRZAutoRefCount<cISC4ViewObject3D> text;
};
#pragma code_seg(".text$004CAC50")
bool cSC4ViewInputControlQuery_004CAC50_004CAC50::Query()
{
	if (text)
	{
		DAT_00b43dd0_004CAC50->RemoveViewObject(text);
		text->Hide();
		text = 0;
	}
	if (occupant)
	{
		switch (occupant->GetType())
		{
		case 0x278128a0: return QueryBuilding_004CAC50();
		case 0xc772bf98: return QueryOther_004CAC50();
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
