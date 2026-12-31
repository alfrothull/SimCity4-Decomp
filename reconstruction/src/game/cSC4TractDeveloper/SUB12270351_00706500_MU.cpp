//@@block 00706500
#include <vector>
#include "cISC4Lot.h"

class cSC4LotConfiguration_00706500
{
public:
	virtual void vfn_0x00_00706500(); virtual void vfn_0x04_00706500(); virtual void vfn_0x08_00706500(); virtual void vfn_0x0c_00706500();
	virtual void vfn_0x10_00706500(); virtual void vfn_0x14_00706500(); virtual void vfn_0x18_00706500();
	virtual void GetSize(int *width, int *depth);
	virtual float GetMaximumSlope();
	virtual float GetMinimumSlope();
	virtual void vfn_0x28_00706500();
	virtual unsigned char GetGrowthStage();
	virtual void vfn_0x30_00706500(); virtual void vfn_0x34_00706500(); virtual void vfn_0x38_00706500();
	virtual bool IsCompatibleWithZoneType(int zone);
	virtual bool IsCompatibleWithWealthType(int wealth);
	virtual void vfn_0x44_00706500(); virtual void vfn_0x48_00706500(); virtual void vfn_0x4c_00706500(); virtual void vfn_0x50_00706500();
	virtual void GetRequiredRoads(std::vector<bool> &corners);
};
class cISC4LotDeveloper_00706500
{
public:
	virtual void vfn_0x00_00706500(); virtual void vfn_0x04_00706500(); virtual void vfn_0x08_00706500(); virtual void vfn_0x0c_00706500();
	virtual void vfn_0x10_00706500(); virtual void vfn_0x14_00706500(); virtual void vfn_0x18_00706500(); virtual void vfn_0x1c_00706500();
	virtual void vfn_0x20_00706500(); virtual void vfn_0x24_00706500(); virtual void vfn_0x28_00706500(); virtual void vfn_0x2c_00706500();
	virtual void vfn_0x30_00706500(); virtual void vfn_0x34_00706500(); virtual void vfn_0x38_00706500(); virtual void vfn_0x3c_00706500();
	virtual void vfn_0x40_00706500(); virtual void vfn_0x44_00706500(); virtual void vfn_0x48_00706500(); virtual void vfn_0x4c_00706500();
	virtual void vfn_0x50_00706500(); virtual void vfn_0x54_00706500(); virtual void vfn_0x58_00706500(); virtual void vfn_0x5c_00706500();
	virtual void vfn_0x60_00706500(); virtual void vfn_0x64_00706500(); virtual void vfn_0x68_00706500(); virtual void vfn_0x6c_00706500();
	virtual void vfn_0x70_00706500();
	virtual float GetAreaSlope(const void *box, int flags);
};
class cISC4City_00706500
{
public:
	virtual void vfn_0x00_00706500(); virtual void vfn_0x04_00706500(); virtual void vfn_0x08_00706500(); virtual void vfn_0x0c_00706500();
	virtual void vfn_0x10_00706500(); virtual void vfn_0x14_00706500(); virtual void vfn_0x18_00706500(); virtual void vfn_0x1c_00706500();
	virtual void vfn_0x20_00706500(); virtual void vfn_0x24_00706500(); virtual void vfn_0x28_00706500(); virtual void vfn_0x2c_00706500();
	virtual void vfn_0x30_00706500(); virtual void vfn_0x34_00706500(); virtual void vfn_0x38_00706500(); virtual void vfn_0x3c_00706500();
	virtual void vfn_0x40_00706500(); virtual void vfn_0x44_00706500(); virtual void vfn_0x48_00706500(); virtual void vfn_0x4c_00706500();
	virtual void vfn_0x50_00706500(); virtual void vfn_0x54_00706500(); virtual void vfn_0x58_00706500(); virtual void vfn_0x5c_00706500();
	virtual void vfn_0x60_00706500(); virtual void vfn_0x64_00706500(); virtual void vfn_0x68_00706500(); virtual void vfn_0x6c_00706500();
	virtual void vfn_0x70_00706500(); virtual void vfn_0x74_00706500(); virtual void vfn_0x78_00706500(); virtual void vfn_0x7c_00706500();
	virtual void vfn_0x80_00706500(); virtual void vfn_0x84_00706500(); virtual void vfn_0x88_00706500(); virtual void vfn_0x8c_00706500();
	virtual void vfn_0x90_00706500(); virtual void vfn_0x94_00706500(); virtual void vfn_0x98_00706500(); virtual void vfn_0x9c_00706500();
	virtual void vfn_0xa0_00706500(); virtual void vfn_0xa4_00706500(); virtual void vfn_0xa8_00706500(); virtual void vfn_0xac_00706500();
	virtual void vfn_0xb0_00706500(); virtual void vfn_0xb4_00706500(); virtual void vfn_0xb8_00706500(); virtual void vfn_0xbc_00706500();
	virtual void vfn_0xc0_00706500(); virtual void vfn_0xc4_00706500(); virtual void vfn_0xc8_00706500(); virtual void vfn_0xcc_00706500();
	virtual void vfn_0xd0_00706500(); virtual void vfn_0xd4_00706500();
	virtual bool GetCommercialSimulator();
	virtual bool GetCrimeSimulator();
	virtual bool GetDemandSimulator();
};
class cISC4ZoneManager_00706500
{
public:
	virtual void vfn_0x00_00706500(); virtual void vfn_0x04_00706500(); virtual void vfn_0x08_00706500(); virtual void vfn_0x0c_00706500();
	virtual void vfn_0x10_00706500(); virtual void vfn_0x14_00706500(); virtual void vfn_0x18_00706500(); virtual void vfn_0x1c_00706500();
	virtual void vfn_0x20_00706500(); virtual void vfn_0x24_00706500(); virtual void vfn_0x28_00706500(); virtual void vfn_0x2c_00706500();
	virtual int GetZoneType(int x, int z);
};
class cISC4DevelopmentSimulator_00706500
{
public:
	virtual void vfn_0x00_00706500(); virtual void vfn_0x04_00706500(); virtual void vfn_0x08_00706500(); virtual void vfn_0x0c_00706500();
	virtual void vfn_0x10_00706500();
	virtual int GetMode();
	virtual void vfn_0x18_00706500(); virtual void vfn_0x1c_00706500(); virtual void vfn_0x20_00706500(); virtual void vfn_0x24_00706500();
	virtual void vfn_0x28_00706500(); virtual void vfn_0x2c_00706500(); virtual void vfn_0x30_00706500(); virtual void vfn_0x34_00706500();
	virtual void vfn_0x38_00706500(); virtual void vfn_0x3c_00706500(); virtual void vfn_0x40_00706500(); virtual void vfn_0x44_00706500();
	virtual void vfn_0x48_00706500();
	virtual unsigned char GetPowerStage();
	virtual unsigned char GetRoadStage();
	virtual unsigned char GetWaterStage();
	virtual unsigned char GetPollutionStage();
};
class cIByteMap_00706500
{
public:
	virtual void vfn_0x00_00706500(); virtual void vfn_0x04_00706500(); virtual void vfn_0x08_00706500(); virtual void vfn_0x0c_00706500();
	virtual void vfn_0x10_00706500(); virtual void vfn_0x14_00706500(); virtual void vfn_0x18_00706500();
	virtual unsigned char GetValue(int x, int z);
};
class cIBoolMap_00706500
{
public:
	virtual void vfn_0x00_00706500(); virtual void vfn_0x04_00706500(); virtual void vfn_0x08_00706500(); virtual void vfn_0x0c_00706500();
	virtual void vfn_0x10_00706500(); virtual void vfn_0x14_00706500(); virtual void vfn_0x18_00706500();
	virtual bool GetValue(int x, int z);
};
class cIShortMap_00706500
{
public:
	virtual void vfn_0x00_00706500(); virtual void vfn_0x04_00706500(); virtual void vfn_0x08_00706500(); virtual void vfn_0x0c_00706500();
	virtual void vfn_0x10_00706500(); virtual void vfn_0x14_00706500(); virtual void vfn_0x18_00706500();
	virtual short GetValue(int x, int z);
};
class cISC4PowerSimulator_00706500
{
public:
	virtual void vfn_0x00_00706500(); virtual void vfn_0x04_00706500(); virtual void vfn_0x08_00706500(); virtual void vfn_0x0c_00706500();
	virtual void vfn_0x10_00706500(); virtual void vfn_0x14_00706500(); virtual void vfn_0x18_00706500(); virtual void vfn_0x1c_00706500();
	virtual void vfn_0x20_00706500(); virtual void vfn_0x24_00706500(); virtual void vfn_0x28_00706500(); virtual void vfn_0x2c_00706500();
	virtual void vfn_0x30_00706500(); virtual void vfn_0x34_00706500(); virtual void vfn_0x38_00706500(); virtual void vfn_0x3c_00706500();
	virtual void vfn_0x40_00706500(); virtual void vfn_0x44_00706500(); virtual void vfn_0x48_00706500(); virtual void vfn_0x4c_00706500();
	virtual void vfn_0x50_00706500(); virtual void vfn_0x54_00706500(); virtual void vfn_0x58_00706500(); virtual void vfn_0x5c_00706500();
	virtual void vfn_0x60_00706500(); virtual void vfn_0x64_00706500(); virtual void vfn_0x68_00706500(); virtual void vfn_0x6c_00706500();
	virtual void vfn_0x70_00706500(); virtual void vfn_0x74_00706500(); virtual void vfn_0x78_00706500(); virtual void vfn_0x7c_00706500();
	virtual void vfn_0x80_00706500(); virtual void vfn_0x84_00706500(); virtual void vfn_0x88_00706500();
	virtual cIByteMap_00706500 *GetPoweredGrid();
};
class cISC4TrafficSimulator_00706500
{
public:
	virtual void vfn_0x00_00706500(); virtual void vfn_0x04_00706500(); virtual void vfn_0x08_00706500(); virtual void vfn_0x0c_00706500();
	virtual void vfn_0x10_00706500(); virtual void vfn_0x14_00706500(); virtual void vfn_0x18_00706500(); virtual void vfn_0x1c_00706500();
	virtual void vfn_0x20_00706500(); virtual void vfn_0x24_00706500(); virtual void vfn_0x28_00706500();
	virtual bool GetBackgroundTraffic(int x, int z);
};
class cISC4FireProtectionSimulator_00706500
{
public:
	virtual void vfn_0x00_00706500(); virtual void vfn_0x04_00706500(); virtual void vfn_0x08_00706500(); virtual void vfn_0x0c_00706500();
	virtual void vfn_0x10_00706500();
	virtual cIBoolMap_00706500 *GetFireProtectionGrid();
};
class cISC4AuraSimulator_00706500
{
public:
	virtual void vfn_0x00_00706500(); virtual void vfn_0x04_00706500(); virtual void vfn_0x08_00706500(); virtual void vfn_0x0c_00706500();
	virtual void vfn_0x10_00706500(); virtual void vfn_0x14_00706500(); virtual void vfn_0x18_00706500(); virtual void vfn_0x1c_00706500();
	virtual void vfn_0x20_00706500(); virtual void vfn_0x24_00706500(); virtual void vfn_0x28_00706500(); virtual void vfn_0x2c_00706500();
	virtual void vfn_0x30_00706500(); virtual void vfn_0x34_00706500();
	virtual cIShortMap_00706500 *GetParkMap();
};
extern cISC4FireProtectionSimulator_00706500 *DAT_00b43d78_00706500;
extern cISC4AuraSimulator_00706500 *DAT_00b43d60_00706500;

