#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"

// smart pointer with the copy operations that the location records use

struct cCellRect_00432F50
{
	int left, top, right, bottom;
};
class cISC4OccupantHit_00432F50 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00432F50();
	virtual void vfn_0x10_00432F50();
	virtual void vfn_0x14_00432F50();
	virtual void vfn_0x18_00432F50();
	virtual void vfn_0x1c_00432F50();
	virtual void vfn_0x20_00432F50();
	virtual void vfn_0x24_00432F50();
	virtual void vfn_0x28_00432F50();
	virtual void vfn_0x2c_00432F50();
	virtual void vfn_0x30_00432F50();
	virtual void vfn_0x34_00432F50();
	virtual void vfn_0x38_00432F50();
	virtual void vfn_0x3c_00432F50();
	virtual void vfn_0x40_00432F50();
	virtual void vfn_0x44_00432F50();
	virtual void vfn_0x48_00432F50();
	virtual void vfn_0x4c_00432F50();
	virtual void vfn_0x50_00432F50();
	virtual void vfn_0x54_00432F50();
	virtual void vfn_0x58_00432F50();
	virtual void vfn_0x5c_00432F50();
	virtual void vfn_0x60_00432F50();
	virtual void vfn_0x64_00432F50();
	virtual void vfn_0x68_00432F50();
	virtual void vfn_0x6c_00432F50();
	virtual void vfn_0x70_00432F50();
	virtual void vfn_0x74_00432F50();
	virtual void vfn_0x78_00432F50();
	virtual void vfn_0x7c_00432F50();
	virtual void vfn_0x80_00432F50();
	virtual void vfn_0x84_00432F50();
	virtual void vfn_0x88_00432F50();
	virtual void vfn_0x8c_00432F50();
	virtual void vfn_0x90_00432F50();
	virtual void vfn_0x94_00432F50();
	virtual void vfn_0x98_00432F50();
	virtual void vfn_0x9c_00432F50();
	virtual void vfn_0xa0_00432F50();
	virtual void vfn_0xa4_00432F50();
	virtual void vfn_0xa8_00432F50();
	virtual void vfn_0xac_00432F50();
	virtual void vfn_0xb0_00432F50();
	virtual void vfn_0xb4_00432F50();
	virtual void vfn_0xb8_00432F50();
	virtual void vfn_0xbc_00432F50();
	virtual cISC4BuildingOccupant *AsBuildingOccupant();   // 0xc0
};
class cISC4OccupantManager
{
public:
	virtual void vfn_0x00_00432F50();
	virtual void vfn_0x04_00432F50();
	virtual void vfn_0x08_00432F50();
	virtual void vfn_0x0c_00432F50();
	virtual void vfn_0x10_00432F50();
	virtual void vfn_0x14_00432F50();
	virtual cISC4OccupantHit_00432F50 *GetOccupantAt(int cellX_00432F50, int cellZ_00432F50, int which);   // 0x18
};
class cISC4NeighborConnection
{
public:
	virtual void vfn_0x00_00432F50();
	virtual void vfn_0x04_00432F50();
	virtual void vfn_0x08_00432F50();
	virtual void vfn_0x0c_00432F50();
	virtual void vfn_0x10_00432F50();
	virtual void GetNeighborCell(int *x, int *z);   // 0x14
};
class cISC4RegionManager_00432F50
{
public:
	virtual void vfn_0x00_00432F50();
	virtual void vfn_0x04_00432F50();
	virtual void vfn_0x08_00432F50();
	virtual void vfn_0x0c_00432F50();
	virtual void vfn_0x10_00432F50();
	virtual void vfn_0x14_00432F50();
	virtual void vfn_0x18_00432F50();
	virtual void vfn_0x1c_00432F50();
	virtual void vfn_0x20_00432F50();
	virtual void vfn_0x24_00432F50();
	virtual void vfn_0x28_00432F50();
	virtual void vfn_0x2c_00432F50();
	virtual cISC4NeighborConnection *GetConnectionAt(int cellX_00432F50, int cellZ_00432F50);   // 0x30
};
class cISC4CellPicker_00432F50 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00432F50();
	virtual void vfn_0x10_00432F50();
	virtual void SetOption(int option);   // 0x14
	virtual void vfn_0x18_00432F50();
	virtual void vfn_0x1c_00432F50();
	virtual void vfn_0x20_00432F50();
	virtual void SetFilter(int filter);   // 0x24
	virtual void SetCursorMode(int mode);   // 0x28
	virtual void vfn_0x2c_00432F50();
	virtual void vfn_0x30_00432F50();
	virtual void SetCaption(int id, int flag);   // 0x34
	virtual void vfn_0x38_00432F50();
	virtual void vfn_0x3c_00432F50();
	virtual void vfn_0x40_00432F50();
	virtual void vfn_0x44_00432F50();
	virtual void SetSelectionSize(int cells);   // 0x48
	virtual void SetStartArea(cCellRect_00432F50 area);   // 0x4c
	virtual void vfn_0x50_00432F50();
	virtual void vfn_0x54_00432F50();
	virtual void vfn_0x58_00432F50();
	virtual int Run();   // 0x5c
	virtual void vfn_0x60_00432F50();
	virtual void vfn_0x64_00432F50();
	virtual void vfn_0x68_00432F50();
	virtual void GetSelectedCell(int *cellX_00432F50, int *cellZ_00432F50);   // 0x6c
};
class cMySimTraveler_00432F50
{
public:
	virtual void vfn_0x00_00432F50();
	virtual void vfn_0x04_00432F50();
	virtual void vfn_0x08_00432F50();
	virtual void vfn_0x0c_00432F50();
	virtual void vfn_0x10_00432F50();
	virtual void vfn_0x14_00432F50();
	virtual void vfn_0x18_00432F50();
	virtual void vfn_0x1c_00432F50();
	virtual void vfn_0x20_00432F50();
	virtual void vfn_0x24_00432F50();
	virtual void vfn_0x28_00432F50();
	virtual void vfn_0x2c_00432F50();
	virtual void vfn_0x30_00432F50();
	virtual void vfn_0x34_00432F50();
	virtual void vfn_0x38_00432F50();
	virtual void vfn_0x3c_00432F50();
	virtual void vfn_0x40_00432F50();
	virtual void vfn_0x44_00432F50();
	virtual void vfn_0x48_00432F50();
	virtual int GetTravelMode();   // 0x4c
};
class cMySimData_00432F50 : public cIGZUnknown
{
	char pad_0x04[0xb8 - 0x04];
};
class cSC4MySim_00432F50 : public cMySimData_00432F50, public cMySimTraveler_00432F50   // the traveler part starts at 0xb8
{
};

