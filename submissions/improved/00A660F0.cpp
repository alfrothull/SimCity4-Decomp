// cGZDrawContextRenderToHardware::DrawTriangles (Mac name): fills the vertex buffer from a list of points and draws it,
// plain or textured with the blit source. Other names inferred.
#include <math.h>
#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

struct cRZRect
{
	int left, top, right, bottom;
	cRZRect() {}
	int Width() const { return right - left; }
	int Height() const { return bottom - top; }
	bool Intersect(const cRZRect &a, const cRZRect &b);   // 0x0079DD60
};

struct cPoint
{
	float x, y;
};

struct cRTHVertex
{
	float x, y, z;
	unsigned int color;
	float u, v;
};

// the game's vector: resize takes the fill value by reference
class cVertexVector : public std::vector<cRTHVertex>
{
public:
	void resize(unsigned int count, const cRTHVertex &fill);   // 0x005E1B30
};

class cIGZBuffer : public cIGZUnknown
{
public:
	virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual cRZRect GetRect();   // +0x2c
};

class cGZDrawContextRenderToHardware
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void SetClipRect(const cRZRect &rect);   // +0x18
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
	virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
	virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
	virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
	virtual void vfn_0x7c();
	virtual void DrawVertices(cRTHVertex *vertices, int count);   // +0x80

	int DrawTriangles(const cPoint *points, int count);
	unsigned int GetGradientColor(int x, int y);                        // 0x00A64340
	void DrawTriangleBlt(float originX, float originY, const cRZRect &area);   // 0x00A64A80

	char pad_0x04[0x14 - 0x04];
	cRZRect clip;                   // +0x14
	cRZAutoRefCount<cIGZBuffer> source;   // +0x24
	float x, y;                     // +0x28
	float scaleX, scaleY;           // +0x30
	char pad_0x38[0x40 - 0x38];
	cRZRect tile;                   // +0x40
	bool tiled;                     // +0x50
	char pad_0x51[0x84 - 0x51];
	bool gradient;                  // +0x84
	cVertexVector vertices;   // +0x88
	char pad_0x94[0xac - 0x94];
	unsigned int color;             // +0xac
};
typedef char CheckColorOffset[offsetof(cGZDrawContextRenderToHardware, color) == 0xac ? 1 : -1];

inline float RoundEdge(float value) { return (float)ceil(value - 0.5f); }
// The original converts with a bare fld/fistp (to the nearest, ties to even), which plain C++ does not produce here;
// this version rounds exact ties (odd multiples of 1/512 before scaling) away from zero.
inline int RoundNearest(float value) { return (int)(value < 0.0f ? value - 0.5f : value + 0.5f); }

#pragma code_seg(".text$00A660F0")
int cGZDrawContextRenderToHardware::DrawTriangles(const cPoint *points, int count)
{
	vertices.resize(count, cRTHVertex());
	cRTHVertex *vertex = vertices.begin();
	unsigned int fill = source ? 0xffffffff : color;
	for (int i = 0; i < count; ++i, ++points)
	{
		vertex[i].x = points->x;
		vertex[i].y = points->y;
		vertex[i].z = 0.5f;
		vertex[i].u = 0.0f;
		vertex[i].v = 0.0f;
		if (gradient)
		{
			vertex[i].color = GetGradientColor(RoundNearest(points->x * 256.0), RoundNearest(points->y * 256.0));
		}
		else
			vertex[i].color = fill;
	}
	if (!source)
	{
		DrawVertices(vertices.begin(), vertices.size());
		return 0;
	}

	source->GetRect();
	cRZRect savedClip = clip;
	float minX = vertex[0].x;
	float maxX = minX;
	float minY = vertex[0].y;
	float maxY = minY;
	for (int j = 1; j < count; ++j)
	{
		float px = vertex[j].x;
		float py = vertex[j].y;
		if (px < minX)
			minX = px;
		else if (px > maxX)
			maxX = px;
		if (py < minY)
			minY = py;
		else if (py > maxY)
			maxY = py;
	}

	// pixels whose centre is inside
	float right = RoundEdge(maxX);
	float top = RoundEdge(minY);
	float left = RoundEdge(minX);
	cRZRect bounds;
	bounds.left = (int)left;
	bounds.top = (int)top;
	bounds.right = (int)right;
	bounds.bottom = (int)RoundEdge(maxY);
	bounds.Intersect(bounds, clip);

	// the visible part in source pixels
	cRZRect area;
	float perX = 1.0f / scaleX;
	area.left = (int)((bounds.left - x) * perX);
	float perY = 1.0f / scaleY;
	area.top = (int)((bounds.top - y) * perY);
	area.right = (int)((bounds.right - x) * perX);
	area.bottom = (int)((bounds.bottom - y) * perY);
	if (tiled)
	{
		const cRZRect &pattern = tile;
		float tileWidth = (float)pattern.Width();
		float stepX = tileWidth * scaleX;
		float tileHeight = (float)pattern.Height();
		float stepY = tileHeight * scaleY;
		float perWidth = 1.0f / tileWidth;
		float perHeight = 1.0f / tileHeight;
		int firstColumn = (int)floor(area.left * perWidth);
		int firstRow = (int)floor(area.top * perHeight);
		int endColumn = (int)ceil(area.right * perWidth);
		int endRow = (int)ceil(area.bottom * perHeight);
		for (int row = firstRow; row < endRow; ++row)
			for (int column = firstColumn; column < endColumn; ++column)
				DrawTriangleBlt(column * stepX + x, row * stepY + y, pattern);
	}
	else
		DrawTriangleBlt(x, y, area);
	SetClipRect(savedClip);
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00A660F0