struct DevelopmentPlot_00706500
{
	int pad_0x00;
	cISC4Lot *lot;                      // +0x04
	int x;                              // +0x08
	int z;                              // +0x0c
	int pad_0x10;
	unsigned char width;                // +0x14
	unsigned char depth;                // +0x15
	char pad_0x16[0x16];
	int stage;                          // +0x2c
	int wealth;                         // +0x30
	int pad_0x34;
	char box[0x68];                     // +0x38
	bool cornerLot;                     // +0xa0
};
struct DevelopmentStats_00706500
{
	char pad_0x00[0x14];
	int badSize;                        // +0x14
	int badZone;                        // +0x18
	char pad_0x1c[0xc];
	int badSlope;                       // +0x28
	char pad_0x2c[4];
	int badStage;                       // +0x30
	char pad_0x34[0x20];
	int badCorner;                      // +0x54
	char pad_0x58[4];
	int noWater;                        // +0x5c
	int polluted;                       // +0x60
	int noRoad;                         // +0x64
	int noPower;                        // +0x68
	int compatible;                     // +0x6c
};
struct DevelopmentStatsHolder_00706500 { char pad_0x00[0x84]; DevelopmentStats_00706500 *stats; };

class cSC4TractDeveloper_00706500
{
public:
	int IsLotConfigurationCompatible(cSC4LotConfiguration_00706500 *config, DevelopmentPlot_00706500 *plot, bool requireCorner);
	void FindPlotCapacity_00706500(DevelopmentPlot_00706500 *plot);                                // 0x007055B0
	bool CheckCornerConfiguration_00706500(cSC4LotConfiguration_00706500 *config, DevelopmentPlot_00706500 *plot);   // 0x00705DA0

