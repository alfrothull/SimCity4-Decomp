#include <hash_set>
#include "cRZRect.h"
#include "cS3DVector3.h"
#include "cIGZMessage2Standard.h"
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4NetworkLotManager.h"
#include "gzcom.h"

// Virtual slots without a known role are named after their vtable offset.
#define SLOT_0060FC30(n) virtual void vfn_0x##n();
#define SLOT4_0060FC30(n) SLOT_0060FC30(n##0) SLOT_0060FC30(n##4) SLOT_0060FC30(n##8) SLOT_0060FC30(n##c)

class cS3DOccupantModel_0060FC30 { public: SLOT4_0060FC30(0) SLOT4_0060FC30(1) virtual void GetPosition(cS3DVector3 &position); };   // +0x20
class cISC4Occupant_0060FC30 : public cIGZUnknown             // iid 0xA821EF94
{
public:
	SLOT_0060FC30(c) SLOT4_0060FC30(1)
	virtual bool HasAnyFlag(uint32_t flags);          // +0x20
	virtual bool IsOccupantOfType(uint32_t types);    // +0x24
	SLOT_0060FC30(28) SLOT_0060FC30(2c) SLOT4_0060FC30(3) SLOT4_0060FC30(4) SLOT4_0060FC30(5) SLOT4_0060FC30(6) SLOT4_0060FC30(7) SLOT4_0060FC30(8) SLOT4_0060FC30(9) SLOT4_0060FC30(a) SLOT4_0060FC30(b)
	virtual cS3DOccupantModel_0060FC30 *GetModel();            // +0xc0
};
extern cISC4City *gCity_0060FC30;                             // 0xB43CEC

// walks the cells of an area row by row
class cScanningIterator_0060FC30
{
public:
	// codegen-only: the bodies of the constructor (0x60CE90) and SetArea (0x60C960) have to be visible: cl then knows
	// that the iterator does not escape and keeps its members in registers (tested: worse with either one only declared). Both bodies follow the integrated sources.
	cScanningIterator_0060FC30()
		: x(0), z(0), step(1), area((int)0x80000000, (int)0x80000000, 0x7fffffff, 0x7fffffff)
	{
		Start(0, 0);
	}
	void SetArea(int left, int top, int right, int bottom)
	{
		area = cRZRect(left, top, right, bottom);
		if (area.right < area.left)
			area.right = area.left;
		if (area.bottom < area.top)
			area.bottom = area.top;
	}
	void Start(int startX, int startZ)
	{
		state = 0;
		x = startX;
		z = startZ;
		if (!area.ContainsInclusive(x, z))
			state = 2;
	}
	bool GetNext(int &cellX, int &cellZ)
	{
		if (state == 2)
			return false;
		if (state == 0)
			state = 1;
		else
		{
			x += step;
			if (x > area.right)
			{
				x = area.left;
				z += step;
				if (z > area.bottom)
				{
					state = 2;
					return false;
				}
			}
		}
		cellX = x;
		cellZ = z;
		return true;
	}
	unsigned char state;      // 0 not started, 1 running, 2 done
	int x, z;                 // +0x04
	int step;                 // +0x0c
	cRZRect area;             // +0x10
};
// walks the cells on the border of an area
class cBoundaryIterator_0060FC30
{
public:
	cBoundaryIterator_0060FC30();                                          // 0x60C930
	void SetArea(int left, int top, int right, int bottom);       // 0x60C960
	bool GetNext(int &cellX, int &cellZ);                         // 0x60CEE0
	unsigned char state, field_0x01;
	int x, z;
	int step;
	cRZRect area;
};
typedef std::hash_set<uint32_t> cCellSet_0060FC30;
inline uint32_t PackCell_0060FC30(int x, int z) { return ((x & 0xff) << 8) | z; }

