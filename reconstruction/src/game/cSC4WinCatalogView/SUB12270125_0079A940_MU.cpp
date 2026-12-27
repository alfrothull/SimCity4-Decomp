// Mouse handler of a menu window (the class is not known here): when the item under the pointer is enabled,
// tells the owner which item was chosen, remembers the selection and plays the click sound, else the error sound.
#include <vector>

class cMenuItem_0079A940
{
public:
	virtual void vfn_0x0_0079A940();
	virtual void vfn_0x4_0079A940();
	virtual void vfn_0x8_0079A940();
	virtual void vfn_0xc_0079A940();
	virtual void vfn_0x10_0079A940();
	virtual void vfn_0x14_0079A940();
	virtual void vfn_0x18_0079A940();
	virtual int vfn_0x1c();
	virtual int vfn_0x20();
	virtual bool IsEnabled();   // +0x24, the name is a guess
};

class cSoundPlayer_0079A940
{
public:
	virtual void vfn_0x0_0079A940();
	virtual void vfn_0x4_0079A940();
	virtual void vfn_0x8_0079A940();
	virtual void vfn_0xc_0079A940();
	virtual void vfn_0x10_0079A940();
	virtual void vfn_0x14_0079A940();
	virtual void vfn_0x18_0079A940();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24_0079A940();
	virtual void vfn_0x28_0079A940();
	virtual void Play(int count, unsigned int id, int a, int b, int c);   // +0x2c
};
extern cSoundPlayer_0079A940 *DAT_00b43cb8_0079A940;

