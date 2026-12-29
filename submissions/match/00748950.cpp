#include <math.h>
#pragma intrinsic(sqrt)
#include <vector>
#include <list>
#include <hash_map>

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct cCellRect
{
	int left, top, right, bottom;
	bool operator==(const cCellRect &o) const { return left == o.left && top == o.top && right == o.right && bottom == o.bottom; }
	// 0x0048ED90; the body has to be visible, so that the compiler knows that the rect locals do not escape
	__declspec(noinline) bool Intersect(const cCellRect &a, const cCellRect &b)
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
};

struct cSC4ResponseCurve
{
	std::vector<float> points;
	int field_0xc;
	float GetOutputValue(float value);             // 0x005F4250
};

struct tBrushSet
{
	float strength;
	cSC4ResponseCurve falloff[5];            // +0x04, one per brush size
	int radii[5];                            // +0x54
};
typedef std::hash_map<uint32_t, tBrushSet> BrushMap;
extern BrushMap gTerrainBrushes;             // 0x00B4BCDC
extern uint32_t gAshLifetime;                // 0x00B0D624

struct tAshZone
{
	cCellRect cells;
	uint32_t age;                            // +0x10
	uint32_t timer;                          // +0x14
};

struct cSTETerrainVertex                 // 0x24 bytes, as in 00743B60
{
	float altitude;
	char pad_0x04[0x1e];
	uint16_t flags;                          // +0x22
};

class cSTETerrain
{
public:
	// 0x00741E30; body visible for the same reason as cCellRect::Intersect
	__declspec(noinline) void PadRectangle(cCellRect &rect, int margin)
	{
		rect.top -= margin;
		rect.left -= margin;
		rect.right += margin;
		rect.bottom += margin;
		if (rect.top < 0)
			rect.top = 0;
		if (rect.left < 0)
			rect.left = 0;
		if (rect.right > (int)cellCountX)
			rect.right = cellCountX;
		if (rect.bottom > (int)cellCountZ)
			rect.bottom = cellCountZ;
	}
	void AddLandTypeAtVertex(uint32_t index, uint16_t brush, float strength);   // 0x007405E0
	void SprayVolcanicAsh(const cCellRect &area);

	char pad_0x00[0x28];
	uint32_t cellCountX, cellCountZ;         // +0x28
	char pad_0x30[8];
	int vertexCountX;                        // +0x38
	char pad_0x3c[0x6c - 0x3c];
	std::vector<cSTETerrainVertex> vertices;         // +0x6c
	char pad_0x78[0xbc - 0x78];
	int brushSize;                           // +0xbc
	char pad_0xc0[0x1b0 - 0xc0];
	std::list<tAshZone> ashZones;            // +0x1b0
};

#pragma code_seg(".text$00748950")
// Spreads ash around the vertices that carry the ash flag, for every ash zone that touches the area.
void cSTETerrain::SprayVolcanicAsh(const cCellRect &area)
{
	if (ashZones.empty())
		return;
	BrushMap::iterator brush = gTerrainBrushes.find(0xe0);
	if (brush == gTerrainBrushes.end())
		return;
	for (std::list<tAshZone>::iterator it = ashZones.begin(), last = ashZones.end(); it != last; ++it)
	{
		tAshZone &zone = *it;
		cCellRect cellRect = area;
		PadRectangle(cellRect, brush->second.radii[brushSize]);
		if (cellRect.Intersect(cellRect, zone.cells))
		{
			if (cellRect == zone.cells)
				zone.timer = 0;
			double ageShare = (float)zone.age / (float)gAshLifetime;
			float strength = (1.0f - (float)ageShare) * brush->second.strength;
			for (int z = cellRect.top; z <= cellRect.bottom; ++z)
			{
				int cell = vertexCountX * z + cellRect.left;
				for (int x = cellRect.left; x <= cellRect.right; ++x, ++cell)
				{
					if (vertices[cell].flags & 0x400)
					{
						int radius = brush->second.radii[brushSize];
						cCellRect brushRect;
						brushRect.left = x - radius;
						if (brushRect.left < 0)
							brushRect.left = 0;
						brushRect.right = radius + x;
						if ((uint32_t)brushRect.right > cellCountX)
							brushRect.right = cellCountX;
						brushRect.top = z - radius;
						if (brushRect.top < 0)
							brushRect.top = 0;
						brushRect.bottom = radius + z;
						if ((uint32_t)brushRect.bottom > cellCountZ)
							brushRect.bottom = cellCountZ;
						if (brushRect.Intersect(brushRect, area))
						{
							for (int brushZ = brushRect.top; brushZ <= brushRect.bottom; ++brushZ)
							{
								int vertex = vertexCountX * brushZ + brushRect.left;
								for (int brushX = brushRect.left; brushX <= brushRect.right; ++brushX, ++vertex)
								{
									float dx = (float)(brushX - x);
									int dz = brushZ - z;
									float amount = brush->second.falloff[brushSize].GetOutputValue((float)sqrt(dx * dx + (float)(dz * dz)) * 16.0f) * strength;
									if (amount > 0.0f)
										AddLandTypeAtVertex(vertex, 0xe0, amount);
								}
							}
						}
					}
				}
			}
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