class cIGZMessageTarget2_0060FC30 : public cIGZUnknown { public: virtual bool DoMessage(cIGZMessage2Standard *message); };
class cSC4NetworkLotManager_0060FC30 : public cISC4NetworkLotManager, public cIGZMessageTarget2_0060FC30
{
public:
	virtual bool DoMessage(cIGZMessage2Standard *message);
	void UpdateRoadsInCell_0060FC30(int x, int z);                                 // 0x60F980
	void DoRoadDamageChange_0060FC30(int kind, const cRZRect *area, bool added);  // 0x60DF50
	void ProcessUpdateList_0060FC30();                                             // 0x60FA10
	void DoNetworkOccupantRemoved_0060FC30(cISC4Occupant_0060FC30 *occupant);               // 0x60D8B0
	bool CreateLotObjects_0060FC30(cIGZUnknown *lot);                              // 0x60D410
	char pad_0x08[0x6c];
	cCellSet_0060FC30 updateList;                                                  // +0x74
};
#pragma code_seg(".text$0060FC30")
bool cSC4NetworkLotManager_0060FC30::DoMessage(cIGZMessage2Standard *message)
{
	switch (message->GetType())
	{
	case 0x89D3E9F3:
		{
			cISC4Occupant_0060FC30 *occupant;
			if (message->GetIGZUnknown()->QueryInterface(0xA821EF94, (void **)&occupant))
			{
				if (occupant->IsOccupantOfType(0x1F4F) && !occupant->HasAnyFlag(0x200000))
				{
					if (message->GetData1())
					{
						cS3DVector3 position;
						int cellX, cellZ;
						occupant->GetModel()->GetPosition(position);
						gCity_0060FC30->PositionToCell(position.x, position.z, cellX, cellZ);
						UpdateRoadsInCell_0060FC30(cellX, cellZ);
					}
					else
						DoNetworkOccupantRemoved_0060FC30(occupant);
				}
				occupant->Release();
			}
			break;
		}
	case 0x69247DC8:
		DoRoadDamageChange_0060FC30(reinterpret_cast<int>(message->GetData1()), static_cast<const cRZRect *>(message->GetData2()), message->GetData3() != 0);
		break;
	case 0x07699455:
		{
			const cRZRect *changed = static_cast<const cRZRect *>(message->GetData2());
			cScanningIterator_0060FC30 iterator;
			cRZRect area = *changed;
			--area.left;
			--area.top;
			++area.right;
			++area.bottom;
			iterator.SetArea(area.left, area.top, area.right, area.bottom);
			iterator.Start(area.left, area.top);
			cISC4City *city = gCity_0060FC30;
			int cellCountX = city->CellCountX();
			int cellCountZ = city->CellCountZ();
			int x, z;
			while (iterator.GetNext(x, z))
			{
				if (x >= 0 && z >= 0 && x < cellCountX && z < cellCountZ)
					updateList.insert(PackCell_0060FC30(x, z));
			}
			ProcessUpdateList_0060FC30();
			break;
		}
	case 0x99EF1143:
		{
			cISC4Occupant_0060FC30 *occupant;
			if (static_cast<cIGZUnknown *>(message->GetVoid1())->QueryInterface(0xA821EF94, (void **)&occupant))
			{
				if (occupant->IsOccupantOfType(0x1F4F) && !occupant->HasAnyFlag(0x200000))
					DoNetworkOccupantRemoved_0060FC30(occupant);
				occupant->Release();
			}
			break;
		}
	case 0xE8BDA2E7:
		{
			cISC4Lot *lot;
			if (message->GetIGZUnknown()->QueryInterface(0xE818FCED, (void **)&lot))
			{
				cRZRect area;
				lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(area));
				--area.left;
				--area.top;
				++area.right;
				++area.bottom;
				cBoundaryIterator_0060FC30 iterator;
				iterator.SetArea(area.left, area.top, area.right, area.bottom);
				cISC4City *city = gCity_0060FC30;
				int cellCountX = city->CellCountX();
				int cellCountZ = city->CellCountZ();
				int x, z;
				while (iterator.GetNext(x, z))
				{
					if (x >= 0 && z >= 0 && x < cellCountX && z < cellCountZ)
						updateList.insert(PackCell_0060FC30(x, z));
				}
				ProcessUpdateList_0060FC30();
				lot->Release();
			}
			break;
		}
	case 0xA9B6C2D6:
		CreateLotObjects_0060FC30(static_cast<cIGZUnknown *>(message->GetVoid1()));
		break;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
