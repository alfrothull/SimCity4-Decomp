// flags: /O2 /G6
#include "gzcom.h"
#include "cRZAutoRefCount.h"
class cISC4Occupant_004CAC50_004CAC50 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004CAC50() = 0;
	virtual void vfn_0x10_004CAC50() = 0;
	virtual void vfn_0x14_004CAC50() = 0;
	virtual void vfn_0x18_004CAC50() = 0;
	virtual uint32_t GetType() = 0; // +0x1c
};
class cCursorText_004CAC50_004CAC50 : public cIGZUnknown
{
public:
	void Hide(); // 0x53C940
};
class cISC43DRender_004CAC50_004CAC50 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004CAC50() = 0;
	virtual void vfn_0x10_004CAC50() = 0;
	virtual void vfn_0x14_004CAC50() = 0;
	virtual void vfn_0x18_004CAC50() = 0;
	virtual void vfn_0x1c_004CAC50() = 0;
	virtual void vfn_0x20_004CAC50() = 0;
	virtual void vfn_0x24_004CAC50() = 0;
	virtual void vfn_0x28_004CAC50() = 0;
	virtual void vfn_0x2c_004CAC50() = 0;
	virtual void vfn_0x30_004CAC50() = 0;
	virtual void vfn_0x34_004CAC50() = 0;
	virtual void vfn_0x38_004CAC50() = 0;
	virtual void vfn_0x3c_004CAC50() = 0;
	virtual void vfn_0x40_004CAC50() = 0;
	virtual void vfn_0x44_004CAC50() = 0;
	virtual void vfn_0x48_004CAC50() = 0;
	virtual void vfn_0x4c_004CAC50() = 0;
	virtual void vfn_0x50_004CAC50() = 0;
	virtual void vfn_0x54_004CAC50() = 0;
	virtual void vfn_0x58_004CAC50() = 0;
	virtual void vfn_0x5c_004CAC50() = 0;
	virtual void vfn_0x60_004CAC50() = 0;
	virtual void vfn_0x64_004CAC50() = 0;
	virtual void vfn_0x68_004CAC50() = 0;
	virtual void vfn_0x6c_004CAC50() = 0;
	virtual void vfn_0x70_004CAC50() = 0;
	virtual void vfn_0x74_004CAC50() = 0;
	virtual void vfn_0x78_004CAC50() = 0;
	virtual void vfn_0x7c_004CAC50() = 0;
	virtual void vfn_0x80_004CAC50() = 0;
	virtual void vfn_0x84(cCursorText_004CAC50_004CAC50 *text) = 0;
};
extern cISC43DRender_004CAC50_004CAC50 *DAT_00b43dd0_004CAC50;
class cSC4ViewInputControlQuery_004CAC50_004CAC50
{
public:
	bool Query();
	bool QueryBuilding_004CAC50(); // 0x4CAA60
	bool QueryOther_004CAC50(); // 0x4CAAE0
	char pad_0x00[0x2c];
	cISC4Occupant_004CAC50_004CAC50 *occupant;
	char pad_0x30[0x9c - 0x30];
	cRZAutoRefCount<cCursorText_004CAC50_004CAC50> text;
};
#pragma code_seg(".text$004CAC50")
bool cSC4ViewInputControlQuery_004CAC50_004CAC50::Query()
{
	if (text)
	{
		DAT_00b43dd0_004CAC50->vfn_0x84(text);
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
