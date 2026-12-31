//@@block 0072B480
#include <vector>
#include "cISC4City.h"

struct sFloatRect_0072B480
{
	float left, top, right, bottom;
	sFloatRect_0072B480() {}
	sFloatRect_0072B480(const sFloatRect_0072B480 &o) : left(o.left), top(o.top), right(o.right), bottom(o.bottom) {}
};
struct sCellRect_0072B480
{
	int left, top, right, bottom;
	void Offset(int x, int z) { left += x; top += z; right += x; bottom += z; }
};
// One object of a lot configuration (0x34 bytes).
struct sLotObject_0072B480
{
	uint8_t kind;                                     // +0x00, 5 and 6 are checked here
	uint8_t field_0x01;
	uint8_t rotation;                                 // +0x02
	char pad_0x03[0xd];
	sFloatRect_0072B480 bounds;                                // +0x10
	char pad_0x20[8];
	std::vector<uint32_t> ids;                        // +0x28
};
struct cISC4LotConfiguration_0072B480
{
	virtual void vfn_0x00_0072B480(); virtual void vfn_0x04_0072B480(); virtual void vfn_0x08_0072B480(); virtual void vfn_0x0c_0072B480(); virtual void vfn_0x10_0072B480(); virtual void vfn_0x14_0072B480(); virtual void vfn_0x18_0072B480();
	virtual void GetSize(int *width, int *depth);     // +0x1c
	virtual void vfn_0x20(); virtual void vfn_0x24_0072B480(); virtual void vfn_0x28_0072B480(); virtual void vfn_0x2c_0072B480(); virtual void vfn_0x30_0072B480(); virtual void vfn_0x34_0072B480(); virtual void vfn_0x38_0072B480(); virtual void vfn_0x3c_0072B480();
	virtual void vfn_0x40_0072B480(); virtual void vfn_0x44_0072B480(); virtual void vfn_0x48_0072B480(); virtual void vfn_0x4c_0072B480(); virtual void vfn_0x50_0072B480(); virtual void vfn_0x54_0072B480(); virtual void vfn_0x58_0072B480();
	virtual const std::vector<sLotObject_0072B480> *GetLotConfigurationObjectArray();   // +0x5c
};
struct cISC4OccupantManager_0072B480
{
	virtual void vfn_0x00_0072B480(); virtual void vfn_0x04_0072B480(); virtual void vfn_0x08_0072B480(); virtual void vfn_0x0c_0072B480(); virtual void vfn_0x10_0072B480(); virtual void vfn_0x14_0072B480(); virtual void vfn_0x18_0072B480(); virtual void vfn_0x1c_0072B480();
	virtual void vfn_0x20(); virtual void vfn_0x24_0072B480(); virtual void vfn_0x28_0072B480(); virtual void vfn_0x2c_0072B480(); virtual void vfn_0x30_0072B480(); virtual void vfn_0x34_0072B480(); virtual void vfn_0x38_0072B480(); virtual void vfn_0x3c_0072B480();
	virtual void vfn_0x40_0072B480(); virtual void vfn_0x44_0072B480(); virtual void vfn_0x48_0072B480(); virtual void vfn_0x4c_0072B480(); virtual void vfn_0x50_0072B480(); virtual void vfn_0x54_0072B480(); virtual void vfn_0x58_0072B480(); virtual void vfn_0x5c_0072B480();
	virtual void vfn_0x60_0072B480(); virtual void vfn_0x64_0072B480(); virtual void vfn_0x68_0072B480(); virtual void vfn_0x6c_0072B480(); virtual void vfn_0x70_0072B480(); virtual void vfn_0x74_0072B480(); virtual void vfn_0x78_0072B480(); virtual void vfn_0x7c_0072B480();
	virtual void vfn_0x80_0072B480(); virtual void vfn_0x84_0072B480();
	virtual bool vfn_0x88(int x, int z);              // +0x88 (class inferred from the member at +0x34)
	virtual bool vfn_0x8c(int x, int z);              // +0x8c
};
// class name inferred; the global is 0xB43CF0
struct cISC4NetworkManager_0072B480
{
	virtual void vfn_0x00_0072B480(); virtual void vfn_0x04_0072B480(); virtual void vfn_0x08_0072B480(); virtual void vfn_0x0c_0072B480(); virtual void vfn_0x10_0072B480(); virtual void vfn_0x14_0072B480(); virtual void vfn_0x18_0072B480(); virtual void vfn_0x1c_0072B480();
	virtual bool vfn_0x20(int x, int z, int, int);    // +0x20
};
extern cISC4NetworkManager_0072B480 *gNetworkManager_0072B480;          // 0xB43CF0
// 0x4BDFD0, body as in its integrated source (GM1780_004BDFD0_MU.cpp, not byte-verified here). Visible, as the original
// caller keeps the edges of the rotated rectangle in registers and spill slots: cl knew that the callee does not keep the address.
inline void RotateCellRect_0072B480(uint32_t rotation, int width, int depth, sCellRect_0072B480 *cells, sCellRect_0072B480 *out)
{
	width = width - 1;
	depth = depth - 1;
	switch (rotation)
	{
	case 0:
		out->left = width - cells->right;
		out->right = width - cells->left;
		out->top = depth - cells->bottom;
		out->bottom = depth - cells->top;
		return;
	case 1:
		out->left = cells->top;
		out->right = cells->bottom;
		out->top = width - cells->right;
		out->bottom = width - cells->left;
		return;
	case 2:
		*out = *cells;
		return;
	case 3:
		out->top = cells->left;
		out->bottom = cells->right;
		out->left = depth - cells->bottom;
		out->right = depth - cells->top;
		return;
	}
}

