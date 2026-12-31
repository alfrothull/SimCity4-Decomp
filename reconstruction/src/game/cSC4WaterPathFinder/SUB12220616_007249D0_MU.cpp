#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cRZRect.h"

class cIGZMessage2Standard_007249D0
{
public:
	virtual void vfn_0x00_007249D0(); virtual void vfn_0x04_007249D0(); virtual void vfn_0x08_007249D0(); virtual void vfn_0x0c_007249D0();
	virtual uint32_t GetType();                      // +0x10
	virtual void vfn_0x14_007249D0(); virtual void vfn_0x18_007249D0(); virtual void vfn_0x1c_007249D0(); virtual void vfn_0x20_007249D0();
	virtual uint32_t GetData1();                     // +0x24
	virtual cISC4Occupant *GetVoid1();            // +0x28
	virtual void vfn_0x2c_007249D0(); virtual void vfn_0x30_007249D0(); virtual void vfn_0x34_007249D0();
	virtual uint32_t GetData2();                     // +0x38
	virtual void vfn_0x3c_007249D0(); virtual void vfn_0x40_007249D0(); virtual void vfn_0x44_007249D0(); virtual void vfn_0x48_007249D0();
	virtual uint32_t GetData3();                     // +0x4C
};
class cISC4TerrainQuery_007249D0                                          // 0xB43CF4, name is a guess
{
public:
	virtual void vfn_0x00_007249D0(); virtual void vfn_0x04_007249D0(); virtual void vfn_0x08_007249D0(); virtual void vfn_0x0c_007249D0(); virtual void vfn_0x10_007249D0();
	virtual void vfn_0x14_007249D0(); virtual void vfn_0x18_007249D0(); virtual void vfn_0x1c_007249D0(); virtual void vfn_0x20_007249D0(); virtual void vfn_0x24_007249D0();
	virtual void vfn_0x28_007249D0(); virtual void vfn_0x2c_007249D0(); virtual void vfn_0x30_007249D0(); virtual void vfn_0x34_007249D0(); virtual void vfn_0x38_007249D0();
	virtual void vfn_0x3c_007249D0(); virtual void vfn_0x40_007249D0(); virtual void vfn_0x44_007249D0(); virtual void vfn_0x48_007249D0(); virtual void vfn_0x4c_007249D0();
	virtual void vfn_0x50_007249D0(); virtual void vfn_0x54_007249D0(); virtual void vfn_0x58_007249D0(); virtual void vfn_0x5c_007249D0(); virtual void vfn_0x60_007249D0();
	virtual void vfn_0x64_007249D0(); virtual void vfn_0x68_007249D0(); virtual void vfn_0x6c_007249D0(); virtual void vfn_0x70_007249D0(); virtual void vfn_0x74_007249D0();
	virtual void vfn_0x78_007249D0(); virtual void vfn_0x7c_007249D0(); virtual void vfn_0x80_007249D0(); virtual void vfn_0x84_007249D0();
	virtual bool vfn_0x88(int cellX, int cellZ);     // +0x88
};
extern cISC4City *gCity_007249D0;                                         // 0xB43CEC
extern cISC4TerrainQuery_007249D0 *gTerrainQuery_007249D0;                         // 0xB43CF4
class cSC4WaterPathFinder_007249D0
{
public:
	virtual bool QueryInterface(uint32_t id, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cIGZMessage2Standard_007249D0 *message);
	void RebuildDirtyCells_007249D0();                        // 0x724840, name is a guess
	// codegen-only (tested): __forceinline here and on InvalidateCity_007249D0 because plain inline leaves calls; the original expands both
	__forceinline void AddDirtyCells_007249D0(const cRZRect &cells_007249D0)
	{
		if (dirty)
			dirtyCells.Union(dirtyCells, cells_007249D0);
		else
		{
			dirtyCells = cells_007249D0;
			dirty = true;
		}
	}
	__forceinline void InvalidateCity_007249D0(cISC4City *city)
	{
		dirtyCells.Set(0, 0, city->CellCountX() - 1, city->CellCountZ() - 1);
		dirty = true;
	}
	char pad_0x0004[0x3044];
	cRZRect dirtyCells;                              // +0x3048
	bool dirty;                                      // +0x3058
};
#pragma code_seg(".text$007249D0")
bool cSC4WaterPathFinder_007249D0::DoMessage(cIGZMessage2Standard_007249D0 *message)
{
	switch (message->GetType())
	{
	case 0x278e6003:
	case 0x678e6e3a:
	{
		int cellCountX = gCity_007249D0->CellCountX();
		int cellCountZ = gCity_007249D0->CellCountZ();
		uint32_t cornerX = message->GetData1();
		uint32_t cornerZ = message->GetData2();
		cRZRect cells_007249D0((cornerX >> 16) - 1, (cornerZ >> 16) - 1, (unsigned short)cornerX, (unsigned short)cornerZ);
		if (cells_007249D0.left < 0)
			cells_007249D0.left = 0;
		if (cells_007249D0.right >= cellCountX)
			cells_007249D0.right = cellCountX - 1;
		if (cells_007249D0.top < 0)
			cells_007249D0.top = 0;
		if (cells_007249D0.bottom >= cellCountZ)
			cells_007249D0.bottom = cellCountZ - 1;
		AddDirtyCells_007249D0(cells_007249D0);
		break;
	}
	case 0x26d31ec1:
	{
		InvalidateCity_007249D0(gCity_007249D0);
		RebuildDirtyCells_007249D0();
		break;
	}
	case 0x99ef1142:
	case 0x99ef1143:
		if (message->GetData3() == 0xc772bf98)
		{
			cRZRect cells_007249D0;
			message->GetVoid1()->GetBoundingCityCells(reinterpret_cast<SC4Rect<int32_t> &>(cells_007249D0));
			if (gTerrainQuery_007249D0->vfn_0x88(cells_007249D0.left, cells_007249D0.top))
				AddDirtyCells_007249D0(cells_007249D0);
		}
		break;
	case 0x6a3b0afd:
		if (dirty)
			RebuildDirtyCells_007249D0();
		break;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
