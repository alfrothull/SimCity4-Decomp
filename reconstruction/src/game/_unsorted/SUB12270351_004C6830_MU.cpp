#include "cRZAutoRefCount.h"

// Class, method and slot names are inferred; ids, slots and offsets are from the binary.
class cIUnknown_004C6830
{
public:
	virtual bool QueryInterface(unsigned long id, void **object) = 0;
	virtual unsigned long AddRef() = 0;
	virtual unsigned long Release() = 0;
};

class cIGZWinBMP_004C6830 : public cIUnknown_004C6830 {};         // interface 0xc12cea13

class cIIndexSource_004C6830 : public cIUnknown_004C6830              // interface 0xea563ab0
{
public:
	virtual void vfn_0xc_004C6830();
	virtual void vfn_0x10_004C6830();
	virtual void vfn_0x14_004C6830();
	virtual void vfn_0x18_004C6830();
	virtual void vfn_0x1c_004C6830();
	virtual void vfn_0x20_004C6830();
	virtual void vfn_0x24_004C6830();
	virtual void vfn_0x28_004C6830();
	virtual void vfn_0x2c_004C6830();
	virtual void vfn_0x30_004C6830();
	virtual void vfn_0x34_004C6830();
	virtual void vfn_0x38_004C6830();
	virtual void vfn_0x3c_004C6830();
	virtual void vfn_0x40_004C6830();
	virtual void vfn_0x44_004C6830();
	virtual void vfn_0x48_004C6830();
	virtual void vfn_0x4c_004C6830();
	virtual void vfn_0x50_004C6830();
	virtual void vfn_0x54_004C6830();
	virtual void vfn_0x58_004C6830();
	virtual void vfn_0x5c_004C6830();
	virtual void vfn_0x60_004C6830();
	virtual void vfn_0x64_004C6830();
	virtual void vfn_0x68_004C6830();
	virtual void vfn_0x6c_004C6830();
	virtual void vfn_0x70_004C6830();
	virtual void vfn_0x74_004C6830();
	virtual void vfn_0x78_004C6830();
	virtual void vfn_0x7c_004C6830();
	virtual void vfn_0x80_004C6830();
	virtual void vfn_0x84_004C6830();
	virtual void vfn_0x88_004C6830();
	virtual void vfn_0x8c_004C6830();
	virtual void vfn_0x90_004C6830();
	virtual void vfn_0x94_004C6830();
	virtual void vfn_0x98_004C6830();
	virtual void vfn_0x9c_004C6830();
	virtual void vfn_0xa0_004C6830();
	virtual void vfn_0xa4_004C6830();
	virtual void vfn_0xa8_004C6830();
	virtual void vfn_0xac_004C6830();
	virtual void vfn_0xb0_004C6830();
	virtual void vfn_0xb4_004C6830();
	virtual void vfn_0xb8_004C6830();
	virtual void vfn_0xbc_004C6830();
	virtual void vfn_0xc0_004C6830();
	virtual void vfn_0xc4_004C6830();
	virtual void vfn_0xc8_004C6830();
	virtual void vfn_0xcc_004C6830();
	virtual void vfn_0xd0_004C6830();
	virtual void vfn_0xd4_004C6830();
	virtual void vfn_0xd8_004C6830();
	virtual void vfn_0xdc_004C6830();
	virtual void vfn_0xe0_004C6830();
	virtual void vfn_0xe4_004C6830();
	virtual void vfn_0xe8_004C6830();
	virtual void vfn_0xec_004C6830();
	virtual void vfn_0xf0_004C6830();
	virtual void vfn_0xf4_004C6830();
	virtual void vfn_0xf8_004C6830();
	virtual void vfn_0xfc_004C6830();
	virtual void vfn_0x100_004C6830();
	virtual void vfn_0x104_004C6830();
	virtual void vfn_0x108_004C6830();
	virtual void vfn_0x10c_004C6830();
	virtual void vfn_0x110_004C6830();
	virtual void vfn_0x114_004C6830();
	virtual void vfn_0x118_004C6830();
	virtual void vfn_0x11c_004C6830();
	virtual void vfn_0x120_004C6830();
	virtual void vfn_0x124_004C6830();
	virtual void vfn_0x128_004C6830();
	virtual void vfn_0x12c_004C6830();
	virtual void vfn_0x130_004C6830();
	virtual void vfn_0x134_004C6830();
	virtual void vfn_0x138_004C6830();
	virtual void vfn_0x13c_004C6830();
	virtual void vfn_0x140_004C6830();
	virtual const int *GetIndex();                  // +0x144
};

