// cSC4TractDeveloper_00708C00: proposes developments that divide a single lot into several equal ones
#include <vector>
#include <map>
#include <set>
#include "cISC4GrowthDeveloper.h"
#include "cISC4LandValueSimulator.h"
#include "cISC4Lot.h"

struct SC4Rect_00708C00
{
	int left, top, right, bottom;
	int Width() const { return right - left + 1; }
	int Height() const { return bottom - top + 1; }
};
// cISC4BuildingDevelopmentSimulator_00708C00::ConstructionProfile_00708C00; only the fields read here are known, the size comes from the frame
struct ConstructionProfile_00708C00
{
	int purpose;
	char pad_0x04[0xc];
	uint8_t minLandValue, maxLandValue;               // +0x10
	char pad_0x12[0x24 - 0x12];
};
struct BuildingClass_00708C00 { int purpose; int wealth; };
class cISC4LotConfiguration
{
public:
	virtual void vfn_0x00_00708C00(); virtual void vfn_0x04_00708C00(); virtual void vfn_0x08_00708C00(); virtual void vfn_0x0c_00708C00(); virtual void vfn_0x10_00708C00();
	virtual void vfn_0x14_00708C00(); virtual void vfn_0x18_00708C00();
	virtual void GetSize(uint32_t &width, uint32_t &depth);   // +0x1c
	virtual float GetMaximumSlope();   // +0x20
	virtual float GetMinimumSlope();   // +0x24
	virtual void vfn_0x28_00708C00();
	virtual uint8_t GetGrowthStage();   // +0x2c
};
class cISC4BuildingDevelopmentSimulator_00708C00
{
public:
	virtual void vfn_0x00_00708C00(); virtual void vfn_0x04_00708C00(); virtual void vfn_0x08_00708C00(); virtual void vfn_0x0c_00708C00(); virtual void vfn_0x10_00708C00();
	virtual void vfn_0x14_00708C00(); virtual void vfn_0x18_00708C00(); virtual void vfn_0x1c(); virtual void vfn_0x20_00708C00(); virtual void vfn_0x24_00708C00();
	virtual void vfn_0x28_00708C00(); virtual void vfn_0x2c_00708C00(); virtual void vfn_0x30_00708C00(); virtual void vfn_0x34(); virtual void vfn_0x38_00708C00();
	virtual void vfn_0x3c_00708C00(); virtual void vfn_0x40_00708C00(); virtual void vfn_0x44_00708C00(); virtual void vfn_0x48_00708C00(); virtual void vfn_0x4c_00708C00();
	virtual void vfn_0x50(); virtual void vfn_0x54_00708C00(); virtual void vfn_0x58_00708C00(); virtual void vfn_0x5c_00708C00(); virtual void vfn_0x60_00708C00();
	virtual void vfn_0x64_00708C00(); virtual void vfn_0x68_00708C00(); virtual void vfn_0x6c_00708C00(); virtual void vfn_0x70_00708C00(); virtual void vfn_0x74_00708C00();
	virtual void vfn_0x78_00708C00(); virtual void vfn_0x7c_00708C00(); virtual void vfn_0x80_00708C00(); virtual void vfn_0x84_00708C00(); virtual void vfn_0x88_00708C00();
	virtual void vfn_0x8c_00708C00(); virtual void vfn_0x90_00708C00(); virtual void vfn_0x94_00708C00(); virtual void vfn_0x98_00708C00();
	virtual const BuildingClass_00708C00 *vfn_0x9c(uint32_t buildingType);   // +0x9c
};
class cISC4LotManager_00708C00
{
public:
	virtual void vfn_0x00_00708C00(); virtual void vfn_0x04_00708C00(); virtual void vfn_0x08_00708C00(); virtual void vfn_0x0c_00708C00(); virtual void vfn_0x10_00708C00();
	virtual void vfn_0x14_00708C00(); virtual void vfn_0x18_00708C00(); virtual void vfn_0x1c(); virtual void vfn_0x20_00708C00(); virtual void vfn_0x24_00708C00();
	virtual void vfn_0x28_00708C00(); virtual void vfn_0x2c_00708C00(); virtual void vfn_0x30_00708C00(); virtual void vfn_0x34(); virtual void vfn_0x38_00708C00();
	virtual void vfn_0x3c_00708C00(); virtual void vfn_0x40_00708C00(); virtual void vfn_0x44_00708C00(); virtual void vfn_0x48_00708C00(); virtual void vfn_0x4c_00708C00();
	virtual int vfn_0x50(int x, int z, int width, int depth, int a, int b, int c);   // +0x50
};
class cISC4ZoneManager_00708C00
{
public:
	virtual void vfn_0x00_00708C00(); virtual void vfn_0x04_00708C00(); virtual void vfn_0x08_00708C00(); virtual void vfn_0x0c_00708C00(); virtual void vfn_0x10_00708C00();
	virtual void vfn_0x14_00708C00(); virtual void vfn_0x18_00708C00(); virtual void vfn_0x1c(); virtual void vfn_0x20_00708C00(); virtual void vfn_0x24_00708C00();
	virtual void vfn_0x28_00708C00(); virtual void vfn_0x2c_00708C00();
	virtual int GetZoneType(int x, int z);   // +0x30
};
// result of slot 0x34 of the traffic simulator
class cTrafficCellMap_00708C00
{
public:
	virtual void vfn_0x00_00708C00(); virtual void vfn_0x04_00708C00(); virtual void vfn_0x08_00708C00(); virtual void vfn_0x0c_00708C00(); virtual void vfn_0x10_00708C00();
	virtual void vfn_0x14_00708C00(); virtual void vfn_0x18_00708C00();
	virtual bool vfn_0x1c(int x, int z);   // +0x1c
};
class cISC4TrafficSimulator_00708C00
{
public:
	virtual void vfn_0x00_00708C00(); virtual void vfn_0x04_00708C00(); virtual void vfn_0x08_00708C00(); virtual void vfn_0x0c_00708C00(); virtual void vfn_0x10_00708C00();
	virtual void vfn_0x14_00708C00(); virtual void vfn_0x18_00708C00(); virtual void vfn_0x1c(); virtual void vfn_0x20_00708C00(); virtual void vfn_0x24_00708C00();
	virtual void vfn_0x28_00708C00(); virtual void vfn_0x2c_00708C00(); virtual void vfn_0x30_00708C00();
	virtual cTrafficCellMap_00708C00 *vfn_0x34();   // +0x34
};
struct tProposal_00708C00
{
	int kind;
	cISC4Lot *lot;                                    // +0x04
	int x, z;                                         // +0x08
	int facing;                                       // +0x10
	uint8_t width, depth;                             // +0x14
	char pad_0x16[0x6c - 0x16];
	uint8_t repeatCount;                              // +0x6c
};
struct cSubdivisionStatistics_00708C00
{
	char pad_0x00[0x0c];
	int wrongSize;                                    // +0x0c
	char pad_0x10[0x18 - 0x10];
	int wrongZone;                                    // +0x18
	char pad_0x1c[0x28 - 0x1c];
	int wrongSlope;                                   // +0x28
	char pad_0x2c[0x6c - 0x2c];
	int accepted;                                     // +0x6c
};
struct cDeveloperStatistics_00708C00
{
	char pad_0x00[0x3c];
	cSubdivisionStatistics_00708C00 *subdivision;              // +0x3c
	char pad_0x40[0x60 - 0x40];
	std::vector<int> lotResults;                      // +0x60
};
bool PurposeMatchesZone_00708C00(int purpose, int zone);           // 0x00695390
bool ZoneAllowsGrowthStage_00708C00(int stage, int zone);          // 0x00695340
tProposal_00708C00 *NewProposal_00708C00();                             // 0x00707D90
void DeleteProposal_00708C00(tProposal_00708C00 *proposal);             // 0x00707320
class cSC4TractDeveloper_00708C00
{
public:
	int ProposeForSubdividedLots();
	int IsLotSuitable(cISC4Lot *lot, bool useCache);  // 0x00707A60
	void FindNetworks_00708C00(tProposal_00708C00 *proposal);           // 0x00705040
	int EvaluateProposal_00708C00(cISC4LotConfiguration *configuration, tProposal_00708C00 *proposal, int mode);   // 0x00706500

