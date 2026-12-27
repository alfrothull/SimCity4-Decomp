#pragma conform(forScope, on)
#include <list>
#include <vector>
struct PortFacility_0068B630 { char pad_0x0[0x10]; unsigned int capacity; char pad_0x14[0xc]; };   // TODO(layout): 0x20-byte record
struct PortFacilityTable_0068B630 { char pad_0x0[0x14]; PortFacility_0068B630 *facilities; };
class cISC4Occupant_0068B630;
struct cPortLot_0068B630
{
	cISC4Occupant_0068B630 *GetOccupant();   // 0x6E91C0
	int pad_0x0;
	int facilityIndex;          // +0x04
	PortFacilityTable_0068B630 *table;   // +0x08
	char pad_0xc[0x18];
	int monthlyShare;           // +0x24
	unsigned int GetCapacity() const { return table->facilities[facilityIndex].capacity; }
};
typedef std::list<cPortLot_0068B630 *> PortLotList_0068B630;
struct cISC4TrafficSimulator_0068B630
{
	virtual void vfn_0x00_0068B630(); virtual void vfn_0x04_0068B630(); virtual void vfn_0x08_0068B630(); virtual void vfn_0x0c_0068B630(); virtual void vfn_0x10_0068B630(); virtual void vfn_0x14_0068B630(); virtual void vfn_0x18_0068B630(); virtual void vfn_0x1c_0068B630(); virtual void vfn_0x20_0068B630(); virtual void vfn_0x24_0068B630(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30_0068B630(); virtual void vfn_0x34_0068B630(); virtual void vfn_0x38_0068B630(); virtual void vfn_0x3c_0068B630(); virtual void vfn_0x40_0068B630(); virtual void vfn_0x44_0068B630(); virtual void vfn_0x48_0068B630(); virtual void vfn_0x4c_0068B630(); virtual void vfn_0x50_0068B630(); virtual void vfn_0x54_0068B630(); virtual void vfn_0x58_0068B630(); virtual void vfn_0x5c_0068B630(); virtual void vfn_0x60_0068B630(); virtual void vfn_0x64_0068B630(); virtual void vfn_0x68_0068B630(); virtual void vfn_0x6c_0068B630(); virtual void vfn_0x70_0068B630(); virtual void vfn_0x74_0068B630(); virtual void vfn_0x78_0068B630(); virtual void vfn_0x7c_0068B630(); virtual void vfn_0x80_0068B630(); virtual void vfn_0x84_0068B630(); virtual void vfn_0x88_0068B630(); virtual void vfn_0x8c_0068B630(); virtual void vfn_0x90_0068B630(); virtual void vfn_0x94_0068B630(); virtual void vfn_0x98_0068B630();
	virtual void GetSubnetworksForLot(cISC4Occupant_0068B630 *occupant, std::vector<int> &destinations);   // +0x9c
	virtual void vfn_0xa0_0068B630(); virtual void vfn_0xa4_0068B630();
	virtual void GetOccupantCountForAllSubnetworks(int type, std::vector<int> &demand);                // +0xa8
};
struct cISC4City_0068B630 { virtual void vfn_0x00_0068B630(); virtual void vfn_0x04_0068B630(); virtual void vfn_0x08_0068B630(); virtual void vfn_0x0c_0068B630(); virtual void vfn_0x10_0068B630(); virtual void vfn_0x14_0068B630(); virtual void vfn_0x18_0068B630(); virtual void vfn_0x1c_0068B630(); virtual void vfn_0x20_0068B630(); virtual void vfn_0x24_0068B630(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30_0068B630(); virtual void vfn_0x34_0068B630(); virtual void vfn_0x38_0068B630(); virtual void vfn_0x3c_0068B630(); virtual void vfn_0x40_0068B630(); virtual void vfn_0x44_0068B630(); virtual void vfn_0x48_0068B630(); virtual void vfn_0x4c_0068B630(); virtual void vfn_0x50_0068B630(); virtual void vfn_0x54_0068B630(); virtual void vfn_0x58_0068B630(); virtual void vfn_0x5c_0068B630(); virtual void vfn_0x60_0068B630(); virtual void vfn_0x64_0068B630(); virtual void vfn_0x68_0068B630(); virtual void vfn_0x6c_0068B630(); virtual void vfn_0x70_0068B630(); virtual void vfn_0x74_0068B630(); virtual void vfn_0x78_0068B630(); virtual void vfn_0x7c_0068B630(); virtual void vfn_0x80_0068B630(); virtual void vfn_0x84_0068B630(); virtual void vfn_0x88_0068B630(); virtual void vfn_0x8c_0068B630(); virtual void vfn_0x90_0068B630(); virtual void vfn_0x94_0068B630(); virtual void vfn_0x98_0068B630(); virtual void vfn_0x9c_0068B630(); virtual void vfn_0xa0_0068B630(); virtual void vfn_0xa4_0068B630(); virtual void vfn_0xa8_0068B630(); virtual void vfn_0xac_0068B630(); virtual void vfn_0xb0_0068B630(); virtual void vfn_0xb4_0068B630(); virtual void vfn_0xb8_0068B630(); virtual void vfn_0xbc_0068B630(); virtual void vfn_0xc0_0068B630(); virtual void vfn_0xc4_0068B630(); virtual void vfn_0xc8_0068B630(); virtual void vfn_0xcc_0068B630(); virtual void vfn_0xd0_0068B630(); virtual void vfn_0xd4_0068B630(); virtual void vfn_0xd8_0068B630(); virtual void vfn_0xdc_0068B630(); virtual void vfn_0xe0_0068B630(); virtual void vfn_0xe4_0068B630(); virtual void vfn_0xe8_0068B630(); virtual void vfn_0xec_0068B630(); virtual void vfn_0xf0_0068B630(); virtual void vfn_0xf4_0068B630(); virtual void vfn_0xf8_0068B630(); virtual void vfn_0xfc_0068B630(); virtual void vfn_0x100_0068B630(); virtual void vfn_0x104_0068B630(); virtual void vfn_0x108_0068B630(); virtual void vfn_0x10c_0068B630(); virtual void vfn_0x110_0068B630(); virtual cISC4TrafficSimulator_0068B630 *GetTrafficSimulator(); };   // +0x114
struct cISC4RegionalDemand_0068B630 { virtual void vfn_0x00_0068B630(); virtual void vfn_0x04_0068B630(); virtual void vfn_0x08_0068B630(); virtual void vfn_0x0c_0068B630(); virtual void vfn_0x10_0068B630(); virtual void vfn_0x14_0068B630(); virtual void vfn_0x18_0068B630(); virtual void vfn_0x1c_0068B630(); virtual void vfn_0x20_0068B630(); virtual void vfn_0x24_0068B630(); virtual __int64 vfn_0x28(); virtual __int64 vfn_0x2c(); };
struct cISC4DemandSource_0068B630 { virtual void vfn_0x00_0068B630(); virtual void vfn_0x04_0068B630(); virtual void vfn_0x08_0068B630(); virtual void vfn_0x0c_0068B630(); virtual void vfn_0x10_0068B630(); virtual void vfn_0x14_0068B630(); virtual void vfn_0x18_0068B630(); virtual void vfn_0x1c_0068B630(); virtual void vfn_0x20_0068B630(); virtual void vfn_0x24_0068B630(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30_0068B630(); virtual void vfn_0x34_0068B630(); virtual void vfn_0x38_0068B630(); virtual void vfn_0x3c_0068B630(); virtual void vfn_0x40_0068B630(); virtual void vfn_0x44_0068B630(); virtual void vfn_0x48_0068B630(); virtual void vfn_0x4c_0068B630(); virtual cISC4RegionalDemand_0068B630 *GetRegionalDemand(int kind); };   // +0x50
struct cSC4AirportDeveloper_0068B630
{
	char pad_0x0[0x28];
	cISC4City_0068B630 *city;                 // +0x28
	int pad_0x2c;
	cISC4DemandSource_0068B630 *demandSource;  // +0x30
	char pad_0x34[0x10];
	PortLotList_0068B630 lots;                // +0x44
	void DoMonthlyTick();
};
#pragma code_seg(".text$0068B630")
void cSC4AirportDeveloper_0068B630::DoMonthlyTick()
{
	if (!lots.empty())
	{
		cISC4TrafficSimulator_0068B630 *reader = city->GetTrafficSimulator();
		std::vector<int> demandA, demandB;
		reader->GetOccupantCountForAllSubnetworks(0x3320, demandA);
		reader->GetOccupantCountForAllSubnetworks(0x3330, demandB);
		int count = demandA.size();
		PortLotList_0068B630 *lotsByDestination = new PortLotList_0068B630[count];
		std::vector<int> destinations;
		for (PortLotList_0068B630::iterator it = lots.begin(), last = lots.end(); it != last; ++it)
		{
			cPortLot_0068B630 *lot = *it;
			lot->monthlyShare = 0;
			cISC4Occupant_0068B630 *occupant = lot->GetOccupant();
			reader->GetSubnetworksForLot(occupant, destinations);
			if (!destinations.empty())
			{
				for (std::vector<int>::iterator destination = destinations.begin(); destination != destinations.end(); ++destination)
					lotsByDestination[*destination].push_back(lot);
				destinations.clear();
			}
		}
		float scale = 1.0f;
		cISC4RegionalDemand_0068B630 *regional = demandSource->GetRegionalDemand(1);
		if (regional)
		{
			float supply = (float)regional->vfn_0x2c();
			float demand = (float)regional->vfn_0x28();
			if (demand > 0.0f)
				scale = supply / demand;
		}
		for (int i = 0; i < count; ++i)
		{
			PortLotList_0068B630 &group = lotsByDestination[i];
			if (!group.empty())
			{
				int totalCapacity = 0;
				for (PortLotList_0068B630::iterator it = group.begin(); it != group.end(); ++it)
					totalCapacity += (*it)->GetCapacity();
				// scaled in place: the binary keeps the scaled value in the same slot
				totalCapacity = (int)(totalCapacity * scale);
				unsigned int total = demandA[i] + demandB[i];
				for (PortLotList_0068B630::iterator it = group.begin(); it != group.end(); ++it)
				{
					cPortLot_0068B630 *lot = *it;
					unsigned int capacity = (unsigned int)(lot->GetCapacity() * scale);
					lot->monthlyShare += (int)((float)capacity / totalCapacity * total);
				}
				group.clear();
			}
		}
		delete[] lotsByDestination;
		demandA.clear();
		demandB.clear();
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
