// cSC4DisasterInstanceToxic_0057F090 (vtable 0x00A9E940): adds poison to the cell, reusing the toxic occupant already there
#include <list>
#include "cISC4City.h"
#include "cISC4OccupantManager.h"
void *__cdecl FUN_005e55e0_0057F090(unsigned int size);                 // operator new of the reference counted classes
class cISC4Occupant { public: virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); virtual void Init(); };
class cRZOccupant_0057F090 { public: virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); };
class cToxicOccupant_0057F090 : public cRZOccupant_0057F090, public cISC4Occupant
{
public:
	cToxicOccupant_0057F090();                                          // 0x4ADC20
	void SetCell(int x, int z);                                // 0x4ADE10
	void *operator new(size_t size) { return FUN_005e55e0_0057F090(size); }
	int pad_0x08[12];
	int mAmount;                                               // +0x38
	int field_0x3c;
	int mCellX, mCellZ;                                        // +0x40
	int pad_0x48[5];
};
class cISC4DisasterLayer { public: virtual void vfn_0x00_0057F090(); virtual void vfn_0x04_0057F090(); virtual void vfn_0x08_0057F090(); virtual void vfn_0x0c_0057F090(); virtual void vfn_0x10_0057F090(); virtual void vfn_0x14_0057F090(); virtual void vfn_0x18_0057F090(); virtual void vfn_0x1c_0057F090(); virtual void vfn_0x20_0057F090(); virtual void vfn_0x24_0057F090(); virtual void vfn_0x28_0057F090(); virtual void vfn_0x2c_0057F090(); virtual void vfn_0x30_0057F090(); virtual void AddCell(void *disaster, int x, int z, cISC4Occupant *occupant, int a, int b); };
extern cISC4OccupantManager *DAT_00b43d0c_0057F090;
extern cISC4City *DAT_00b43cec_0057F090;
class cSC4DisasterInstanceToxic_0057F090
{
public:
	bool AddToxic(int x, int z, int amount);
	int pad_0x00[2];
	int field_0x08[13];
	std::list<cToxicOccupant_0057F090 *> mToxics;                       // +0x3c
};
#pragma code_seg(".text$0057F090")
bool cSC4DisasterInstanceToxic_0057F090::AddToxic(int x, int z, int amount)
{
	bool found = false;
	cToxicOccupant_0057F090 *toxic;
	for (std::list<cToxicOccupant_0057F090 *>::iterator it = mToxics.begin(); it != mToxics.end(); ++it)
	{
		toxic = *it;
		if (x == toxic->mCellX && z == toxic->mCellZ)
		{
			found = true;
			break;
		}
	}
	if (!found)
	{
		cToxicOccupant_0057F090 *added = new cToxicOccupant_0057F090;
		static_cast<cRZOccupant_0057F090 *>(added)->AddRef();
		added->SetCell(x, z);
		static_cast<cISC4Occupant *>(added)->Init();
		added->mAmount = amount;
		DAT_00b43d0c_0057F090->InsertOccupant(added, 0);
		mToxics.push_back(added);
		DAT_00b43cec_0057F090->GetDisasterLayer()->AddCell(field_0x08, x, z, added, 0, 0);
	}
	else
		toxic->mAmount += amount;
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
