//@@block 00723AF0
#include <vector>
#include <map>
#include <hash_map>
#include "cRZRandom.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISCPropertyHolder.h"

struct cSC4Point_00723AF0 { int x, z; cSC4Point_00723AF0() {} cSC4Point_00723AF0(int px, int pz) : x(px), z(pz) {} };
struct cSC4CellRect_00723AF0 { int left, top, right, bottom; };

struct OccupantNode_00723AF0 { OccupantNode_00723AF0 *next, *prev; cISC4Occupant *occupant; };
struct OccupantList_00723AF0                                    // std::list on the 0xB207E4 allocator service
{
	OccupantNode_00723AF0 *head;
	OccupantList_00723AF0();                                   // 0x414270
	~OccupantList_00723AF0();                                  // 0x413FE0
	bool empty() const { return head->next == head; }
	cISC4Occupant *front() const { return head->next->occupant; }
};

template <class T> struct cISC4CellMap_00723AF0
{
	virtual void vfn_0x00_00723AF0(); virtual void vfn_0x04_00723AF0(); virtual void vfn_0x08_00723AF0(); virtual void vfn_0x0c_00723AF0(); virtual void vfn_0x10_00723AF0();
	virtual void vfn_0x14_00723AF0(); virtual void vfn_0x18_00723AF0(); virtual void vfn_0x1c_00723AF0(); virtual void vfn_0x20_00723AF0(); virtual void vfn_0x24_00723AF0();
	virtual void vfn_0x28_00723AF0(); virtual void vfn_0x2c_00723AF0(); virtual void vfn_0x30_00723AF0(); virtual void vfn_0x34_00723AF0(); virtual void vfn_0x38_00723AF0();
	virtual void vfn_0x3c_00723AF0(); virtual void vfn_0x40_00723AF0(); virtual void vfn_0x44_00723AF0(); virtual void vfn_0x48_00723AF0(); virtual void vfn_0x4c_00723AF0();
	virtual void vfn_0x50_00723AF0(); virtual void vfn_0x54_00723AF0(); virtual void vfn_0x58_00723AF0(); virtual void vfn_0x5c_00723AF0();
	virtual std::vector<std::vector<T> > *GetCells(); // +0x60
};

struct tSwitchRule_00723AF0 { uint8_t kind; uint8_t edges[5]; uint16_t from, to; };
struct tTransitSwitch_00723AF0
{
	cISC4Occupant *building;
	float f0x04, f0x08, f0x0c;
	uint8_t flags;
	uint8_t hasCell, cellX, cellZ;
	float f0x14;
	float f0x18;
	std::vector<tSwitchRule_00723AF0> rules;                   // +0x1c
	uint16_t mask;
	float f0x2c;
	uint8_t b0x30;

	tTransitSwitch_00723AF0() : f0x18(0.0f) {}
	tTransitSwitch_00723AF0(const tTransitSwitch_00723AF0 &other);      // 0x6D6C30
};

struct BudgetItem                                    // filled in by the budget service
{
	char pad_0x00[0x10];
	__int64 cost;
	uint32_t value;
	float f0x1c_00723AF0;
	BudgetItem() : f0x1c_00723AF0(0.0f) {}
};

bool ReadBytes_00723AF0(cISCPropertyHolder *properties, uint32_t id, std::vector<uint8_t> *out);   // 0x5FFB40
bool ReadFloat_00723AF0(cISCPropertyHolder *properties, uint32_t id, float *out);                  // 0x5FD4F0
bool ReadUint8_00723AF0(cISCPropertyHolder *properties, uint32_t id, uint8_t *out);                // 0x5FD390
void WriteUint32_00723AF0(cISCPropertyHolder *properties, uint32_t id, uint32_t value);            // 0x5FE3C0
void WriteUint8_00723AF0(cISCPropertyHolder *properties, uint32_t id, uint8_t value);              // 0x5FE2A0

extern cISC4LotManager *gLotManager_00723AF0;                  // 0xB43D08
extern cISC4OccupantManager *gOccupantManager_00723AF0;        // 0xB43D0C
extern cISC4BudgetSimulator *gBudgetSimulator_00723AF0;        // 0xB43D64
extern float gDefaultSwitchValue_00723AF0;                     // 0xB4B2E8

struct tCellXZ_00723AF0
{
	uint8_t x, z;
	tCellXZ_00723AF0(uint8_t cellX, uint8_t cellZ) : x(cellX), z(cellZ) {}
	tCellXZ_00723AF0(const tCellXZ_00723AF0 &other) : x(other.x), z(other.z) {}   // copied byte by byte, as in 0x703790
};

