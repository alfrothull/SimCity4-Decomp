#include <string.h>
#include <vector>
#include <list>
#include "cS3DVector3.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4LineItem.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4PowerLineOccupant.h"
#include "gzcom.h"

struct cISCPropertyHolder;
struct sBoundingBox_006EBF60
{
	cS3DVector3 minCorner;
	cS3DVector3 maxCorner;
	sBoundingBox_006EBF60() : minCorner(1.0f, 1.0f, 1.0f), maxCorner(0.0f, 0.0f, 0.0f) {}
};
struct sCellRect_006EBF60
{
	int x1, z1, x2, z2;
	sCellRect_006EBF60() {}
	sCellRect_006EBF60(int left, int top, int right, int bottom) : x1(left), z1(top), x2(right), z2(bottom) {}
};
// The occupant interface names below are guesses from how this function uses them.
struct cISC4PowerPoleOccupant_006EBF60 : cIGZUnknown
{
	virtual void vfn_0x0c_006EBF60(); virtual void vfn_0x10_006EBF60(); virtual void vfn_0x14_006EBF60(); virtual void vfn_0x18(); virtual void vfn_0x1c_006EBF60();
	virtual void GetCell(int &x, int &z);   // +0x20
	virtual void vfn_0x24_006EBF60(); virtual void vfn_0x28_006EBF60(); virtual void vfn_0x2c_006EBF60(); virtual void vfn_0x30_006EBF60();
	virtual bool vfn_0x34();   // +0x34
};
struct BudgetItem
{
	uint32_t departmentId;
	uint32_t lineItemId;
	uint32_t field_0x08[5];
	uint32_t field_0x1c_006EBF60;
	BudgetItem() : field_0x1c_006EBF60(0) {}
};
extern cISC4BudgetSimulator *gBudgetSimulator_006EBF60;   // 0xB43D64
bool GetPropertyValue_006EBF60(cISCPropertyHolder *properties, uint32_t id, __int64 &value);    // 0x5FD4B0
bool GetPropertyValue_006EBF60(cISCPropertyHolder *properties, uint32_t id, uint32_t &value);   // 0x5FD480
bool GetPropertyValue_006EBF60(cISCPropertyHolder *properties, uint32_t id, int &value);        // 0x5FD450
struct sPowerSource_006EBF60 { uint32_t field_0x00; cISC4Occupant *occupant; };
struct cSC4PowerSimulator_006EBF60
{
	char pad_0x00[0xc];
	bool isActive;                                    // +0x0c
	char pad_0x0d[0xb];
	cISC4City *city;                                  // +0x18
	char pad_0x1c[0x4c];
	int consumerCount;                                // +0x68
	char pad_0x6c[8];
	int monthlyConsumption;                           // +0x74
	__int64 monthlyCost;                              // +0x78
	char pad_0x80[4];
	std::vector<std::vector<uint16_t> > consumption;  // +0x84
	char pad_0x90[0x208];
	std::list<sPowerSource_006EBF60> powerSources;             // +0x298
	std::vector<cISC4PowerPoleOccupant_006EBF60 *> poles;    // +0x29c
	char pad_0x2a8[0x10];
	int poleCount;                                   // +0x2b8
	char pad_0x2bc[0x20];
	int sourceCount;                                  // +0x2dc
	int sourceCountByType[22];                        // +0x2e0
	bool isDirty;                                     // +0x338
	void ExpandDirtyCells_006EBF60(const sCellRect_006EBF60 &cells);    // 0x6EAE20
	void InvalidateCells_006EBF60(const sCellRect_006EBF60 &cells);     // 0x6EB230
	void RemoveOccupant(cISC4Occupant *occupant);
};
#pragma code_seg(".text$006EBF60")
void cSC4PowerSimulator_006EBF60::RemoveOccupant(cISC4Occupant *occupant)
{
	if (!isActive)
		return;
	sCellRect_006EBF60 cells;
	uint32_t type = occupant->GetType();
	if (type == 0x2890d4de)
	{
		cISC4PowerPoleOccupant_006EBF60 *pole;
		if (occupant->QueryInterface(0xa8c86142, (void **)&pole))
		{
			if (!pole->vfn_0x34())
			{
				int x, z;
				pole->GetCell(x, z);
				cells.x1 = x;
				cells.x2 = x;
				cells.z1 = z;
				cells.z2 = z;
				ExpandDirtyCells_006EBF60(cells);
				InvalidateCells_006EBF60(cells);
				for (std::vector<cISC4PowerPoleOccupant_006EBF60 *>::iterator it = poles.begin(), last = poles.end(); it != last; ++it)
				{
					cISC4PowerPoleOccupant_006EBF60 *candidate = *it;
					if (candidate == pole)
					{
						candidate->Release();
						poles.erase(it);
						--poleCount;
						break;
					}
				}
				cISCPropertyHolder *properties = occupant->AsPropertyHolder();
				__int64 cost = 0;
				GetPropertyValue_006EBF60(properties, 0x9132de8, cost);
				monthlyCost -= cost;
				isDirty = true;
			}
			pole->Release();
		}
	}
	else if (type == 0x990b2ea)
	{
		cISC4PowerLineOccupant *powerLine;
		if (occupant->QueryInterface(0xc98f3b24, (void **)&powerLine))
		{
			if (!powerLine->IsPreview())
			{
				int x, z;
				powerLine->GetCell(reinterpret_cast<uint32_t &>(x), reinterpret_cast<uint32_t &>(z));
				cells.x1 = x;
				cells.x2 = x;
				cells.z1 = z;
				cells.z2 = z;
				ExpandDirtyCells_006EBF60(cells);
				InvalidateCells_006EBF60(cells);
				isDirty = true;
			}
			powerLine->Release();
		}
	}
	else if (type == 0xc772bf98)
	{
		cISC4NetworkOccupant *network = 0;
		if (occupant->QueryInterface(0xa821ef94, (void **)&network))
		{
			if (!network->HasNetworkFlag(0x80000000) && network->HasNetworkFlag(0x40000))
			{
				int x, z;
				network->GetOccupiedCell(reinterpret_cast<uint32_t &>(x), reinterpret_cast<uint32_t &>(z));
				cells.x1 = x;
				cells.x2 = x;
				cells.z1 = z;
				cells.z2 = z;
				InvalidateCells_006EBF60(cells);
				isDirty = true;
			}
			network->Release();
		}
	}
	else if (type == 0x278128a0)
	{
		sBoundingBox_006EBF60 box;
		occupant->GetBoundingBox(reinterpret_cast<cS3DVector3 *>(&box.minCorner), reinterpret_cast<cS3DVector3 *>(&box.maxCorner));
		float centerZ = (box.minCorner.z + box.maxCorner.z) * 0.5f;
		float centerX = (box.minCorner.x + box.maxCorner.x) * 0.5f;
		int cellX = (int)(centerX / city->CellWidthX());
		int cellZ = (int)(centerZ / city->CellWidthZ());
		cISCPropertyHolder *properties = occupant->AsPropertyHolder();
		uint32_t consumed = 0;
		uint32_t produced = 0;
		GetPropertyValue_006EBF60(properties, 0x27812854, consumed);
		GetPropertyValue_006EBF60(properties, 0x27812852, produced);
		if (consumed > 0 && consumed > produced)
		{
			consumption[cellX][cellZ] -= (uint16_t)consumed;
			if (consumed > 0)
			{
				if (--consumerCount < 0)
					consumerCount = 0;
				monthlyConsumption -= consumed;
				if (monthlyConsumption < 0)
					monthlyConsumption = 0;
			}
		}
		occupant->GetBoundingCityCells(reinterpret_cast<SC4Rect<int32_t> &>(cells));
		ExpandDirtyCells_006EBF60(cells);
		InvalidateCells_006EBF60(cells);
		cISC4BudgetSimulator *budget = gBudgetSimulator_006EBF60;
		BudgetItem entry;
		if (budget->GetBudgetItemForPurpose(properties, 0xca58e540, reinterpret_cast<cISC4BudgetSimulator::BudgetItem &>(entry)))
		{
			cISC4DepartmentBudget *department = budget->GetDepartmentBudget(entry.departmentId);
			if (department)
			{
				cISC4LineItem *lineItem = department->GetLineItem(entry.lineItemId);
				if (lineItem)
				{
					department->RemoveLocallyFundedObject(properties, 0xca58e540);
					lineItem->SetSecondaryInfoField(lineItem->GetSecondaryInfoField() - 1);
				}
			}
		}
		for (std::list<sPowerSource_006EBF60>::iterator it = powerSources.begin(), last = powerSources.end(); it != last; ++it)
		{
			if (it->occupant == occupant)
			{
				int sourceType = 0;
				GetPropertyValue_006EBF60(properties, 0x27812853, sourceType);
				it->occupant->Release();
				powerSources.erase(it);
				--sourceCountByType[sourceType];
				--sourceCount;
				isDirty = true;
				break;
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