// where a commute starts or ends; copied and assigned member by member (0x00425890, 0x00425F80)
struct cLocation_00432F50
{
	cRZAutoRefCount<cISC4Occupant> occupant;   // 0x00
	float x;                                   // 0x04
	float z;                                   // 0x08
	int cellX_00432F50;                                 // 0x0c
	int cellZ_00432F50;                                 // 0x10
	int neighborX;                             // 0x14
	int neighborZ;                             // 0x18
	bool inCity;                               // 0x1c
	bool isSet;                                // 0x1d
	int field_0x20_00432F50;
	int field_0x24_00432F50;

	cLocation_00432F50() : cellX_00432F50(-1), cellZ_00432F50(-1), neighborX(-1), neighborZ(-1), inCity(true), isSet(false),
		field_0x20_00432F50(0), field_0x24_00432F50(0)
	{
		x = -16.0f;
		z = -16.0f;
	}
	void SetCell(int cellX_00432F50, int cellZ_00432F50);         // 0x004311B0
	bool SetByOccupant(cISC4Occupant *source);  // 0x00431430
};

extern cISC4City *DAT_00b43cec_00432F50;
extern cISC4RegionManager_00432F50 *DAT_00b43d8c_00432F50;
extern cISC4OccupantManager *DAT_00b43d08_00432F50;

class cSC4MySimDispatch_00432F50
{
public:
	bool ValidateCommuteLocation(cLocation_00432F50 &location);
	void Reset();                                  // 0x00432EE0
	// the binary shifts the flag down and tests bit 0: the bit is read as a bool value
	bool IsPickingAllowed_00432F50() const { return (flags >> 7) & 1; }
	cCellRect_00432F50 GetCellArea_00432F50(const cLocation_00432F50 &place); // 0x00431880

	char pad_0x00[0x48];
	uint32_t flags;                                // 0x48
	char pad_0x4c[0x84 - 0x4c];
	cLocation_00432F50 home;                                // 0x84
	char pad_0xac[0x11c - 0xac];
	cRZAutoRefCount<cSC4MySim_00432F50> mySim;              // 0x11c
	int field_0x120;
	cRZAutoRefCount<cISC4CellPicker_00432F50> picker;       // 0x124
};
#pragma code_seg(".text$00432F50")
// lets the player pick the other end of the commute; false when nothing usable was picked
bool cSC4MySimDispatch_00432F50::ValidateCommuteLocation(cLocation_00432F50 &location)
{
	Reset();
	location = cLocation_00432F50();
	location.isSet = true;
	if (IsPickingAllowed_00432F50())
	{
		picker->SetOption(1);
		picker->SetOption(0x10);
		picker->SetFilter(0);
		switch (mySim->GetTravelMode())
		{
		default:
			picker->SetCursorMode(1);
			break;
		case 3:
			picker->SetCursorMode(4);
			break;
		case 2:
			picker->SetCursorMode(2);
			break;
		case 1:
			picker->SetCursorMode(1);
			break;
		}
		picker->SetSelectionSize(1);
		picker->SetStartArea(GetCellArea_00432F50(home));
		picker->SetCaption(0x1cf, 1);
		if (picker->Run() != 1)
			return false;
		cISC4City *city = DAT_00b43cec_00432F50;
		int cellX_00432F50, cellZ_00432F50;
		picker->GetSelectedCell(&cellX_00432F50, &cellZ_00432F50);
		if (!city->CellIsInBounds(cellX_00432F50, cellZ_00432F50))
		{
			cISC4NeighborConnection *connection = DAT_00b43d8c_00432F50->GetConnectionAt(cellX_00432F50, cellZ_00432F50);
			if (!connection)
				return false;
			if (cellX_00432F50 < 0)
				cellX_00432F50 = 0;
			if (cellZ_00432F50 < 0)
				cellZ_00432F50 = 0;
			if (cellX_00432F50 >= city->CellCountX())
				cellX_00432F50 = city->CellCountX() - 1;
			if (cellZ_00432F50 >= city->CellCountZ())
				cellZ_00432F50 = city->CellCountZ() - 1;
			location.inCity = false;
			location.occupant = 0;
			location.SetCell(cellX_00432F50, cellZ_00432F50);
			connection->GetNeighborCell(&location.neighborX, &location.neighborZ);
			return true;
		}
		cISC4OccupantHit_00432F50 *hit = DAT_00b43d08_00432F50->GetOccupantAt(cellX_00432F50, cellZ_00432F50, 0);
		if (hit)
		{
			cISC4BuildingOccupant *building = hit->AsBuildingOccupant();
			if (building)
			{
				cLocation_00432F50 previous(location);
				location.SetByOccupant(building->AsOccupant());
				location.isSet = previous.isSet;
				location.inCity = true;
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