class cSC4ZoneDeveloper_0072B480
{
public:
	virtual void vfn_0x00_0072B480(); virtual void vfn_0x04_0072B480(); virtual void vfn_0x08_0072B480(); virtual void vfn_0x0c_0072B480(); virtual void vfn_0x10_0072B480(); virtual void vfn_0x14_0072B480(); virtual void vfn_0x18_0072B480(); virtual void vfn_0x1c_0072B480();
	virtual void vfn_0x20();
	virtual bool IsOccupied_0072B480(int x, int z);            // +0x24
	char pad_0x04[0x20];
	cISC4City *city;                                  // +0x24
	char pad_0x28[0xc];
	cISC4OccupantManager_0072B480 *occupantManager;            // +0x34
	int CheckPlacement(sCellRect_0072B480 lotCells, int rotation, cISC4LotConfiguration_0072B480 *lot);
};

#pragma code_seg(".text$0072B480")
// Returns 5 or 6 when an object of that kind would be blocked at the cells of the lot, 8 when the lot fits.
int cSC4ZoneDeveloper_0072B480::CheckPlacement(sCellRect_0072B480 lotCells, int rotation, cISC4LotConfiguration_0072B480 *lot)
{
	bool blocked5 = false;
	bool blocked6 = false;
	const std::vector<sLotObject_0072B480> &objects = *lot->GetLotConfigurationObjectArray();
	int width, depth;
	lot->GetSize(&width, &depth);
	for (uint32_t i = 0; i < objects.size(); ++i)
	{
		if (objects[i].kind == 5)
		{
			uint32_t id = objects[i].ids.empty() ? 0 : objects[i].ids.front();
			sFloatRect_0072B480 bounds = objects[i].bounds;
			sCellRect_0072B480 source, cells;
			city->PositionToCell(bounds.right + 8.0f, bounds.bottom + 8.0f, source.left, source.top);
			city->PositionToCell(bounds.left + 8.0f, bounds.top + 8.0f, source.right, source.bottom);
			--source.right;
			--source.bottom;
			RotateCellRect_0072B480(rotation, width, depth, &source, &cells);
			cells.Offset(lotCells.left, lotCells.top);
			for (int z = cells.top; z <= cells.bottom; ++z)
			{
				for (int x = cells.left; x <= cells.right; ++x)
				{
					if (!occupantManager->vfn_0x88(x, z) || occupantManager->vfn_0x8c(x, z))
					{
						blocked5 = true;
						break;
					}
				}
			}
			if (id == 1)
			{
				sCellRect_0072B480 front = cells;
				switch ((objects[i].rotation + rotation + 2) % 4)
				{
				case 0:
					front.top = cells.top - 2;
					front.bottom = cells.top - 1;
					break;
				case 1:
					front.left = cells.right + 1;
					front.right = cells.right + 2;
					break;
				case 2:
					front.top = cells.bottom + 1;
					front.bottom = cells.bottom + 2;
					break;
				case 3:
					front.left = cells.left - 2;
					front.right = cells.left - 1;
					break;
				}
				for (int z = front.top; z <= front.bottom; ++z)
				{
					for (int x = front.left; x <= front.right; ++x)
					{
						if (!city->CellIsInBounds(x, z) || !gNetworkManager_0072B480->vfn_0x20(x, z, 0, 0))
						{
							blocked5 = true;
							break;
						}
					}
				}
			}
		}
		else if (objects[i].kind == 6)
		{
			sFloatRect_0072B480 bounds = objects[i].bounds;
			sCellRect_0072B480 source, cells;
			city->PositionToCell(bounds.right + 8.0f, bounds.bottom + 8.0f, source.left, source.top);
			city->PositionToCell(bounds.left + 8.0f, bounds.top + 8.0f, source.right, source.bottom);
			--source.right;
			--source.bottom;
			RotateCellRect_0072B480(rotation, width, depth, &source, &cells);
			cells.Offset(lotCells.left, lotCells.top);
			for (int z = cells.top; z <= cells.bottom; ++z)
			{
				for (int x = cells.left; x <= cells.right; ++x)
				{
					if (IsOccupied_0072B480(x, z))
					{
						blocked6 = true;
						break;
					}
				}
			}
		}
	}
	if (blocked6)
		return 6;
	if (blocked5)
		return 5;
	return 8;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
