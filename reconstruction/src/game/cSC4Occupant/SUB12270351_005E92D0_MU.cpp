#include <algorithm>
#include "cIGZVariant.h"
#include "cISCPropertyHolder.h"

class cISCProperty
{
public:
	virtual void vfn_0x0_005E92D0(); virtual void vfn_0x4_005E92D0(); virtual void vfn_0x8_005E92D0(); virtual void vfn_0xc_005E92D0();
	virtual void vfn_0x10_005E92D0();
	virtual cIGZVariant *GetPropertyValue();       // +0x14
};

class cSC4Occupant_005E92D0
{
public:
	virtual void vfn_0x0_005E92D0(); virtual void vfn_0x4_005E92D0(); virtual void vfn_0x8_005E92D0(); virtual void vfn_0xc_005E92D0();
	virtual void vfn_0x10_005E92D0(); virtual void vfn_0x14_005E92D0();
	virtual cISCPropertyHolder *AsPropertyHolder_005E92D0();   // +0x18
	bool IsOccupantGroup(uint32_t group);
};

#pragma code_seg(".text$005E92D0")
bool cSC4Occupant_005E92D0::IsOccupantGroup(uint32_t group)
{
	bool found = false;
	cISCProperty *property = AsPropertyHolder_005E92D0()->GetProperty(0xaa1dd396);
	if (property)
	{
		cIGZVariant *value = property->GetPropertyValue();
		uint32_t *first = value->RefUint32();
		uint32_t *last = first + value->GetCount();
		found = std::find(first, last, group) != last;
	}
	return found;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
