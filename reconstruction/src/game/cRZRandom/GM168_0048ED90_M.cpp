// cSC4EffectMaps (vtable 0x00A9F008, slot 11): clears a cell rectangle of one map and marks the maps as changed
#include <vector>
#include "cS3DVector3.h"

struct cCellRect
{
	bool operator!=(const cCellRect &o) const { return left != o.left || top != o.top || right != o.right || bottom != o.bottom; }
	int left, top, right, bottom;
	cCellRect() {}
	cCellRect(int left_, int top_, int right_, int bottom_) : left(left_), top(top_), right(right_), bottom(bottom_) {}
	bool Intersect(const cCellRect &a, const cCellRect &b);  // 0x48ED90
};
class cSC4EffectMaps
{
public:
	void ClearRect(unsigned int map, const cCellRect &rect);
	int pad_0x00[5];
	std::vector<std::vector<unsigned int> > mMaps;             // +0x14
	int pad_0x20[2];
	int mWidth;                                                // +0x28
	int pad_0x2c[3];
	cCellRect mBounds;                                           // +0x38
	bool mDirty;                                               // +0x48
};
struct cCellBits
{
    cCellRect bounds;
    int pad_0x10;
    unsigned int width, height;
    int pad_0x1c;
    unsigned int **rows;
    bool Get(int x, int z) const {
        unsigned int dx = x - bounds.left, dz = z - bounds.top;
        if (dx < width && dz < height) return (rows[dx][dz >> 5] & (1 << (dz & 0x1f))) != 0;
        return false;
    }
};
class cSC4LandfillZone
{
public:
    char pad_0x00[0xc];
    cCellBits *cells;
    void HandleCellTerrainChange(int x, int z);   // 0x6BCBC0
    void HandleTerrainChange(const cCellRect &area);
};
#pragma code_seg()
struct tOverlay                                      // 0xB4 bytes
{
	char pad_0x00[0xc];
	cCellRect cells;                                   // +0x0c
	char pad_0x1c[0xb4 - 0x1c];
};
class cSTEOverlayManager
{
public:
	void UpdateStaticOverlayRect(int index, const cCellRect &cells);
	void AddOverlayToCells(int index, const cCellRect &cells);        // 0x00738230
	void RemoveOverlayFromCells(int index, const cCellRect &cells);   // 0x007382E0
	void RedisplayStaticOverlay(int index);          // 0x00737D40