	char pad_0x00[0x1c];
	cISC4City_00706500 *city;                                    // +0x1c
	char pad_0x20[8];
	cISC4LotDeveloper_00706500 *lotDeveloper;                        // +0x28
	int pad_0x2c;
	cISC4TrafficSimulator_00706500 *trafficSim;                  // +0x30
	cISC4PowerSimulator_00706500 *powerSim;                      // +0x34
	int pad_0x38;
	cISC4ZoneManager_00706500 *zoneManager;                      // +0x3c
	char pad_0x40[0x40];
	cISC4DevelopmentSimulator_00706500 *devSim;                  // +0x80
	char pad_0x84[0x170 - 0x84];
	DevelopmentStatsHolder_00706500 *statsHolder;                // +0x170
};

#pragma code_seg(".text$00706500")
int cSC4TractDeveloper_00706500::IsLotConfigurationCompatible(cSC4LotConfiguration_00706500 *config, DevelopmentPlot_00706500 *plot, bool requireCorner)
{
    int x = plot->x;
    int z = plot->z;
    FindPlotCapacity_00706500(plot);
    int width, depth;
    config->GetSize(&width, &depth);
    if (width != plot->width || depth != plot->depth)
    {
        statsHolder->stats->badSize++;
        return 0;
    }
    int zoneType = zoneManager->GetZoneType(x, z);
    if (!config->IsCompatibleWithZoneType(zoneType))
    {
        statsHolder->stats->badZone++;
        return 6;
    }
    unsigned char stage = config->GetGrowthStage();
    bool stageOk;
    if (config->IsCompatibleWithWealthType(plot->wealth))
    {
        stageOk = stage > plot->stage;
    }
    else
    {
        stageOk = stage >= plot->stage;
    }
    if (!stageOk)
    {
        statsHolder->stats->badStage++;
        return 0xc;
    }
    float slope;
    if (plot->lot)
        slope = plot->lot->GetSlope();
    else
        slope = lotDeveloper->GetAreaSlope(plot->box, 0);
    float minSlope = config->GetMinimumSlope();
    float maxSlope = config->GetMaximumSlope();
    if (slope < minSlope || slope > maxSlope)
    {
        statsHolder->stats->badSlope++;
        return 10;
    }
    if (!city->GetDemandSimulator())
    {
        if (stage > devSim->GetPowerStage() && !city->GetCrimeSimulator() && powerSim->GetPoweredGrid()->GetValue(x, z) < 2)
        {
            statsHolder->stats->noPower++;
            return 0x1a;
        }
        if (stage > devSim->GetRoadStage() && !city->GetCommercialSimulator() && !trafficSim->GetBackgroundTraffic(x, z))
        {
            statsHolder->stats->noRoad++;
            return 0x19;
        }
        if (stage > devSim->GetWaterStage() && !DAT_00b43d78_00706500->GetFireProtectionGrid()->GetValue(x, z))
        {
            statsHolder->stats->noWater++;
            return 0x17;
        }
        if (stage > devSim->GetPollutionStage() && DAT_00b43d60_00706500->GetParkMap()->GetValue(x, z) == 0)
        {
            statsHolder->stats->polluted++;
            return 0x18;
        }
    }
    if (devSim->GetMode() != 3)
    {
        bool hasCorner = false;
        std::vector<bool> corners;
        config->GetRequiredRoads(corners);
        for (int i = 0; i < 3; i++)
        {
            if (corners[i])
            {
                hasCorner = true;
                break;
            }
        }
        if (requireCorner && !hasCorner)
        {
            statsHolder->stats->badCorner++;
            return 0x15;
        }
        if (CheckCornerConfiguration_00706500(config, plot))
        {
            if (hasCorner)
                plot->cornerLot = true;
        }
        else
        {
            statsHolder->stats->badCorner++;
            return 0x15;
        }
    }
    statsHolder->stats->compatible++;
    return 0x1b;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