#pragma pack(push, 4)
struct cSC4TrafficSimulator_00723AF0
{
	virtual void vfn_0x00_00723AF0(); virtual void vfn_0x04_00723AF0(); virtual void vfn_0x08_00723AF0(); virtual void vfn_0x0c_00723AF0(); virtual void vfn_0x10_00723AF0();
	virtual void vfn_0x14_00723AF0(); virtual void vfn_0x18_00723AF0(); virtual void vfn_0x1c_00723AF0(); virtual void vfn_0x20_00723AF0(); virtual void vfn_0x24_00723AF0();
	virtual void vfn_0x28_00723AF0(); virtual void vfn_0x2c_00723AF0(); virtual void vfn_0x30_00723AF0(); virtual void vfn_0x34_00723AF0(); virtual void vfn_0x38_00723AF0();
	virtual void vfn_0x3c_00723AF0(); virtual void vfn_0x40_00723AF0(); virtual void vfn_0x44_00723AF0(); virtual void vfn_0x48_00723AF0(); virtual void vfn_0x4c_00723AF0();
	virtual int vfn_0x50_00723AF0(cISCPropertyHolder *lotProperties, int side);
	char pad_0x04[0x14 - 0x04];
	cISC4City *city;                                  // +0x14
	char pad_0x18[0x4c - 0x18];
	std::vector<std::vector<uint8_t> > connectionMap; // +0x4c
	char pad_0x58[0x1a0 - 0x58];
	std::multimap<uint32_t, tCellXZ_00723AF0> cellsByIndex;    // +0x1a0
	char pad_0x1ac[0x1b0 - 0x1ac];
	int connectionCounts[4];                          // +0x1b0
	char pad_0x1c0[0x6fc - 0x1c0];
	cRZRandomSuper *random;                                // +0x6fc
	cISC4CellMap_00723AF0<uint8_t> *switchMasks;               // +0x700
	cISC4CellMap_00723AF0<uint32_t> *switchIds;                // +0x704
	uint32_t nextSwitchId;                            // +0x708
	std::hash_map<uint32_t, tTransitSwitch_00723AF0> switches; // +0x70c
	char pad_0x720[0x778 - 0x720];
	__int64 totalCost;                                // +0x778
	char pad_0x780[0x814 - 0x780];
	int i0x814;
	char pad_0x818[0x924 - 0x818];
	uint32_t nextIndex;                               // +0x924
	char pad_0x928[0xc4c - 0x928];
	uint32_t indexLimit;                              // +0xc4c

	void ReadTransitSwitchRules_00723AF0(tTransitSwitch_00723AF0 *out); // 0x715CB0
	void vfn_0x723620_00723AF0(cISC4Lot *lot);                 // 0x723620
	void vfn_0x71a860_00723AF0(int left, int top, int right, int bottom);   // 0x71A860
	void DoLotActivated(cISC4Lot *lot);
};
#pragma pack(pop)

