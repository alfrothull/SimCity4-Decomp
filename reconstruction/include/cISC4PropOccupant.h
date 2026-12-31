#ifndef SC4_CISC4PROPOCCUPANT_H
#define SC4_CISC4PROPOCCUPANT_H
// cISC4PropOccupant (IID 0xE9793A65): 24 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 12, 19 is not the one of gzcom-dll: the program returns something else, or nothing.
#include "gzcom.h"

class cIGZDate;
class cISC4Occupant;
class cSC4PropPlacementProperties;

class cISC4PropOccupant : public cIGZUnknown
{
public:
	class PropProfile;
	virtual cISC4Occupant *AsOccupant() = 0;   // slot 3
	virtual void SetBoundingBox(const float *unknown1, const float *unknown2) = 0;
	virtual cSC4PropPlacementProperties *GetPropPlacementProperties() = 0;
	virtual void SetPropPlacementProperties(cSC4PropPlacementProperties *) = 0;
	virtual uint32_t GetPropType() const = 0;
	virtual void SetPropType(uint32_t type) = 0;
	virtual int32_t GetOrientation() const = 0;
	virtual bool SetOrientation(int32_t unknown1) = 0;   // slot 10
	virtual void SetState(uint32_t unknown1) = 0;
	virtual uint32_t GetState() const = 0;
	virtual void SetTimeOfDayRange(float unknown1, float unknown2) = 0;
	virtual void GetTimeOfDayRange(float &unknown1, float &unknown2) const = 0;
	virtual void SetSimulatorDateRange(uint32_t unknown1, uint32_t unknown2, uint8_t unknown3, uint8_t unknown4) = 0;
	virtual void TickSimulatorDate(const cIGZDate &unknown1) = 0;
	virtual void SetRandomChance(uint8_t unknown1) = 0;
	virtual uint8_t GetRandomChance() const = 0;
	virtual uint32_t GetPropTimerBitfield() const = 0;
	virtual bool GetPropTimerState(uint8_t mask) const = 0;   // slot 20
	virtual void SetPropTimerState(uint8_t mask, bool unknown2) = 0;
	virtual uint8_t GetPropUsage() const = 0;
	virtual void SetPropUsage(uint8_t usage) = 0;
};

#endif