class cMenuWindow_0079A940
{
public:
	virtual void vfn_0x0_0079A940();
	virtual void vfn_0x4_0079A940();
	virtual void vfn_0x8_0079A940();
	virtual void vfn_0xc_0079A940();
	virtual void vfn_0x10_0079A940();
	virtual void vfn_0x14_0079A940();
	virtual void vfn_0x18_0079A940();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24_0079A940();
	virtual void vfn_0x28_0079A940();
	virtual void vfn_0x2c_0079A940();
	virtual void vfn_0x30_0079A940();
	virtual void vfn_0x34_0079A940();
	virtual void vfn_0x38_0079A940();
	virtual void vfn_0x3c_0079A940();
	virtual void vfn_0x40_0079A940();
	virtual void vfn_0x44_0079A940();
	virtual void vfn_0x48_0079A940();
	virtual void vfn_0x4c_0079A940();
	virtual void vfn_0x50_0079A940();
	virtual void vfn_0x54_0079A940();
	virtual void vfn_0x58_0079A940();
	virtual void vfn_0x5c_0079A940();
	virtual void vfn_0x60_0079A940();
	virtual void vfn_0x64_0079A940();
	virtual void vfn_0x68_0079A940();
	virtual void vfn_0x6c_0079A940();
	virtual void vfn_0x70_0079A940();
	virtual void vfn_0x74_0079A940();
	virtual void vfn_0x78_0079A940();
	virtual void vfn_0x7c_0079A940();
	virtual void vfn_0x80_0079A940();
	virtual void vfn_0x84_0079A940();
	virtual void vfn_0x88_0079A940();
	virtual void vfn_0x8c_0079A940();
	virtual void vfn_0x90_0079A940();
	virtual void vfn_0x94_0079A940();
	virtual void vfn_0x98_0079A940();
	virtual void vfn_0x9c_0079A940();
	virtual void vfn_0xa0_0079A940();
	virtual void vfn_0xa4_0079A940();
	virtual void vfn_0xa8_0079A940();
	virtual void vfn_0xac_0079A940();
	virtual void vfn_0xb0_0079A940();
	virtual void vfn_0xb4_0079A940();
	virtual void vfn_0xb8_0079A940();
	virtual void vfn_0xbc_0079A940();
	virtual void vfn_0xc0_0079A940();
	virtual void vfn_0xc4_0079A940();
	virtual void vfn_0xc8_0079A940();
	virtual void vfn_0xcc_0079A940();
	virtual void vfn_0xd0_0079A940();
	virtual void vfn_0xd4_0079A940();
	virtual void vfn_0xd8_0079A940();
	virtual void vfn_0xdc_0079A940();
	virtual void vfn_0xe0_0079A940();
	virtual void vfn_0xe4_0079A940();
	virtual void vfn_0xe8_0079A940();
	virtual void vfn_0xec_0079A940();
	virtual void vfn_0xf0_0079A940();
	virtual void vfn_0xf4_0079A940();
	virtual void vfn_0xf8_0079A940();
	virtual void vfn_0xfc_0079A940();
	virtual void vfn_0x100_0079A940();
	virtual void vfn_0x104_0079A940();
	virtual void vfn_0x108_0079A940();
	virtual void vfn_0x10c_0079A940();
	virtual void vfn_0x110_0079A940();
	virtual void vfn_0x114_0079A940();
	virtual void vfn_0x118_0079A940();
	virtual void vfn_0x11c_0079A940();
	virtual void vfn_0x120_0079A940();
	virtual void vfn_0x124_0079A940();
	virtual void vfn_0x128_0079A940();
	virtual void vfn_0x12c_0079A940();
	virtual void vfn_0x130_0079A940();
	virtual void vfn_0x134_0079A940();
	virtual void vfn_0x138_0079A940();
	virtual void vfn_0x13c_0079A940();
	virtual void vfn_0x140_0079A940();
	virtual void vfn_0x144_0079A940();
	virtual void vfn_0x148_0079A940();
	virtual void vfn_0x14c_0079A940();
	virtual void vfn_0x150_0079A940();
	virtual void vfn_0x154_0079A940();
	virtual void vfn_0x158_0079A940();
	virtual void vfn_0x15c_0079A940();
	virtual void vfn_0x160_0079A940();
	virtual void vfn_0x164_0079A940();
	virtual void vfn_0x168_0079A940();
	virtual void vfn_0x16c_0079A940();
	virtual void vfn_0x170_0079A940();
	virtual void vfn_0x174_0079A940();
	virtual void vfn_0x178_0079A940();
	virtual void vfn_0x17c_0079A940();
	virtual void vfn_0x180_0079A940();
	virtual void vfn_0x184_0079A940();
	virtual void vfn_0x188_0079A940();
	virtual void vfn_0x18c_0079A940();
	virtual void vfn_0x190_0079A940();
	virtual void vfn_0x194_0079A940();
	virtual void vfn_0x198_0079A940();
	virtual void vfn_0x19c_0079A940();
	virtual void vfn_0x1a0_0079A940();
	virtual void vfn_0x1a4_0079A940();
	virtual void vfn_0x1a8_0079A940();
	virtual void vfn_0x1ac_0079A940();
	virtual void vfn_0x1b0_0079A940();
	virtual void vfn_0x1b4_0079A940();
	virtual void vfn_0x1b8_0079A940();
	virtual void vfn_0x1bc_0079A940();
	virtual void vfn_0x1c0_0079A940();
	virtual void vfn_0x1c4_0079A940();
	virtual void vfn_0x1c8_0079A940();
	virtual void vfn_0x1cc_0079A940();
	virtual void vfn_0x1d0_0079A940();
	virtual void vfn_0x1d4_0079A940();
	virtual void vfn_0x1d8_0079A940();
	virtual void vfn_0x1dc_0079A940();
	virtual void vfn_0x1e0_0079A940();
	virtual void vfn_0x1e4_0079A940();
	virtual void vfn_0x1e8_0079A940();
	virtual void vfn_0x1ec_0079A940();
	virtual void vfn_0x1f0_0079A940();
	virtual void vfn_0x1f4_0079A940();
	virtual void vfn_0x1f8_0079A940();
	virtual void vfn_0x1fc_0079A940();
	virtual void vfn_0x200_0079A940();
	virtual void vfn_0x204_0079A940();
	virtual void vfn_0x208_0079A940();
	virtual void vfn_0x20c_0079A940();
	virtual void vfn_0x210_0079A940();
	virtual void vfn_0x214_0079A940();
	virtual void vfn_0x218_0079A940();
	virtual void vfn_0x21c_0079A940();
	virtual void vfn_0x220_0079A940();
	virtual void vfn_0x224_0079A940();
	virtual void vfn_0x228_0079A940();
	virtual void vfn_0x22c_0079A940();
	virtual void vfn_0x230_0079A940();
	virtual void vfn_0x234_0079A940();
	virtual void vfn_0x238_0079A940();
	virtual void vfn_0x23c_0079A940();
	virtual void vfn_0x240_0079A940();
	virtual void vfn_0x244_0079A940();
	virtual void SendCommand_0079A940(int id, int kind, unsigned int message, int data1, int data2);   // +0x248
	bool OnMouseUp(int x, int y, int modifiers);

	char pad_0x04[0x4c - 0x04];
	int id;                              // +0x4c
	char pad_0x50[0xd8 - 0x50];
	std::vector<cMenuItem_0079A940 *> items;      // +0xd8
	char pad_0xe4[0xec - 0xe4];
	int hotItem;                         // +0xec
	int selectedItem;                    // +0xf0
};

#pragma code_seg(".text$0079A940")
bool cMenuWindow_0079A940::OnMouseUp(int x, int y, int modifiers)
{
	if (hotItem >= 0 && items[hotItem]->IsEnabled())
	{
		SendCommand_0079A940(id, 3, 0x49d993d4, items[hotItem]->vfn_0x1c(), items[hotItem]->vfn_0x20());
		selectedItem = hotItem;
		if (DAT_00b43cb8_0079A940)
			DAT_00b43cb8_0079A940->Play(1, 0x2a5c322b, 0, 0, 0);
	}
	else if (DAT_00b43cb8_0079A940)
		DAT_00b43cb8_0079A940->Play(1, 0xaa62c9d5, 0, 0, 0);
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