#pragma code_seg(".text$00723AF0")
void cSC4TrafficSimulator_00723AF0::DoLotActivated(cISC4Lot *lot)
{
	if (!lot)
		return;
	cISC4BuildingOccupant *buildingOccupant = lot->GetBuilding();
	if (!buildingOccupant)
		return;
	cISC4Occupant *building = buildingOccupant->AsOccupant();
	cSC4CellRect_00723AF0 bounds;
	lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(bounds));
	cISC4Lot *cornerLot = gLotManager_00723AF0->GetLot(bounds.left, bounds.top, false);
	bool changed = false;
	std::vector<uint8_t> data;
	if (ReadBytes_00723AF0(building->AsPropertyHolder(), 0xe90e25a1, &data))
	{
		std::vector<std::vector<uint32_t> > *ids = switchIds->GetCells();
		std::vector<std::vector<uint8_t> > *masks = switchMasks->GetCells();
		if (data.size() & 3)
			return;
		tTransitSwitch_00723AF0 info;
		info.building = building;
		building->AddRef();
		info.f0x04 = 0.0f;
		info.f0x14 = 0.0f;
		info.f0x18 = gDefaultSwitchValue_00723AF0;
		if (!ReadFloat_00723AF0(building->AsPropertyHolder(), 0xe90e25a2, &info.f0x08))
			info.f0x08 = 0.0f;
		if (!ReadFloat_00723AF0(building->AsPropertyHolder(), 0xe90e25a3, &info.f0x0c))
			info.f0x0c = 0.0f;
		if (!ReadFloat_00723AF0(building->AsPropertyHolder(), 0x0bfc0a4c, &info.f0x2c))
			info.f0x2c = 0.0f;
		if (!ReadUint8_00723AF0(building->AsPropertyHolder(), 0x4bfc47b0, &info.b0x30))
			info.b0x30 = 0;
		ReadTransitSwitchRules_00723AF0(&info);
		if (info.flags & 4)
		{
			OccupantList_00723AF0 found;
			cSC4Point_00723AF0 first(bounds.left, bounds.top);
			cSC4Point_00723AF0 last(bounds.right, bounds.bottom);
			gOccupantManager_00723AF0->GetOccupantsByStandardCityCells(reinterpret_cast<std::list<cISC4Occupant *> &>(found), reinterpret_cast<const SC4Point<int32_t> *>(&first), reinterpret_cast<SC4Point<int32_t> *>(&last), 0x8a13918a, -1);
			if (!found.empty())
			{
				float position[3];
				found.front()->GetPosition(reinterpret_cast<cS3DVector3 *>(position));
				int cellX, cellZ;
				city->PositionToCell(position[0], position[2], cellX, cellZ);
				info.hasCell = 1;
				info.cellX = cellX;
				info.cellZ = cellZ;
				gOccupantManager_00723AF0->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(found));
			}
			else
			{
				cSC4CellRect_00723AF0 buildingBounds;
				info.hasCell = 1;
				info.building->GetBoundingCityCells(reinterpret_cast<SC4Rect<int32_t> &>(buildingBounds));
				info.cellX = buildingBounds.left;
				info.cellZ = buildingBounds.top;
			}
		}
		else
			info.hasCell = 0;

		uint8_t mask = 0;
		uint32_t count = info.rules.size();
		for (uint32_t i = 0; i < count; ++i)
		{
			if (info.rules[i].kind == 0 && info.rules[i].from < 8)
				mask |= 1 << info.rules[i].from;
		}
		for (int x = bounds.left; x <= bounds.right; ++x)
		{
			for (int z = bounds.top; z <= bounds.bottom; ++z)
			{
				(*ids)[x][z] = nextSwitchId;
				(*masks)[x][z] = mask;
			}
		}
		switches.insert(std::pair<const uint32_t, tTransitSwitch_00723AF0>(nextSwitchId, info));
		++nextSwitchId;
		changed = true;
	}

	if (building->AsPropertyHolder()->HasProperty(0x0bd86fd3))
	{
		vfn_0x723620_00723AF0(lot);
		changed = true;
	}
	if (changed)
		vfn_0x71a860_00723AF0(bounds.left, bounds.top, bounds.right, bounds.bottom);

	if (cornerLot)
	{
		uint32_t index = nextIndex++;
		if (nextIndex == indexLimit)
			nextIndex = 0;
		WriteUint32_00723AF0(cornerLot->AsPropertyHolder(), 0x691c863c, index);
		int cellX, cellZ;
		cornerLot->GetLocation(cellX, cellZ);
		cellsByIndex.insert(std::pair<const uint32_t, tCellXZ_00723AF0>(index, tCellXZ_00723AF0(cellX, cellZ)));
		uint8_t roll = random->RandomUint32Uniform(100);
		WriteUint8_00723AF0(cornerLot->AsPropertyHolder(), 0x4a611773, roll);
	}

	BudgetItem cost;
	cISC4BudgetSimulator *budget = gBudgetSimulator_00723AF0;
	if (budget->GetBudgetItemForPurpose(building->AsPropertyHolder(), 0xca550301, reinterpret_cast<cISC4BudgetSimulator::BudgetItem &>(cost)))
	{
		if (cornerLot)
		{
			budget->CopyBudgetItemProperties(building->AsPropertyHolder(), cornerLot->AsPropertyHolder());
			budget->AddBudgetItemToBudget(cornerLot->AsPropertyHolder(), cost.value);
			totalCost += cost.cost;
		}
	}
	else if (budget->GetBudgetItemForPurpose(building->AsPropertyHolder(), 0x0c3bf549, reinterpret_cast<cISC4BudgetSimulator::BudgetItem &>(cost)))
	{
		if (cornerLot)
		{
			budget->CopyBudgetItemProperties(building->AsPropertyHolder(), cornerLot->AsPropertyHolder());
			budget->AddBudgetItemToBudget(cornerLot->AsPropertyHolder(), cost.value);
		}
	}

	if (i0x814 != 10)
	{
		uint8_t connections = 0;
		for (int side = 0; side < 4; ++side)
		{
			if (vfn_0x50_00723AF0(lot->AsPropertyHolder(), side))
			{
				connections |= 1 << side;
				++connectionCounts[side];
			}
		}
		for (int x = bounds.left; x <= bounds.right; ++x)
		{
			for (int z = bounds.top; z <= bounds.bottom; ++z)
				connectionMap[x + 1][z + 1] = connections;
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
