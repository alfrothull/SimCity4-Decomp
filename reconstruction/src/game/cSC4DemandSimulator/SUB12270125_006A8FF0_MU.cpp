#include <algorithm>
#include <list>
#include <map>
#include <vector>
struct cIGZUnknown { virtual bool QueryInterface(unsigned long iid, void **out); virtual unsigned long AddRef(); virtual unsigned long Release(); };
struct cISC4RegionalCity_006A8FF0 : cIGZUnknown
{
	virtual void vfn_0x0c_006A8FF0(); virtual void vfn_0x10_006A8FF0();
	virtual bool GetPosition(int &x, int &z);                       // +0x14
	virtual void vfn_0x18_006A8FF0();
	virtual bool GetCitySize(int &x, int &z);                           // +0x1c
	virtual void vfn_0x20_006A8FF0(); virtual void vfn_0x24_006A8FF0(); virtual void vfn_0x28_006A8FF0(); virtual void vfn_0x2c_006A8FF0(); virtual void vfn_0x30_006A8FF0(); virtual void vfn_0x34_006A8FF0(); virtual void vfn_0x38_006A8FF0(); virtual void vfn_0x3c_006A8FF0();
	virtual float GetTaxRate(unsigned long demandId);              // +0x40
	virtual void vfn_0x44_006A8FF0();
	virtual int GetAllowableExtrapolation(unsigned long demandId);               // +0x48
	virtual void ExtrapolateGrowth(unsigned long demandId, float amount);   // +0x4c
};
struct cISC4App_006A8FF0_006A8FF0
{
	virtual void vfn_0x00_006A8FF0(); virtual void vfn_0x04_006A8FF0(); virtual void vfn_0x08_006A8FF0(); virtual void vfn_0x0c_006A8FF0(); virtual void vfn_0x10_006A8FF0(); virtual void vfn_0x14(); virtual void vfn_0x18_006A8FF0(); virtual void vfn_0x1c_006A8FF0(); virtual void vfn_0x20_006A8FF0(); virtual void vfn_0x24_006A8FF0(); virtual void vfn_0x28_006A8FF0(); virtual void vfn_0x2c_006A8FF0(); virtual void vfn_0x30_006A8FF0(); virtual void vfn_0x34_006A8FF0(); virtual void vfn_0x38_006A8FF0(); virtual void vfn_0x3c_006A8FF0(); virtual void vfn_0x40_006A8FF0(); virtual void vfn_0x44_006A8FF0(); virtual void vfn_0x48(); virtual void vfn_0x4c_006A8FF0(); virtual void vfn_0x50_006A8FF0(); virtual void vfn_0x54_006A8FF0(); virtual void vfn_0x58_006A8FF0(); virtual void vfn_0x5c_006A8FF0(); virtual void vfn_0x60_006A8FF0(); virtual void vfn_0x64_006A8FF0(); virtual void vfn_0x68_006A8FF0(); virtual void vfn_0x6c_006A8FF0(); virtual void vfn_0x70_006A8FF0(); virtual void vfn_0x74_006A8FF0(); virtual void vfn_0x78_006A8FF0(); virtual void vfn_0x7c_006A8FF0(); virtual void vfn_0x80_006A8FF0(); virtual void vfn_0x84_006A8FF0(); virtual void vfn_0x88_006A8FF0(); virtual void vfn_0x8c_006A8FF0();
	virtual cISC4RegionalCity_006A8FF0 *GetRegionalCity();                   // +0x90
};
struct cISC4Demand_006A8FF0
{
	virtual void vfn_0x00_006A8FF0(); virtual void vfn_0x04_006A8FF0(); virtual void vfn_0x08_006A8FF0(); virtual void vfn_0x0c_006A8FF0(); virtual void vfn_0x10_006A8FF0(); virtual void vfn_0x14(); virtual void vfn_0x18_006A8FF0(); virtual void vfn_0x1c_006A8FF0();
	virtual float QuerySupplyValue();                               // +0x20
	virtual float QueryDemandValue();                               // +0x24
	virtual void vfn_0x28_006A8FF0(); virtual void vfn_0x2c_006A8FF0(); virtual void vfn_0x30_006A8FF0(); virtual void vfn_0x34_006A8FF0(); virtual void vfn_0x38_006A8FF0(); virtual void vfn_0x3c_006A8FF0();
	virtual void AddToSupplyValue(float value);                     // +0x40
};
struct cDemandEntry_006A8FF0   // neutral name, the class is not known
{
	virtual void vfn_0x00_006A8FF0(); virtual void vfn_0x04_006A8FF0(); virtual void vfn_0x08_006A8FF0(); virtual void vfn_0x0c_006A8FF0(); virtual void vfn_0x10_006A8FF0();
	virtual int vfn_0x14();                                         // +0x14
	virtual unsigned long GetId();                                  // +0x18
	virtual void vfn_0x1c_006A8FF0(); virtual void vfn_0x20_006A8FF0(); virtual void vfn_0x24_006A8FF0(); virtual void vfn_0x28_006A8FF0(); virtual void vfn_0x2c_006A8FF0(); virtual void vfn_0x30_006A8FF0(); virtual void vfn_0x34_006A8FF0(); virtual void vfn_0x38_006A8FF0(); virtual void vfn_0x3c_006A8FF0();
	virtual void vfn_0x40_006A8FF0(); virtual void vfn_0x44_006A8FF0();
	virtual cISC4Demand_006A8FF0 *vfn_0x48();                          // +0x48
};
typedef std::map<unsigned long, cDemandEntry_006A8FF0 *> DemandMap_006A8FF0;
struct cISC4DemandSource_006A8FF0
{
	virtual void vfn_0x00_006A8FF0(); virtual void vfn_0x04_006A8FF0(); virtual void vfn_0x08_006A8FF0(); virtual void vfn_0x0c_006A8FF0(); virtual void vfn_0x10_006A8FF0(); virtual void vfn_0x14(); virtual void vfn_0x18_006A8FF0(); virtual void vfn_0x1c_006A8FF0(); virtual void vfn_0x20_006A8FF0(); virtual void vfn_0x24_006A8FF0(); virtual void vfn_0x28_006A8FF0(); virtual void vfn_0x2c_006A8FF0(); virtual void vfn_0x30_006A8FF0(); virtual void vfn_0x34_006A8FF0(); virtual void vfn_0x38_006A8FF0(); virtual void vfn_0x3c_006A8FF0(); virtual void vfn_0x40_006A8FF0(); virtual void vfn_0x44_006A8FF0(); virtual void vfn_0x48(); virtual void vfn_0x4c_006A8FF0(); virtual void vfn_0x50_006A8FF0(); virtual void vfn_0x54_006A8FF0(); virtual void vfn_0x58_006A8FF0(); virtual void vfn_0x5c_006A8FF0(); virtual void vfn_0x60_006A8FF0(); virtual void vfn_0x64_006A8FF0(); virtual void vfn_0x68_006A8FF0(); virtual void vfn_0x6c_006A8FF0(); virtual void vfn_0x70_006A8FF0(); virtual void vfn_0x74_006A8FF0(); virtual void vfn_0x78_006A8FF0(); virtual void vfn_0x7c_006A8FF0(); virtual void vfn_0x80_006A8FF0(); virtual void vfn_0x84_006A8FF0();
	virtual DemandMap_006A8FF0 &GetDemands();                                // +0x88
	virtual void vfn_0x8c_006A8FF0(); virtual void vfn_0x90_006A8FF0(); virtual void vfn_0x94_006A8FF0(); virtual void vfn_0x98_006A8FF0(); virtual void vfn_0x9c_006A8FF0(); virtual void vfn_0xa0_006A8FF0(); virtual void vfn_0xa4_006A8FF0(); virtual void vfn_0xa8_006A8FF0(); virtual void vfn_0xac_006A8FF0(); virtual void vfn_0xb0_006A8FF0(); virtual void vfn_0xb4_006A8FF0(); virtual void vfn_0xb8_006A8FF0(); virtual void vfn_0xbc_006A8FF0(); virtual void vfn_0xc0_006A8FF0(); virtual void vfn_0xc4_006A8FF0(); virtual void vfn_0xc8_006A8FF0(); virtual void vfn_0xcc_006A8FF0();
	virtual unsigned long GetLastExportDate(unsigned long demandId); // +0xd0
};
struct cISC4Date_006A8FF0
{
	virtual void vfn_0x00_006A8FF0(); virtual void vfn_0x04_006A8FF0(); virtual void vfn_0x08_006A8FF0(); virtual void vfn_0x0c_006A8FF0(); virtual void vfn_0x10_006A8FF0(); virtual void vfn_0x14(); virtual void vfn_0x18_006A8FF0(); virtual void vfn_0x1c_006A8FF0(); virtual void vfn_0x20_006A8FF0(); virtual void vfn_0x24_006A8FF0(); virtual void vfn_0x28_006A8FF0(); virtual void vfn_0x2c_006A8FF0(); virtual void vfn_0x30_006A8FF0(); virtual void vfn_0x34_006A8FF0(); virtual void vfn_0x38_006A8FF0(); virtual void vfn_0x3c_006A8FF0(); virtual void vfn_0x40_006A8FF0(); virtual void vfn_0x44_006A8FF0(); virtual void vfn_0x48(); virtual void vfn_0x4c_006A8FF0(); virtual void vfn_0x50_006A8FF0(); virtual void vfn_0x54_006A8FF0(); virtual void vfn_0x58_006A8FF0(); virtual void vfn_0x5c_006A8FF0(); virtual void vfn_0x60_006A8FF0(); virtual void vfn_0x64_006A8FF0();
	virtual unsigned long GetDayNumber();                           // +0x68
};
struct cISC4Simulator_006A8FF0
{
	virtual void vfn_0x00_006A8FF0(); virtual void vfn_0x04_006A8FF0(); virtual void vfn_0x08_006A8FF0(); virtual void vfn_0x0c_006A8FF0(); virtual void vfn_0x10_006A8FF0(); virtual void vfn_0x14(); virtual void vfn_0x18_006A8FF0();
	virtual cISC4Date_006A8FF0 *GetSimDate();                                   // +0x1c
};
struct cISC4HistoryWarehouse_006A8FF0
{
	virtual void vfn_0x00_006A8FF0(); virtual void vfn_0x04_006A8FF0(); virtual void vfn_0x08_006A8FF0(); virtual void vfn_0x0c_006A8FF0(); virtual void vfn_0x10_006A8FF0(); virtual void vfn_0x14(); virtual void vfn_0x18_006A8FF0(); virtual void vfn_0x1c_006A8FF0(); virtual void vfn_0x20_006A8FF0(); virtual void vfn_0x24_006A8FF0(); virtual void vfn_0x28_006A8FF0(); virtual void vfn_0x2c_006A8FF0();
	virtual void RecordHistoryData(unsigned long id, int value);             // +0x30
};
extern cISC4App_006A8FF0_006A8FF0 *gSC4App_006A8FF0_006A8FF0;                        // 0xB43C94
extern cISC4Simulator_006A8FF0 *gSimulator_006A8FF0;              // 0xB43D5C
extern cISC4HistoryWarehouse_006A8FF0 *gHistoryWarehouse_006A8FF0;     // 0xB43DC0
// orders the neighbour cities by the capacity stored in the map
struct CapacityOrder_006A8FF0
{
	std::map<cISC4RegionalCity_006A8FF0 *, float> capacity;
	bool operator()(cISC4RegionalCity_006A8FF0 *a, cISC4RegionalCity_006A8FF0 *b);
};
// the game's std::sort for the predicate above
void __cdecl SortByCapacity_006A8FF0(cISC4RegionalCity_006A8FF0 **first, cISC4RegionalCity_006A8FF0 **last, CapacityOrder_006A8FF0 order);   // 0x6A8F40
class cSC4DemandSimulator_006A8FF0
{
public:
	void ExportDemand();
	void RecordExport_006A8FF0(cISC4RegionalCity_006A8FF0 *city, unsigned long demandId, float amount);        // 0x6A68E0
	void RecordExportOffsets_006A8FF0(cISC4RegionalCity_006A8FF0 *city, unsigned long demandId, float amount); // 0x6A6AF0
	char pad_0x00[0x3c];
	cISC4DemandSource_006A8FF0 *demandSource;                // +0x3c
	char pad_0x40[0x10];
	std::map<unsigned long, cISC4Demand_006A8FF0 *> exported; // +0x50
	char pad_0x5c[0x40];
	std::list<cISC4RegionalCity_006A8FF0 *> neighbors;       // +0x9c
};
#pragma code_seg(".text$006A8FF0")
void cSC4DemandSimulator_006A8FF0::ExportDemand()
{
	cISC4RegionalCity_006A8FF0 *city = gSC4App_006A8FF0_006A8FF0->GetRegionalCity();
	if (city)
		city->AddRef();
	int cityX, cityZ, citySizeX, citySizeZ;
	city->GetPosition(cityX, cityZ);
	city->GetCitySize(citySizeX, citySizeZ);
	{
		std::vector<cISC4RegionalCity_006A8FF0 *> sorted;
		for (std::list<cISC4RegionalCity_006A8FF0 *>::iterator it = neighbors.begin(); it != neighbors.end(); ++it)
		{
			cISC4RegionalCity_006A8FF0 *neighbor = *it;
			sorted.push_back(neighbor);
		}
		CapacityOrder_006A8FF0 order;
		int residential = 0;
		int commercial = 0;
		int industrial = 0;
		DemandMap_006A8FF0 &demands = demandSource->GetDemands();
		for (DemandMap_006A8FF0::iterator demand = demands.begin(); demand != demands.end(); ++demand)
		{
			cDemandEntry_006A8FF0 *source = demand->second;
			unsigned long id = source->GetId();
			unsigned long lastExport = demandSource->GetLastExportDate(id);
			unsigned long today = gSimulator_006A8FF0->GetSimDate()->GetDayNumber();
			if (today > lastExport && today - lastExport > 65)
			{
				cISC4Demand_006A8FF0 *regionalDemand = source->vfn_0x48();
				float remaining = regionalDemand->QueryDemandValue() - regionalDemand->QuerySupplyValue();
				if (remaining >= 10.0f)
				{
					for (std::list<cISC4RegionalCity_006A8FF0 *>::iterator it = neighbors.begin(); it != neighbors.end(); ++it)
					{
						cISC4RegionalCity_006A8FF0 *neighbor = *it;
						int x, z, sizeX, sizeZ;
						neighbor->GetPosition(x, z);
						neighbor->GetCitySize(sizeX, sizeZ);
						float capacity = neighbor->GetTaxRate(id) * 3.0f;
						order.capacity[neighbor] = capacity;
					}
					SortByCapacity_006A8FF0(sorted.begin(), sorted.end(), order);
					for (std::vector<cISC4RegionalCity_006A8FF0 *>::iterator it = sorted.begin(); it != sorted.end(); ++it)
					{
						cISC4RegionalCity_006A8FF0 *neighbor = *it;
						int amount = neighbor->GetAllowableExtrapolation(id);
						if (amount > 1000.0f)
							amount = 1000;
						if (amount > remaining)
							amount = (int)remaining;
						float exportAmount = (float)amount;
						if (amount >= 10.0f)
						{
							unsigned long exportId = id + 0x10000;
							neighbor->ExtrapolateGrowth(id, exportAmount);
							exported[exportId]->AddToSupplyValue(exportAmount);
							remaining -= exportAmount;
							switch (source->vfn_0x14())
							{
							case 1: residential += amount; break;
							case 2: commercial += amount; break;
							case 3: industrial += amount; break;
							}
							RecordExport_006A8FF0(neighbor, id, exportAmount);
							RecordExportOffsets_006A8FF0(neighbor, id, exportAmount);
						}
						if (remaining < 10.0f)
							break;
					}
				}
			}
		}
		cISC4HistoryWarehouse_006A8FF0 *statistics = gHistoryWarehouse_006A8FF0;
		statistics->RecordHistoryData(0xaa772f1d, residential);
		statistics->RecordHistoryData(0x6a774f64, commercial);
		statistics->RecordHistoryData(0xca774f69, industrial);
	}
	city->Release();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// improves: 006A8FF0
// submitted: noratheexplora; model Claude Opus 5.6
