#include <list>
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cISC4City.h"
#include "cISC4Demolition.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cISC4PollutionSimulator.h"

struct cISCPropertyHolder;
typedef std::list<cRZAutoRefCount<cISC4Lot> > tLotList_006EC8F0;
class cISC4SimGrid_006EC8F0
{
public:
	virtual void vfn_0x00_006EC8F0(); virtual void vfn_0x04_006EC8F0(); virtual void vfn_0x08_006EC8F0(); virtual void vfn_0x0c_006EC8F0(); virtual void vfn_0x10_006EC8F0(); virtual void vfn_0x14_006EC8F0(); virtual void vfn_0x18_006EC8F0(); virtual void vfn_0x1c_006EC8F0(); virtual void vfn_0x20_006EC8F0(); virtual void vfn_0x24_006EC8F0();
	virtual const float *GetTime();                       // +0x28
};
extern cISC4City *gCity_006EC8F0;                     // 0x00B43CEC
extern cISC4LotManager *gLotManager_006EC8F0;         // 0x00B43D08
extern cISC4PollutionSimulator *gPollutionSimulator_006EC8F0;   // 0x00B43D9C
bool GetPropertyValue_006EC8F0(cISCPropertyHolder *properties, uint32_t id, float &value);      // 0x005FD4F0
bool GetPropertyValue_006EC8F0(cISCPropertyHolder *properties, uint32_t id, int &value);        // 0x005FD450
bool GetPropertyValue_006EC8F0(cISCPropertyHolder *properties, uint32_t id, uint32_t &value);   // 0x005FD480
bool SetPropertyValue_006EC8F0(cISCPropertyHolder *properties, uint32_t id, float value);       // 0x005FE4F0
bool SendTrigger_006EC8F0(uint32_t id, int, int, int, int, cISC4Occupant *occupant);            // 0x005F98C0
class cSC4ResponseCurve_006EC8F0
{
public:
	float GetOutputValue(float input);                    // 0x005F4250
private:
	int data[4];
};
// TODO(layout): only the members used here are named.
class cSC4PowerSimulator_006EC8F0
{
public:
	virtual void vfn_0x00_006EC8F0(); virtual void vfn_0x04_006EC8F0(); virtual void vfn_0x08_006EC8F0(); virtual void vfn_0x0c_006EC8F0(); virtual void vfn_0x10_006EC8F0(); virtual void vfn_0x14_006EC8F0(); virtual void vfn_0x18_006EC8F0(); virtual void vfn_0x1c_006EC8F0(); virtual void vfn_0x20_006EC8F0(); virtual void vfn_0x24_006EC8F0(); virtual void vfn_0x28_006EC8F0(); virtual void vfn_0x2c_006EC8F0(); virtual void vfn_0x30_006EC8F0(); virtual void vfn_0x34_006EC8F0(); virtual void vfn_0x38_006EC8F0(); virtual void vfn_0x3c_006EC8F0(); virtual void vfn_0x40_006EC8F0(); virtual void vfn_0x44_006EC8F0(); virtual void vfn_0x48_006EC8F0(); virtual void vfn_0x4c_006EC8F0(); virtual void vfn_0x50_006EC8F0(); virtual void vfn_0x54_006EC8F0(); virtual void vfn_0x58_006EC8F0(); virtual void vfn_0x5c_006EC8F0(); virtual void vfn_0x60_006EC8F0(); virtual void vfn_0x64_006EC8F0(); virtual void vfn_0x68_006EC8F0(); virtual void vfn_0x6c_006EC8F0(); virtual void vfn_0x70_006EC8F0(); virtual void vfn_0x74_006EC8F0(); virtual void vfn_0x78_006EC8F0(); virtual void vfn_0x7c_006EC8F0(); virtual void vfn_0x80_006EC8F0(); virtual void vfn_0x84_006EC8F0(); virtual void vfn_0x88_006EC8F0(); virtual void vfn_0x8c_006EC8F0(); virtual void vfn_0x90_006EC8F0(); virtual void vfn_0x94_006EC8F0(); virtual void vfn_0x98_006EC8F0(); virtual void vfn_0x9c_006EC8F0(); virtual void vfn_0xa0_006EC8F0(); virtual void vfn_0xa4_006EC8F0(); virtual void vfn_0xa8_006EC8F0(); virtual void vfn_0xac_006EC8F0(); virtual void vfn_0xb0_006EC8F0();
	virtual const float *vfn_0xB4_006EC8F0(float *result, cISC4Occupant *plant);   // +0xb4
	void AgePowerPlant(cISC4Occupant *plant);
	char pad_0x04[0x20 - 0x04];
	cISC4SimGrid_006EC8F0 *field_0x20;
	char pad_0x24[0x34 - 0x24];
	cISC4Demolition *field_0x34;
	char pad_0x38[0x308 - 0x38];
	int field_0x308;                                      // plants with a warning age above 1
	int field_0x30c;                                      // plants with an age of at least 0.8
	int field_0x310;                                      // plants that are too old to run
	char pad_0x314[0x398 - 0x314];
	cSC4ResponseCurve_006EC8F0 curve_0x398;
	cSC4ResponseCurve_006EC8F0 curve_0x3a8;
};
#pragma code_seg(".text$006EC8F0")
void cSC4PowerSimulator_006EC8F0::AgePowerPlant(cISC4Occupant *plant)
{
	float age = 0.0f;
	float agingRate = 0.0f;
	int capacity = 0;
	int output = 0;
	float maxAge = 99.0f;
	float explosionAge = 99.0f;
	uint32_t explosionFlags = 0;
	float load = 0.0f;
	const float *time = field_0x20->GetTime();
	cISCPropertyHolder *properties = plant->AsPropertyHolder();
	GetPropertyValue_006EC8F0(properties, 0xc910b4cf, age);
	GetPropertyValue_006EC8F0(properties, 0xea1cf220, agingRate);
	GetPropertyValue_006EC8F0(properties, 0x27812852, capacity);
	GetPropertyValue_006EC8F0(properties, 0x08d9763d, output);
	GetPropertyValue_006EC8F0(properties, 0xea1cf221, maxAge);
	GetPropertyValue_006EC8F0(properties, 0xea1cf222, explosionAge);
	GetPropertyValue_006EC8F0(properties, 0x6a43150f, explosionFlags);
	{
		float efficiency;
		capacity = static_cast<int>(capacity * *vfn_0xB4_006EC8F0(&efficiency, plant));
	}
	if (capacity > 0 && output > 0)
		load = static_cast<float>(output) / capacity;
	const float now = *time;
	const float loadFactor = curve_0x3a8.GetOutputValue(load);
	age += curve_0x398.GetOutputValue(now) * loadFactor * agingRate;
	SetPropertyValue_006EC8F0(properties, 0xc910b4cf, age);
	if (load > 1.0f)
		field_0x308++;
	if (age >= 0.8)
		field_0x30c++;
	if (age >= explosionAge || age >= maxAge)
	{
		cISC4LotManager *lotManager = gLotManager_006EC8F0;
		cS3DVector3 position;
		int cellX, cellZ;
		plant->GetPosition(&position);
		gCity_006EC8F0->PositionToCell(position.x, position.z, cellX, cellZ);
		cISC4Lot *lot = lotManager->GetLot(cellX, cellZ, 0);
		if (lot)
		{
			if (age >= explosionAge && explosionFlags > 0)
			{
				tLotList_006EC8F0 lots;
				lots.push_back(lot);
				field_0x34->DemolishLots(1, reinterpret_cast<const std::list<cISC4Lot *> &>(lots), 0, explosionFlags | 0x300, 0, 0, 0, 0);
				float radius = 0.0f;
				float amount = 0.0f;
				GetPropertyValue_006EC8F0(properties, 0xaa5c04c8, amount);
				GetPropertyValue_006EC8F0(properties, 0xaa5c04c5, radius);
				if (amount > 0.0f)
				{
					gPollutionSimulator_006EC8F0->AddRadiationToCity(position, radius, amount);
					uint32_t plantType;
					if (GetPropertyValue_006EC8F0(properties, 0x27812853, plantType) && plantType == 5)
						SendTrigger_006EC8F0(0xaa552f77, 0, 0, 0, 0, plant);
				}
			}
			else if (age >= maxAge)
			{
				field_0x310++;
				lot->SetCondition(2);
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
