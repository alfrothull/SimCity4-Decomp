// cSC4WinLotConfigurationEditor_0047C660 (name of the function not known): replaces the selected building or flora object of the
// lot in the editor by the next type from the list for this object.
#include <vector>
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4FloraSimulator.h"
#include "cISC4Lot.h"
#include "cISC4LotDeveloper.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"

class cISC4NatureOccupant_0047C660
{
public:
	virtual void vfn_0x00_0047C660(); virtual void vfn_0x04_0047C660();
	virtual uint32_t Release();   // +0x08
	virtual void vfn_0x0c_0047C660();
	virtual uint32_t vfn_0x10();   // returns the flora type
};
struct cSC4LotConfigurationObject_0047C660
{
	uint8_t type;         // 0 = building, 4 = flora
	char pad_0x01[0x33];
};
struct cSC4LotConfiguration_0047C660
{
	char pad_0x00[0x90];
	std::vector<cSC4LotConfigurationObject_0047C660> objects;   // +0x90
};
class cSC4LotConfigurationManager_0047C660
{
public:
	virtual void vfn_0x00_0047C660(); virtual void vfn_0x04_0047C660(); virtual void vfn_0x08_0047C660(); virtual void vfn_0x0c_0047C660();
	virtual void vfn_0x10(); virtual void vfn_0x14_0047C660(); virtual void vfn_0x18_0047C660(); virtual void vfn_0x1c_0047C660();
	virtual void vfn_0x20_0047C660(); virtual void vfn_0x24_0047C660(); virtual void vfn_0x28_0047C660(); virtual void vfn_0x2c_0047C660();
	virtual void vfn_0x30_0047C660(); virtual void vfn_0x34_0047C660(); virtual void vfn_0x38_0047C660(); virtual void vfn_0x3c_0047C660();
	virtual void vfn_0x40_0047C660(); virtual void vfn_0x44_0047C660(); virtual void vfn_0x48_0047C660(); virtual void vfn_0x4c_0047C660();
	virtual void vfn_0x50_0047C660(); virtual void vfn_0x54_0047C660(); virtual void vfn_0x58_0047C660(); virtual void vfn_0x5c_0047C660();
	virtual void vfn_0x60_0047C660(); virtual void vfn_0x64_0047C660(); virtual void vfn_0x68_0047C660();
	virtual void GetObjectIDArray(cSC4LotConfigurationObject_0047C660 *object, std::vector<uint32_t> &types) const;   // +0x6c
};
extern cISC4LotManager *DAT_00b43d08_0047C660;
extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68_0047C660;
extern cISC4FloraSimulator *DAT_00b43d80_0047C660;

class cSC4WinLotConfigurationEditor_0047C660
{
public:
	void NextVariant();

	char pad_0x000[0x160];
	cSC4LotConfigurationManager_0047C660 *lotConfigurationManager;   // +0x160, class inferred from the arguments of slot 27
	char pad_0x164[0x190 - 0x164];
	cSC4LotConfiguration_0047C660 *lotConfiguration;        // +0x190
	char pad_0x194[0x1b0 - 0x194];
	cSC4LotConfigurationObject_0047C660 *selectedObject;    // +0x1b0
	char pad_0x1b4[0x1e4 - 0x1b4];
	uint32_t field_0x1e4;
};
// codegen-only: __forceinline, tested alone as plain inline: cl calls it (0.466), the original expands it twice
// The entry after the given one, the first one again after the last
// name inferred
__forceinline uint32_t GetNextType_0047C660(const std::vector<uint32_t> &types, uint32_t type)
{
	uint32_t i;
	for (i = 0; i < types.size(); ++i)
	{
		if (types[i] == type)
			break;
	}
	if (types[i] == type && i != types.size() - 1)
		return types[i + 1];
	return types[0];
}

#pragma code_seg(".text$0047C660")
void cSC4WinLotConfigurationEditor_0047C660::NextVariant()
{
	if (!selectedObject)
		return;
	cISC4Lot *lot = DAT_00b43d08_0047C660->GetLot(1, 1, false);
	if (!lot)
		return;
	std::vector<uint32_t> types;
	lotConfigurationManager->GetObjectIDArray(selectedObject, types);
	if (types.empty())
		return;
	switch (selectedObject->type)
	{
	case 0:
	{
		cISC4BuildingOccupant *building = lot->GetBuilding();
		if (!building)
			return;
		uint32_t type = GetNextType_0047C660(types, building->GetBuildingType());
		DAT_00b43d68_0047C660->GetLotDeveloper()->ChangeBuilding(lot, type);
		field_0x1e4 = type;
		break;
	}
	case 4:
	{
		uint32_t index = -1;
		cISC4Occupant *occupant;   // in this block, not in the if: in the if cl stores the -1 later than 0x0047C6FA
		for (uint32_t i = 0; i < lotConfiguration->objects.size(); ++i)
		{
			if (selectedObject == &lotConfiguration->objects[i])
				index = i;
		}
		if (index != -1)
		{
			if (DAT_00b43d68_0047C660->GetLotDeveloper()->GetLotConfigurationObjectOccupant(lot, index, occupant))
			{
				cISC4NatureOccupant_0047C660 *flora;
				if (occupant->QueryInterface(0xc83dd057, reinterpret_cast<void **>(&flora)))
				{
					uint32_t type = GetNextType_0047C660(types, flora->vfn_0x10());
					float position[3];
					occupant->GetPosition(reinterpret_cast<cS3DVector3 *>(position));
					DAT_00b43d80_0047C660->DemolishFloraOccupant(occupant, 0);
					cISC4Occupant *newFlora = DAT_00b43d80_0047C660->AddNewFloraOccupant(type, position, 0);
					if (newFlora)
						newFlora->SetLotTag(index);
					flora->Release();
				}
				occupant->Release();
			}
		}
		break;
	}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
