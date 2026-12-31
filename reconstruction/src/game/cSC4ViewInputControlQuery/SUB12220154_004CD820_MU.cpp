#include <map>
#include <vector>

#include <ctype.h>
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cISC4ZoneManager.h"

template <class T> class cISCGrid_004CD820
{
public:
	virtual void vfn_0x00_004CD820(); virtual void vfn_0x04_004CD820(); virtual void vfn_0x08_004CD820(); virtual void vfn_0x0c_004CD820(); virtual void vfn_0x10_004CD820();
	virtual void vfn_0x14_004CD820(); virtual void vfn_0x18_004CD820();
	virtual T GetCell(int x, int z);                             // +0x1C
};
class cISC4DemandMaps_004CD820
{
public:
	virtual void vfn_0x00_004CD820(); virtual void vfn_0x04_004CD820(); virtual void vfn_0x08_004CD820(); virtual void vfn_0x0c_004CD820(); virtual void vfn_0x10_004CD820();
	virtual void vfn_0x14_004CD820(); virtual void vfn_0x18_004CD820(); virtual void vfn_0x1c_004CD820(); virtual void vfn_0x20_004CD820(); virtual void vfn_0x24_004CD820();
	virtual void vfn_0x28_004CD820(); virtual void vfn_0x2c_004CD820(); virtual void vfn_0x30_004CD820();
	virtual cISCGrid_004CD820<int16_t> *GetDemandMap();                   // +0x34
	virtual cISCGrid_004CD820<uint16_t> *GetCapacityMap();                // +0x38
	virtual void vfn_0x3c_004CD820();
	virtual cISCGrid_004CD820<uint16_t> *GetMaximumCapacityMap();         // +0x40
};
class cISC4DemandSimulator_004CD820                                       // 0xB43D68
{
public:
	virtual void vfn_0x00_004CD820(); virtual void vfn_0x04_004CD820(); virtual void vfn_0x08_004CD820(); virtual void vfn_0x0c_004CD820(); virtual void vfn_0x10_004CD820();
	virtual void vfn_0x14_004CD820(); virtual void vfn_0x18_004CD820(); virtual void vfn_0x1c_004CD820(); virtual void vfn_0x20_004CD820(); virtual void vfn_0x24_004CD820();
	virtual void vfn_0x28_004CD820(); virtual void vfn_0x2c_004CD820(); virtual void vfn_0x30_004CD820(); virtual void vfn_0x34_004CD820(); virtual void vfn_0x38_004CD820();
	virtual void vfn_0x3c_004CD820(); virtual void vfn_0x40_004CD820(); virtual void vfn_0x44_004CD820(); virtual void vfn_0x48_004CD820(); virtual void vfn_0x4c_004CD820();
	virtual void vfn_0x50_004CD820(); virtual void vfn_0x54_004CD820(); virtual void vfn_0x58_004CD820(); virtual void vfn_0x5c_004CD820(); virtual void vfn_0x60_004CD820();
	virtual void vfn_0x64_004CD820(); virtual void vfn_0x68_004CD820(); virtual void vfn_0x6c_004CD820(); virtual void vfn_0x70_004CD820(); virtual void vfn_0x74_004CD820();
	virtual void vfn_0x78_004CD820(); virtual void vfn_0x7c_004CD820();
	virtual cISC4DemandMaps_004CD820 *GetDemand(int purpose);             // +0x80
};
extern cISC4DemandSimulator_004CD820 *gDemandSimulator_004CD820;
extern cISC4ZoneManager *gZoneManager_004CD820;
#pragma code_seg(".text$004CD820")
void DescribeDemand_004CD820(int x, int z, cRZString &description)
{
	cISC4DemandSimulator_004CD820 *simulator = gDemandSimulator_004CD820;
	cRZString text;
	switch (gZoneManager_004CD820->GetZoneType(x, z))
	{
	case 4:
	case 5:
	case 6:
	{
		int16_t servicesLow = simulator->GetDemand(0x3110)->GetDemandMap()->GetCell(x, z);
		int16_t servicesMedium = simulator->GetDemand(0x3120)->GetDemandMap()->GetCell(x, z);
		int16_t servicesHigh = simulator->GetDemand(0x3130)->GetDemandMap()->GetCell(x, z);
		int16_t officeMedium = simulator->GetDemand(0x3320)->GetDemandMap()->GetCell(x, z);
		int16_t officeHigh = simulator->GetDemand(0x3330)->GetDemandMap()->GetCell(x, z);
		text.Sprintf("Cs demand: d$:%d; d$$:%d; d$$$:%d\nCo demand d$$:%d; d$$$:%d\n",
			servicesLow, servicesMedium, servicesHigh, officeMedium, officeHigh);
		break;
	}
	case 1:
	case 2:
	case 3:
	{
		cISC4DemandMaps_004CD820 *demand = simulator->GetDemand(0x1010);
		uint16_t lowMaximum = demand->GetMaximumCapacityMap()->GetCell(x, z);
		uint16_t lowCapacity = demand->GetCapacityMap()->GetCell(x, z);
		int16_t low = demand->GetDemandMap()->GetCell(x, z);
		demand = simulator->GetDemand(0x1020);
		uint16_t mediumMaximum = demand->GetMaximumCapacityMap()->GetCell(x, z);
		uint16_t mediumCapacity = demand->GetCapacityMap()->GetCell(x, z);
		int16_t medium = demand->GetDemandMap()->GetCell(x, z);
		demand = simulator->GetDemand(0x1030);
		uint16_t highMaximum = demand->GetMaximumCapacityMap()->GetCell(x, z);
		uint16_t highCapacity = demand->GetCapacityMap()->GetCell(x, z);
		int16_t high = demand->GetDemandMap()->GetCell(x, z);
		text.Sprintf("R demand mc$:%d, c$:%d, d$:%d\nR demand mc$$:%d, c$$:%d, d$$:%d\nR demand mc$$$:%d, c$$$:%d, d$$$:%d\n",
			lowMaximum, lowCapacity, low, mediumMaximum, mediumCapacity, medium, highMaximum, highCapacity, high);
		break;
	}
	case 7:
	case 8:
	case 9:
	{
		cISC4DemandMaps_004CD820 *demand = simulator->GetDemand(0x4100);
		uint16_t resourceMaximum = demand->GetMaximumCapacityMap()->GetCell(x, z);
		uint16_t resourceCapacity = demand->GetCapacityMap()->GetCell(x, z);
		int16_t resource = demand->GetDemandMap()->GetCell(x, z);
		demand = simulator->GetDemand(0x4200);
		uint16_t dirtyMaximum = demand->GetMaximumCapacityMap()->GetCell(x, z);
		uint16_t dirtyCapacity = demand->GetCapacityMap()->GetCell(x, z);
		int16_t dirty = demand->GetDemandMap()->GetCell(x, z);
		demand = simulator->GetDemand(0x4300);
		uint16_t manufacturingMaximum = demand->GetMaximumCapacityMap()->GetCell(x, z);
		uint16_t manufacturingCapacity = demand->GetCapacityMap()->GetCell(x, z);
		int16_t manufacturing = demand->GetDemandMap()->GetCell(x, z);
		demand = simulator->GetDemand(0x4400);
		uint16_t highTechMaximum = demand->GetMaximumCapacityMap()->GetCell(x, z);
		uint16_t highTechCapacity = demand->GetCapacityMap()->GetCell(x, z);
		int16_t highTech = demand->GetDemandMap()->GetCell(x, z);
		text.Sprintf("I Demand mc$:%d, c$:%d, d$:%d\nI Demand mc$$d:%d, c$$d:%d, d$$d:%d\nI Demand mc$$m:%d, c$$m:%d, d$$m:%d; mc$$$:%d, c$$$:%d, d$$$:%d\n",
			resourceMaximum, resourceCapacity, resource, dirtyMaximum, dirtyCapacity, dirty,
			manufacturingMaximum, manufacturingCapacity, manufacturing, highTechMaximum, highTechCapacity, highTech);
		break;
	}
	}
	description.append(text);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
