#include "cISC4Occupant.h"
#include "gzcom.h"
class cISCPropertyHolder;

class cSC4DefaultOccupantFilter_005E9630 : public cIGZUnknown            // vtable 0x00A87FC0
{
public:
	virtual bool IsOccupantIncluded(cISC4Occupant *occupant);   // +0x0C
	virtual void vfn_0x10_005E9630();
	virtual bool IsPropertyHolderIncluded_005E9630(cISCPropertyHolder *holder);   // +0x14
};

// the occupant groups that the default filter leaves out
inline bool IsInExcludedGroup_005E9630(cISC4Occupant *occupant)
{
	return occupant->IsOccupantGroup(0x4217) || occupant->IsOccupantGroup(0x4208) || occupant->IsOccupantGroup(0x421d);
}

#pragma code_seg(".text$005E9630")
bool cSC4DefaultOccupantFilter_005E9630::IsOccupantIncluded(cISC4Occupant *occupant)
{
	bool included = true;
	cIGZUnknown *first;
	if (occupant->QueryInterface(0x4a10afc2, reinterpret_cast<void **>(&first)))
	{
		included = false;
		first->Release();
	}
	cIGZUnknown *second;
	if (occupant->QueryInterface(0x8a139184, reinterpret_cast<void **>(&second)))
	{
		included = false;
		second->Release();
	}
	if (IsInExcludedGroup_005E9630(occupant))
		included = false;
	else if (included)
		included = IsPropertyHolderIncluded_005E9630(occupant->AsPropertyHolder());
	return included;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
