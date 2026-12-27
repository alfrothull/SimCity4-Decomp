// cSC4DisasterInstanceToxic_0057F090 (vtable 0x00A9E940): adds poison to the cell, reusing the toxic occupant already there
#include <list>
void *__cdecl FUN_005e55e0_0057F090(unsigned int size);                 // operator new of the reference counted classes
class cISC4Occupant_0057F090 { public: virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); virtual void Init(); };
class cRZOccupant_0057F090 { public: virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); };
class cToxicOccupant_0057F090 : public cRZOccupant_0057F090, public cISC4Occupant_0057F090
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
class cISC4OccupantManager_0057F090 { public: virtual void vfn_0x00_0057F090(); virtual void vfn_0x04_0057F090(); virtual void vfn_0x08_0057F090(); virtual void vfn_0x0c_0057F090(); virtual void vfn_0x10_0057F090(); virtual void vfn_0x14_0057F090(); virtual void vfn_0x18_0057F090(); virtual void vfn_0x1c_0057F090(); virtual void vfn_0x20_0057F090(); virtual void vfn_0x24_0057F090(); virtual void vfn_0x28_0057F090(); virtual void vfn_0x2c_0057F090(); virtual void vfn_0x30_0057F090(); virtual void vfn_0x34_0057F090(); virtual void vfn_0x38_0057F090(); virtual void vfn_0x3c_0057F090(); virtual void vfn_0x40_0057F090(); virtual void vfn_0x44_0057F090(); virtual void vfn_0x48_0057F090(); virtual void vfn_0x4c_0057F090(); virtual void InsertOccupant(cISC4Occupant_0057F090 *occupant, int flags); };
class cISC4Disaster_0057F090 { public: virtual void vfn_0x00_0057F090(); virtual void vfn_0x04_0057F090(); virtual void vfn_0x08_0057F090(); virtual void vfn_0x0c_0057F090(); virtual void vfn_0x10_0057F090(); virtual void vfn_0x14_0057F090(); virtual void vfn_0x18_0057F090(); virtual void vfn_0x1c_0057F090(); virtual void vfn_0x20_0057F090(); virtual void vfn_0x24_0057F090(); virtual void vfn_0x28_0057F090(); virtual void vfn_0x2c_0057F090(); virtual void vfn_0x30_0057F090(); virtual void AddCell(void *disaster, int x, int z, cISC4Occupant_0057F090 *occupant, int a, int b); };
class cISC4City_0057F090 { public: virtual void vfn_0x00_0057F090(); virtual void vfn_0x04_0057F090(); virtual void vfn_0x08_0057F090(); virtual void vfn_0x0c_0057F090(); virtual void vfn_0x10_0057F090(); virtual void vfn_0x14_0057F090(); virtual void vfn_0x18_0057F090(); virtual void vfn_0x1c_0057F090(); virtual void vfn_0x20_0057F090(); virtual void vfn_0x24_0057F090(); virtual void vfn_0x28_0057F090(); virtual void vfn_0x2c_0057F090(); virtual void vfn_0x30_0057F090(); virtual void vfn_0x34_0057F090(); virtual void vfn_0x38_0057F090(); virtual void vfn_0x3c_0057F090(); virtual void vfn_0x40_0057F090(); virtual void vfn_0x44_0057F090(); virtual void vfn_0x48_0057F090(); virtual void vfn_0x4c_0057F090(); virtual void vfn_0x50_0057F090(); virtual void vfn_0x54_0057F090(); virtual void vfn_0x58_0057F090(); virtual void vfn_0x5c_0057F090(); virtual void vfn_0x60_0057F090(); virtual void vfn_0x64_0057F090(); virtual void vfn_0x68_0057F090(); virtual void vfn_0x6c_0057F090(); virtual void vfn_0x70_0057F090(); virtual void vfn_0x74_0057F090(); virtual void vfn_0x78_0057F090(); virtual void vfn_0x7c_0057F090(); virtual void vfn_0x80_0057F090(); virtual void vfn_0x84_0057F090(); virtual void vfn_0x88_0057F090(); virtual void vfn_0x8c_0057F090(); virtual void vfn_0x90_0057F090(); virtual void vfn_0x94_0057F090(); virtual void vfn_0x98_0057F090(); virtual void vfn_0x9c_0057F090(); virtual void vfn_0xa0_0057F090(); virtual void vfn_0xa4_0057F090(); virtual void vfn_0xa8_0057F090(); virtual void vfn_0xac_0057F090(); virtual void vfn_0xb0_0057F090(); virtual void vfn_0xb4_0057F090(); virtual void vfn_0xb8_0057F090(); virtual void vfn_0xbc_0057F090(); virtual void vfn_0xc0_0057F090(); virtual void vfn_0xc4_0057F090(); virtual void vfn_0xc8_0057F090(); virtual void vfn_0xcc_0057F090(); virtual void vfn_0xd0_0057F090(); virtual void vfn_0xd4_0057F090(); virtual void vfn_0xd8_0057F090(); virtual void vfn_0xdc_0057F090(); virtual void vfn_0xe0_0057F090(); virtual void vfn_0xe4_0057F090(); virtual void vfn_0xe8_0057F090(); virtual void vfn_0xec_0057F090(); virtual void vfn_0xf0_0057F090(); virtual void vfn_0xf4_0057F090(); virtual void vfn_0xf8_0057F090(); virtual void vfn_0xfc_0057F090(); virtual void vfn_0x100_0057F090(); virtual void vfn_0x104_0057F090(); virtual void vfn_0x108_0057F090(); virtual void vfn_0x10c_0057F090(); virtual void vfn_0x110_0057F090(); virtual void vfn_0x114_0057F090(); virtual void vfn_0x118_0057F090(); virtual void vfn_0x11c_0057F090(); virtual cISC4Disaster_0057F090 *GetDisasterLayer(); };
extern cISC4OccupantManager_0057F090 *DAT_00b43d0c_0057F090;
extern cISC4City_0057F090 *DAT_00b43cec_0057F090;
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
		static_cast<cISC4Occupant_0057F090 *>(added)->Init();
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
