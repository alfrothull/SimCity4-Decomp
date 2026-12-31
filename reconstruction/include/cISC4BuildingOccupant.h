#ifndef SC4_CISC4BUILDINGOCCUPANT_H
#define SC4_CISC4BUILDINGOCCUPANT_H
// cISC4BuildingOccupant (IID 0x87DDA3A9): 20 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 5, 8, 10 is not the one of gzcom-dll: the program returns something else, or nothing.
#include "gzcom.h"

class cIGZString;
class cISC4Occupant;
class SC4Percentage;

class cISC4BuildingOccupant : public cIGZUnknown
{
public:
	class BuildingProfile;
	class PurposeType;
	class WealthType;

	virtual cISC4Occupant *AsOccupant() = 0;   // slot 3
	virtual uint32_t GetBuildingType() = 0;
	virtual void SetBuildingType(uint32_t) = 0;
	virtual int32_t GetBuildingAge() = 0;
	virtual void SetBuildingAge(int32_t) = 0;
	virtual void SetBoundingBox(const float *fTopLeft, const float *fBottomRight) = 0;
	virtual SC4Percentage *GetCompletionPercent() = 0;
	virtual void SetCompletionPercent(const SC4Percentage &) = 0;   // slot 10
	virtual BuildingProfile &GetBuildingProfile() const = 0;
	virtual cIGZString *GetBuildingName() = 0;
	virtual cIGZString *GetExemplarName() = 0;
	virtual int32_t GetOrientation() = 0;
	virtual bool SetOrientation(int32_t) = 0;
	virtual bool IsLit() = 0;
	virtual bool SetLit(bool) = 0;
	virtual bool SetName(cIGZString &) = 0;
	virtual bool GetName(cIGZString &) = 0;
};

#endif