class cIOccupantLike_004C6830 : public cIUnknown_004C6830
{
public:
	virtual void vfn_0xc_004C6830();
	virtual void vfn_0x10_004C6830();
	virtual void vfn_0x14_004C6830();
	virtual void vfn_0x18_004C6830();
	virtual void vfn_0x1c_004C6830();
	virtual void vfn_0x20_004C6830();
	virtual void vfn_0x24_004C6830();
	virtual void vfn_0x28_004C6830();
	virtual void vfn_0x2c_004C6830();
	virtual void vfn_0x30_004C6830();
	virtual void vfn_0x34_004C6830();
	virtual void vfn_0x38_004C6830();
	virtual void vfn_0x3c_004C6830();
	virtual void vfn_0x40_004C6830();
	virtual void vfn_0x44_004C6830();
	virtual void vfn_0x48_004C6830();
	virtual void vfn_0x4c_004C6830();
	virtual void vfn_0x50_004C6830();
	virtual void vfn_0x54_004C6830();
	virtual void vfn_0x58_004C6830();
	virtual void vfn_0x5c_004C6830();
	virtual void vfn_0x60_004C6830();
	virtual void vfn_0x64_004C6830();
	virtual void vfn_0x68_004C6830();
	virtual void vfn_0x6c_004C6830();
	virtual void vfn_0x70_004C6830();
	virtual void vfn_0x74_004C6830();
	virtual void vfn_0x78_004C6830();
	virtual void vfn_0x7c_004C6830();
	virtual void vfn_0x80_004C6830();
	virtual void vfn_0x84_004C6830();
	virtual void vfn_0x88_004C6830();
	virtual void vfn_0x8c_004C6830();
	virtual void vfn_0x90_004C6830();
	virtual void vfn_0x94_004C6830();
	virtual void vfn_0x98_004C6830();
	virtual void vfn_0x9c_004C6830();
	virtual void vfn_0xa0_004C6830();
	virtual void vfn_0xa4_004C6830();
	virtual void vfn_0xa8_004C6830();
	virtual void vfn_0xac_004C6830();
	virtual void vfn_0xb0_004C6830();
	virtual void vfn_0xb4_004C6830();
	virtual void vfn_0xb8_004C6830();
	virtual void vfn_0xbc_004C6830();
	virtual void vfn_0xc0_004C6830();
	virtual void vfn_0xc4_004C6830();
	virtual void vfn_0xc8_004C6830();
	virtual void vfn_0xcc_004C6830();
	virtual void vfn_0xd0_004C6830();
	virtual void vfn_0xd4_004C6830();
	virtual void vfn_0xd8_004C6830();
	virtual void vfn_0xdc_004C6830();
	virtual void vfn_0xe0_004C6830();
	virtual void vfn_0xe4_004C6830();
	virtual void vfn_0xe8_004C6830();
	virtual void vfn_0xec_004C6830();
	virtual void vfn_0xf0_004C6830();
	virtual void vfn_0xf4_004C6830();
	virtual void vfn_0xf8_004C6830();
	virtual void vfn_0xfc_004C6830();
	virtual void vfn_0x100_004C6830();
	virtual void vfn_0x104_004C6830();
	virtual void vfn_0x108_004C6830();
	virtual void vfn_0x10c_004C6830();
	virtual void vfn_0x110_004C6830();
	virtual void vfn_0x114_004C6830();
	virtual void vfn_0x118_004C6830();
	virtual void vfn_0x11c_004C6830();
	virtual void vfn_0x120_004C6830();
	virtual void vfn_0x124_004C6830();
	virtual void vfn_0x128_004C6830();
	virtual void vfn_0x12c_004C6830();
	virtual void vfn_0x130_004C6830();
	virtual void vfn_0x134_004C6830();
	virtual void vfn_0x138_004C6830();
	virtual void vfn_0x13c_004C6830();
	virtual void vfn_0x140_004C6830();
	virtual void vfn_0x144_004C6830();
	virtual void vfn_0x148_004C6830();
	virtual void vfn_0x14c_004C6830();
	virtual void vfn_0x150_004C6830();
	virtual void vfn_0x154_004C6830();
	virtual void vfn_0x158_004C6830();
	virtual void vfn_0x15c_004C6830();
	virtual void vfn_0x160_004C6830();
	virtual void vfn_0x164_004C6830();
	virtual void vfn_0x168_004C6830();
	virtual void vfn_0x16c_004C6830();
	virtual void vfn_0x170_004C6830();
	virtual void vfn_0x174_004C6830();
	virtual void vfn_0x178_004C6830();
	virtual void vfn_0x17c_004C6830();
	virtual void vfn_0x180_004C6830();
	virtual void vfn_0x184_004C6830();
	virtual void vfn_0x188_004C6830();
	virtual void vfn_0x18c_004C6830();
	virtual void vfn_0x190_004C6830();
	virtual void vfn_0x194_004C6830();
	virtual void vfn_0x198_004C6830();
	virtual void vfn_0x19c_004C6830();
	virtual void vfn_0x1a0_004C6830();
	virtual void vfn_0x1a4_004C6830();
	virtual void vfn_0x1a8_004C6830();
	virtual void vfn_0x1ac_004C6830();
	virtual void vfn_0x1b0_004C6830();
	virtual void vfn_0x1b4_004C6830();
	virtual void vfn_0x1b8_004C6830();
	virtual void vfn_0x1bc_004C6830();
	virtual void vfn_0x1c0_004C6830();
	virtual bool GetInterface(unsigned long id, void **object);   // +0x1c4
};

struct sOccupantInfo_004C6830 { int type; };

void __cdecl ShowQueryTarget_004C6830(cIGZWinBMP_004C6830 *target, int index);   // 0x004C5040

#pragma code_seg(".text$004C6830")
bool __stdcall QueryOccupantOfType22_004C6830(cIOccupantLike_004C6830 *occupant, sOccupantInfo_004C6830 *info)
{
	if (info->type == 0x16)
	{
		cRZAutoRefCount<cIIndexSource_004C6830> source;
		if (occupant->GetInterface(0xea563ab0, source.AsPPVoid()))
		{
			cRZAutoRefCount<cIGZWinBMP_004C6830> target;
			if (occupant->QueryInterface(0xc12cea13, target.AsPPVoid()))
			{
				ShowQueryTarget_004C6830(target, *source->GetIndex());
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
