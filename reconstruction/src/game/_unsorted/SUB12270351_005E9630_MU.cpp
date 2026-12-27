class cIGZUnknown
{
public:
	virtual bool QueryInterface(unsigned long riid, void **out);
	virtual unsigned long AddRef();
	virtual unsigned long Release();
};
class cISCPropertyHolder_005E9630;

class cISC4Occupant_005E9630 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_005E9630(); virtual void vfn_0x10_005E9630(); virtual void vfn_0x14_005E9630();
	virtual cISCPropertyHolder_005E9630 *AsPropertyHolder();             // +0x18
	virtual void vfn_0x1c_005E9630();
	virtual void vfn_0x20_005E9630(); virtual void vfn_0x24_005E9630(); virtual void vfn_0x28_005E9630(); virtual void vfn_0x2c_005E9630();
	virtual void vfn_0x30_005E9630(); virtual void vfn_0x34_005E9630(); virtual void vfn_0x38_005E9630(); virtual void vfn_0x3c_005E9630();
	virtual void vfn_0x40_005E9630(); virtual void vfn_0x44_005E9630(); virtual void vfn_0x48_005E9630(); virtual void vfn_0x4c_005E9630();
	virtual void vfn_0x50_005E9630(); virtual void vfn_0x54_005E9630();
	virtual bool IsOccupantGroup(unsigned long group);          // +0x58
};

class cSC4DefaultOccupantFilter_005E9630 : public cIGZUnknown            // vtable 0x00A87FC0
{
public:
	virtual bool IsOccupantIncluded(cISC4Occupant_005E9630 *occupant);   // +0x0C
	virtual void vfn_0x10_005E9630();
	virtual bool IsPropertyHolderIncluded_005E9630(cISCPropertyHolder_005E9630 *holder);   // +0x14
};

// the occupant groups that the default filter leaves out
inline bool IsInExcludedGroup_005E9630(cISC4Occupant_005E9630 *occupant)
{
	return occupant->IsOccupantGroup(0x4217) || occupant->IsOccupantGroup(0x4208) || occupant->IsOccupantGroup(0x421d);
}

#pragma code_seg(".text$005E9630")
bool cSC4DefaultOccupantFilter_005E9630::IsOccupantIncluded(cISC4Occupant_005E9630 *occupant)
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
