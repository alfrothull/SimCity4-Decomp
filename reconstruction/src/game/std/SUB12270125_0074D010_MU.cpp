#include <math.h>
#include <map>
#include <set>
#include <vector>
#include "gzcom.h"

#pragma intrinsic(fabs)

template <class T> struct SC4Rect_0074D010
{
	// inline in the original too: written out in the condition, cl no longer expands visited.lower_bound() behind it
	bool Contains(T x, T z) const { return x >= left && z >= top && x <= right && z <= bottom; }
	T left, top, right, bottom;
};

#define SLOTS4_0074D010(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define SLOTS16_0074D010(a) SLOTS4_0074D010(a##0) SLOTS4_0074D010(a##1) SLOTS4_0074D010(a##2) SLOTS4_0074D010(a##3)

class cISC4RegionalCity_0074D010;
// The cities of the region by region cell; names inferred from the use below.
class cISC4RegionalCityMap_0074D010
{
public:
	SLOTS4_0074D010(slot0) SLOTS4_0074D010(slot1) virtual void vfn_0x20_0074D010(); virtual void vfn_0x24_0074D010(); virtual void vfn_0x28_0074D010();
	virtual cISC4RegionalCity_0074D010 **GetCity(int32_t x, int32_t z);              // +0x2C
	SLOTS4_0074D010(slot3) SLOTS4_0074D010(slot4)
	virtual int32_t GetHeight();                                  // +0x50
	virtual void vfn_0x54_0074D010(); virtual void vfn_0x58_0074D010(); virtual void vfn_0x5C_0074D010();
	virtual void GetBounds(SC4Rect_0074D010<int32_t> *bounds);             // +0x60
};
class cISC4RegionalCity_0074D010
{
public:
	SLOTS4_0074D010(slot0) virtual void vfn_0x10_0074D010();
	virtual void GetPosition(int32_t *x, int32_t *z);             // +0x14
	virtual void vfn_0x18_0074D010();
	virtual void GetCitySize(int32_t *x, int32_t *z);                 // +0x1C
};
class cISC4App_0074D010
{
public:
	SLOTS16_0074D010(slotA) SLOTS16_0074D010(slotB) virtual void vfn_0x80_0074D010(); virtual void vfn_0x84_0074D010(); virtual void vfn_0x88_0074D010();
	virtual cISC4RegionalCityMap_0074D010 *GetRegion();                    // +0x8C
	virtual cISC4RegionalCity_0074D010 *GetRegionalCity();                 // +0x90
};
extern cISC4App_0074D010 *DAT_00b43c94_0074D010;

void GetCityVertexRect_0074D010(cISC4RegionalCity_0074D010 *city, SC4Rect_0074D010<int32_t> *vertices);   // 0x007420F0

extern float kDefaultHeightFactor_00B0D5E8_0074D010;
extern float kMaxHeightDifference_00B0D680_0074D010;
extern const int32_t kEdgeStepX_00AB3EE0_0074D010[4];
extern const int32_t kEdgeStepZ_00AB3ED0_0074D010[4];

struct sTerrainVertex_0074D010                    // 0x24 bytes
{
	float height;
	char pad_0x04[0x20];
};
typedef std::map<int32_t, float> tVertexHeights_0074D010;

class cSTETerrain_0074D010
{
public:
	void GetNeighborEdgeHeights(tVertexHeights_0074D010 &heights, bool useDefault);

private:
	void ComputeMaxHeightsForEdgeVertices_0074D010(int32_t side, const SC4Rect_0074D010<int32_t> &vertexRect, cISC4RegionalCity_0074D010 *city, tVertexHeights_0074D010 &heights);   // 0x0074BE80
	void SetDefaultEdgeHeights_0074D010(int32_t side, int32_t cityX, int32_t cityZ, int32_t x, int32_t z, float height, tVertexHeights_0074D010 &heights);   // 0x0074B000

	char pad_0x00[0x6C];
	sTerrainVertex_0074D010 *mVertices;           // +0x6C
};

#pragma code_seg(".text$0074D010")
// Collects the heights the neighbour cities want at the edges of this city, then drops the vertices that have them already.
void cSTETerrain_0074D010::GetNeighborEdgeHeights(tVertexHeights_0074D010 &heights, bool useDefault)
{
	std::set<cISC4RegionalCity_0074D010 *> visited;
	cISC4RegionalCityMap_0074D010 *region = DAT_00b43c94_0074D010->GetRegion();
	if (!region)
		return;
	SC4Rect_0074D010<int32_t> regionBounds;
	region->GetBounds(&regionBounds);
	cISC4RegionalCity_0074D010 *city = DAT_00b43c94_0074D010->GetRegionalCity();
	SC4Rect_0074D010<int32_t> vertexRect;
	GetCityVertexRect_0074D010(city, &vertexRect);
	int32_t cityX, cityZ, sizeX, sizeZ;
	city->GetPosition(&cityX, &cityZ);
	city->GetCitySize(&sizeX, &sizeZ);
	float height = region->GetHeight();                           // own value on the x87 stack, dropped after the product
	float defaultHeight = kDefaultHeightFactor_00B0D5E8_0074D010 * height;
	for (int32_t side = 0; side < 4; side++)
	{
		int32_t x, z, count;
		if (side != 0 && side != 2)
		{
			count = sizeX;
			x = cityX;
			if (side == 1)
				z = cityZ - 1;
			else
				z = cityZ + sizeZ;
		}
		else
		{
			count = sizeZ;
			z = cityZ;
			if (side == 0)
				x = cityX - 1;
			else
				x = cityX + sizeX;
		}
		if (regionBounds.Contains(x, z))
		{
			for (int32_t i = 0; i < count; i++)
			{
				cISC4RegionalCity_0074D010 **neighbor = region->GetCity(x, z);
				if (neighbor && *neighbor)
				{
					cISC4RegionalCity_0074D010 *neighborCity = *neighbor;
					std::set<cISC4RegionalCity_0074D010 *>::iterator it = visited.lower_bound(neighborCity);
					if (it == visited.end() || neighborCity < *it)
					{
						visited.insert(neighborCity);
						ComputeMaxHeightsForEdgeVertices_0074D010(side, vertexRect, neighborCity, heights);
					}
				}
				else if (useDefault)
					SetDefaultEdgeHeights_0074D010(side, cityX, cityZ, x, z, defaultHeight, heights);
				x += kEdgeStepX_00AB3EE0_0074D010[side];
				z += kEdgeStepZ_00AB3ED0_0074D010[side];
			}
		}
	}
	std::vector<uint32_t> closeVertices;
	std::vector<uint32_t> equalVertices;
	// the end is read once and kept
	for (tVertexHeights_0074D010::iterator it = heights.begin(), last = heights.end(); it != last; ++it)
	{
		int32_t vertex = it->first;
		if (mVertices[vertex].height == it->second)
		{
			equalVertices.push_back(vertex);
			closeVertices.push_back(vertex);
		}
		else if (fabs(mVertices[vertex].height - it->second) <= kMaxHeightDifference_00B0D680_0074D010)
			closeVertices.push_back(vertex);
	}
	if (closeVertices.size() == heights.size())
		heights.clear();
	else
	{
		for (std::vector<uint32_t>::iterator it = equalVertices.begin(); it != equalVertices.end(); ++it)
			heights.erase(heights.lower_bound(*it), heights.upper_bound(*it));
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
