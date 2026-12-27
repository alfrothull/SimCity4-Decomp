// flags: game
#include <vector>
#include "gzcom.h"

struct sEntry_004B28C0_004B28C0
{
	int key;
	float value;   // +0x04, name inferred
	short count;   // +0x08, name inferred
};

class cEntryHolder_004B28C0_004B28C0
{
public:
	int field_0x00[4];
	std::vector<sEntry_004B28C0_004B28C0> entries;   // +0x10
};

class cEntryTable_004B28C0_004B28C0
{
public:
	virtual void vfn_0x00_004B28C0();
	virtual void vfn_0x04_004B28C0();
	virtual void vfn_0x08_004B28C0();
	virtual void vfn_0x0c_004B28C0();
	virtual void vfn_0x10_004B28C0();
	virtual void vfn_0x14_004B28C0();
	virtual void vfn_0x18_004B28C0();
	virtual void vfn_0x1c_004B28C0();
	virtual void vfn_0x20_004B28C0();
	virtual void vfn_0x24_004B28C0();
	virtual void vfn_0x28_004B28C0();
	virtual void vfn_0x2c_004B28C0();
	virtual void vfn_0x30_004B28C0();
	virtual void vfn_0x34_004B28C0();
	virtual void vfn_0x38_004B28C0();
	virtual void vfn_0x3c_004B28C0();
	virtual cEntryHolder_004B28C0_004B28C0 *GetHolder_004B28C0(int id);   // +0x40
	short *GetEntryCount(int id, int key);
};

#pragma code_seg(".text$004B28C0")
short *cEntryTable_004B28C0_004B28C0::GetEntryCount(int id, int key)
{
	cEntryHolder_004B28C0_004B28C0 *holder = GetHolder_004B28C0(id);
	if (holder)
	{
		for (std::vector<sEntry_004B28C0_004B28C0>::iterator it = holder->entries.begin(); it != holder->entries.end(); ++it)
			if (it->key == key)
				return &it->count;
	}
	sEntry_004B28C0_004B28C0 entry = { key, 0.0f, 0 };
	holder->entries.push_back(entry);
	return &holder->entries.back().count;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