	char pad_0x00[0x1c];
	cISC4BuildingDevelopmentSimulator_00708C00 *buildingDevelopmentSim;   // +0x1c
	cISC4LandValueSimulator *landValueSim;            // +0x20
	char pad_0x24[8];
	cISC4LotManager_00708C00 *lotManager;                      // +0x2c
	char pad_0x30[8];
	cISC4TrafficSimulator_00708C00 *trafficSim;                // +0x38
	cISC4ZoneManager_00708C00 *zoneManager;                    // +0x3c
	char pad_0x40[0x6c - 0x40];
	bool anyWealth;                                   // +0x6c
	char pad_0x6d[0x80 - 0x6d];
	cISC4GrowthDeveloper *growthDeveloper;            // +0x80
	char pad_0x84[8];
	int stage;                                        // +0x8c
	char pad_0x90[8];
	int wealth;                                       // +0x98
	int purpose;                                      // +0x9c
	char pad_0xa0[0xcc - 0xa0];
	std::set<cISC4Lot *> lots;                        // +0xcc
	std::set<cISC4LotConfiguration *> configurations; // +0xd8
	std::vector<tProposal_00708C00 *> proposals;               // +0xe4
	char pad_0xf0[8];
	int rejectedLandValue;                            // +0xf8
	char pad_0xfc[0x10c - 0xfc];
	std::map<cISC4Lot *, int> lotResults;             // +0x10c
	char pad_0x118[0x170 - 0x118];
	cDeveloperStatistics_00708C00 *statistics;                 // +0x170
};
// body of 0x00707A60, matched out of line with the same statements; GetZoneType returns an int here (0x00708C00 passes it on
// unextended), so the sign extension of its low byte shows the int8_t local
inline int cSC4TractDeveloper_00708C00::IsLotSuitable(cISC4Lot *lot, bool useCache)
{
	if (useCache)
	{
		std::map<cISC4Lot *, int>::iterator cached = lotResults.find(lot);
		if (cached != lotResults.end())
			return (*cached).second;
	}
	int x, z;
	ConstructionProfile_00708C00 profile;
	int result = 0x1b;
	lot->GetLocation(x, z);
	growthDeveloper->GetConstructionInfo(reinterpret_cast<cISC4BuildingDevelopmentSimulator::ConstructionProfile &>(profile));
	int8_t zone = zoneManager->GetZoneType(x, z);
	if (!PurposeMatchesZone_00708C00(profile.purpose, zone))
		result = 6;
	if (result == 0x1b)
	{
		if (useCache && lot->IsInLivableState() && lot->GetDaysSinceLastStateChange() < 180)
			result = 0x13;
	}
	if (result == 0x1b)
	{
		if (profile.minLandValue || profile.maxLandValue)
		{
			int value = landValueSim->GetLandValue(x, z);
			if (value < profile.minLandValue || value > profile.maxLandValue)
			{
				rejectedLandValue = value;
				result = 0x16;
			}
		}
	}
	if (result == 0x1b)
	{
		int state = lot->GetState();
		if (state == 2 || state >= 5)
			result = 4;
	}
	if (result == 0x1b)
	{
		SC4Rect_00708C00 bounds;
		lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(bounds));
		int test = lotManager->vfn_0x50(bounds.left, bounds.top, bounds.Width(), bounds.Height(), 0, 0, 0);
		if (test != 8 && test != 7)
		{
			switch (test)
			{
			case 0: result = 0; break;
			case 1: result = 4; break;
			case 2: result = 6; break;
			case 3: result = 3; break;
			default: result = 0; break;
			}
		}
	}
	if (result == 0x1b && lot->HasCapacity())
	{
		uint32_t building = lot->GetBuildingType(false);
		if (building)
		{
			const BuildingClass_00708C00 *type = buildingDevelopmentSim->vfn_0x9c(building);
			if (type->purpose == 5 || (type->purpose == 7 && purpose == 6))
				result = 0xf;
			else
			{
				if (useCache)
				{
					if (!anyWealth && wealth != type->wealth)
						result = 0x10;
					if (result == 0x1b)
					{
						if (wealth < type->wealth || (type->purpose != purpose && wealth <= type->wealth))
							result = 0x10;
					}
				}
				if (result == 0x1b)
				{
					if (lot->IsHistorical())
						result = 0x12;
				}
				if (result == 0x1b)
				{
					cISC4LotConfiguration *configuration = lot->GetLotConfiguration();
					if (configuration)
					{
						uint8_t oldStage = configuration->GetGrowthStage();
						bool higher = type->wealth == wealth ? stage > oldStage : stage >= oldStage;
						if (!higher)
							result = 0x11;
					}
				}
			}
		}
		else
			result = 4;
	}
	if (result == 0x1b)
	{
		int lotPurpose = growthDeveloper->GetPurpose();
		bool accessible;
		if (lotPurpose != 1)
		{
			if (lotPurpose > 5 && lotPurpose <= 8)
				accessible = lot->HasOrganicRoadAccess(lotPurpose);
			else
				accessible = lot->HasRoadAccess();
		}
		else
			accessible = trafficSim->vfn_0x34()->vfn_0x1c(x, z);
		if (!accessible)
			result = 0x15;
	}
	if (useCache)
		lotResults[lot] = result;
	++statistics->lotResults[result];
	return result;
}
#pragma code_seg(".text$00708C00")
int cSC4TractDeveloper_00708C00::ProposeForSubdividedLots()
{
	int best = 0;
	for (std::set<cISC4Lot *>::iterator it = lots.begin(); it != lots.end(); ++it)
	{
		cISC4Lot *lot = *it;
		uint8_t lotWidth, lotDepth;
		lot->GetSize(lotWidth, lotDepth);
		int x, z;
		lot->GetLocation(x, z);
		float slope = lot->GetSlope();
		int result = IsLotSuitable(lot, true);
		if (result != 0x1b)
		{
			if (result > best)
				best = result;
		}
		else
		{
			for (std::set<cISC4LotConfiguration *>::iterator current = configurations.begin(); current != configurations.end(); ++current)
			{
				cISC4LotConfiguration *configuration = *current;
				uint32_t width, depth;
				configuration->GetSize(width, depth);
				if (lotWidth >= width && lotDepth >= depth && (lotWidth != width || lotDepth != depth))
				{
					if (lotWidth % width == 0 && lotDepth == depth)
					{
						int stage = configuration->GetGrowthStage();
						if (!ZoneAllowsGrowthStage_00708C00(stage, zoneManager->GetZoneType(x, z)))
						{
							++statistics->subdivision->wrongZone;
							if (best < 6)
								best = 6;
						}
						else
						{
							float minimum = configuration->GetMinimumSlope();
							float maximum = configuration->GetMaximumSlope();
							if (!(slope < minimum || slope > maximum))
							{
								uint32_t repeatCount = lotWidth / width;
								tProposal_00708C00 *proposal = NewProposal_00708C00();
								proposal->kind = 4;
								proposal->lot = lot;
								proposal->width = width;
								proposal->depth = depth;
								proposal->facing = lot->GetFacing();
								proposal->lot->GetLocation(proposal->x, proposal->z);
								proposal->repeatCount = repeatCount;
								FindNetworks_00708C00(proposal);
								if (EvaluateProposal_00708C00(configuration, proposal, 0) == 0x1b)
								{
									proposals.push_back(proposal);
									++statistics->subdivision->accepted;
									best = 0x1b;
								}
								else
									DeleteProposal_00708C00(proposal);
							}
							else
							{
								++statistics->subdivision->wrongSlope;
								if (best < 10)
									best = 10;
							}
						}
					}
					else
					{
						++statistics->subdivision->wrongSize;
						if (best < 3)
							best = 3;
					}
				}
				else
				{
					++statistics->subdivision->wrongSize;
					if (best < 3)
						best = 3;
				}
			}
		}
	}
	return best;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