	char pad_0x00[0x78];
	cCellRect cellBounds;                              // +0x78
	char pad_0x88[0x10];
	std::vector<tOverlay> overlays;                  // +0x98
};
#pragma code_seg()
#pragma code_seg(".text$0048ED90")
// Body from the integrated source (GM168_0048ED90_M.cpp); visible, so that the fields of the rectangle stay known.
bool cCellRect::Intersect(const cCellRect &a, const cCellRect &b)
{
	if (a.right < b.left || a.left > b.right || a.bottom < b.top || a.top > b.bottom)
	{
		bottom = 0;
		top = 0;
		right = 0;
		left = 0;
		return false;
	}
	left = a.left > b.left ? a.left : b.left;
	top = a.top > b.top ? a.top : b.top;
	right = a.right < b.right ? a.right : b.right;
	bottom = a.bottom < b.bottom ? a.bottom : b.bottom;
	return true;
}
#pragma code_seg(".text$00586640")
void cSC4EffectMaps::ClearRect(unsigned int map, const cCellRect &rect)
{
	cCellRect area = rect;
	map--;
	if (map < mMaps.size())
	{
		if (area.Intersect(area, mBounds))
		{
			for (int y = area.top; y <= area.bottom; ++y)
				for (int x = area.left; x <= area.right; ++x)
					mMaps[map][y * mWidth + x] = 0;
		}
		mDirty = true;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/cRZRandom/GM168_0048ED90_M.cpp
// merge-vas: 00586640

struct cS3DBox_007D6CC0 { cS3DVector3 low, high; };
// Rounds to nearest by adding 1.5 * 2^23 and reading the mantissa.
inline int RoundToInt_007D6CC0(float value)
{
	float biased = value + 12582912.0f;
	return *reinterpret_cast<int *>(&biased) - 0x4b400000;
}
inline int FloorToInt_007D6CC0(float value)
{
	int result = RoundToInt_007D6CC0((float)(value - 0.5f));
	if (value == static_cast<float>(result + 1))
		result = result + 1;
	return result;
}
inline int CeilToInt_007D6CC0(float value)
{
	int result = RoundToInt_007D6CC0((float)(value + 0.5f));
	if (value == static_cast<float>(result - 1))
		result = result - 1;
	return result;
}
#pragma code_seg()
class cSC4LightingManager_007D6CC0
{
public:
	char pad_0x00[0x64];
	cS3DVector3 sunDirection;            // +0x64
	char pad_0x70[0x12c - 0x70];
	float cellCountX;                    // +0x12c
	float cellCountZ;                    // +0x130
	char pad_0x134[0x144 - 0x134];
	float cellSize;                      // +0x144
	float inverseCellSize;               // +0x148
	char pad_0x14c[0x18c - 0x14c];
	float *heights;                      // +0x18c
	char pad_0x190[0x1c8 - 0x190];
	int strideX;                         // +0x1c8
	int strideZ;                         // +0x1cc
	int firstHeight;                     // +0x1d0

	float Height(int x, int z) const { return heights[strideX * x + strideZ * z + firstHeight]; }
	bool CalcShadowTerrainRect(int, int, const cS3DBox_007D6CC0 &box, cCellRect &result);
};
#pragma code_seg(".text$007D6CC0")
// Grows the cell rectangle under a box along the sun direction until the terrain is above the shadow ray.
bool cSC4LightingManager_007D6CC0::CalcShadowTerrainRect(int, int, const cS3DBox_007D6CC0 &box, cCellRect &result)
{
	cCellRect rect;
	rect.left = FloorToInt_007D6CC0(box.low[0] * inverseCellSize);
	rect.right = CeilToInt_007D6CC0(box.high[0] * inverseCellSize);
	rect.top = FloorToInt_007D6CC0(box.low[2] * inverseCellSize);
	rect.bottom = CeilToInt_007D6CC0(box.high[2] * inverseCellSize);
	rect.Intersect(cCellRect(0, 0, static_cast<int>(cellCountX), static_cast<int>(cellCountZ)), rect);
	float slopeX = sunDirection.y / sunDirection.x;
	float slopeZ = sunDirection.y / sunDirection.z;
	float height;
	if (sunDirection.x > 0.0f)
	{
		if (sunDirection.z > 0.0f)
		{
			height = (rect.bottom * cellSize - box.high.z) * slopeZ + box.high.y;
			while (rect.bottom < cellCountZ && height > Height(rect.left, rect.bottom))
			{
				rect.bottom++;
				height += slopeZ * cellSize;
			}
			while (rect.bottom < cellCountZ && height > Height(rect.right, rect.bottom))
			{
				rect.bottom++;
				height += slopeZ * cellSize;
			}
			height = (rect.right * cellSize - box.high.x) * slopeX + box.high.y;
			while (rect.right < cellCountX && height > Height(rect.right, rect.bottom))
			{
				rect.right++;
				height += slopeX * cellSize;
			}
		}
		else
		{
			height = (rect.right * cellSize - box.high.x) * slopeX + box.high.y;
			while (rect.right < cellCountX && height > Height(rect.right, rect.bottom))
			{
				rect.right++;
				height += slopeX * cellSize;
			}
			while (rect.right < cellCountX && height > Height(rect.right, rect.top))
			{
				rect.right++;
				height += slopeX * cellSize;
			}
			height = (rect.top * cellSize - box.low.z) * slopeZ + box.high.y;
			while (rect.top > 0 && height > Height(rect.right, rect.top))
			{
				rect.top--;
				height -= slopeZ * cellSize;
			}
		}
	}
	else
	{
		if (sunDirection.z > 0.0f)
		{
			height = (rect.left * cellSize - box.low.x) * slopeX + box.high.y;
			while (rect.left > 0 && height > Height(rect.left, rect.top))
			{
				rect.left--;
				height -= slopeX * cellSize;
			}
			while (rect.left > 0 && height > Height(rect.left, rect.bottom))
			{
				rect.left--;
				height -= slopeX * cellSize;
			}
			height = (rect.bottom * cellSize - box.high.z) * slopeZ + box.high.y;
			while (rect.bottom < cellCountZ && height > Height(rect.left, rect.bottom))
			{
				rect.bottom++;
				height += slopeZ * cellSize;
			}
		}
		else
		{
			height = (rect.top * cellSize - box.low.z) * slopeZ + box.high.y;
			while (rect.top > 0 && height > Height(rect.right, rect.top))
			{
				rect.top--;
				height -= slopeZ * cellSize;
			}
			while (rect.top > 0 && height > Height(rect.left, rect.top))
			{
				rect.top--;
				height -= slopeZ * cellSize;
			}
			height = (rect.left * cellSize - box.low.x) * slopeX + box.high.y;
			while (rect.left > 0 && height > Height(rect.left, rect.top))
			{
				rect.left--;
				height -= slopeX * cellSize;
			}
		}
	}
	result = rect;
	return true;
}
#pragma code_seg()
#pragma code_seg(".text$006BCF20")
// Passes a terrain change on to every cell of the zone inside the changed area.
void cSC4LandfillZone::HandleTerrainChange(const cCellRect &area)
{
	cCellRect changed;
	if (changed.Intersect(area, cells->bounds))
	{
		for (int x = changed.left; x <= changed.right; x++)
			for (int z = changed.top; z <= changed.bottom; z++)
				if (cells->Get(x, z))
					HandleCellTerrainChange(x, z);
	}
}
#pragma code_seg()
#pragma code_seg(".text$007393B0")
void cSTEOverlayManager::UpdateStaticOverlayRect(int index, const cCellRect &cells)
{
	tOverlay &overlay = overlays[index];
	cCellRect clipped;
	clipped.Intersect(cells, cellBounds);
	if (clipped != overlay.cells)
	{
		RemoveOverlayFromCells(index, overlay.cells);
		RedisplayStaticOverlay(index);
		overlay.cells = clipped;
		AddOverlayToCells(index, overlay.cells);
	}
	RedisplayStaticOverlay(index);
}
#pragma code_seg()
// 0x0048ED90, body of the integrated source (GM168_0048ED90_M.cpp); visible, so that cl knows that the rect does not escape
// merge-vas: 007393B0
// merge-vas: 006BCF20
// merge-vas: 007D6CC0
