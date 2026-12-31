// flags: o2
#include "cISTETerrain.h"
extern cISTETerrain *DAT_00b43cf4_0061FE60;
extern int DAT_00aa82ac_0061FE60[];    // x offset of each cell corner (0 0 1 1)
extern int DAT_00aa82bc_0061FE60[];    // z offset of each cell corner (0 1 1 0)
extern int DAT_00aa82d0[][4]; // the four corners, starting at corner 0 or 1

struct sCell_0061FE60 { int x, z; };
struct sTileVertex_0061FE60 { float x, y, z; unsigned int color; float u, v; };
struct sTileQuad_0061FE60
{
	sTileVertex_0061FE60 vertices[4];
	unsigned char corners[4]; // +0x60
	float heightOffset;       // +0x64
};

enum { kRotateTexture = 1, kFlipTexture = 2 };

class cSC4NetworkPreview_0061FE60
{
public:
	void SetVertexHeights_0061FE60(sTileQuad_0061FE60 *quad, const sCell_0061FE60 &cell, float *minHeights, bool ignoreTerrain); // 0x61FBF0
	void SetVertexPositions(sTileQuad_0061FE60 *quad, const sCell_0061FE60 &cell, unsigned int color, float *minHeights,
		unsigned int flags, bool mirror, float heightOffset, bool ignoreTerrain);
};

#pragma code_seg(".text$0061FE60")
void cSC4NetworkPreview_0061FE60::SetVertexPositions(sTileQuad_0061FE60 *quad, const sCell_0061FE60 &cell, unsigned int color, float *minHeights,
	unsigned int flags, bool mirror, float heightOffset, bool ignoreTerrain)
{
	const int *corners = DAT_00aa82d0[DAT_00b43cf4_0061FE60->IsTriangulationFlipped(cell.x, cell.z)];
	for (int i = 0; i < 4; i++)
	{
		int corner = corners[i];
		sTileVertex_0061FE60 &vertex = quad->vertices[i];
		int x = DAT_00aa82ac_0061FE60[corner] + cell.x;
		int z = DAT_00aa82bc_0061FE60[corner] + cell.z;
		quad->corners[i] = corner;
		vertex.x = (float)(x * 16);
		vertex.z = (float)(z * 16);
		vertex.color = color;
		int u = DAT_00aa82ac_0061FE60[corner];
		int v = DAT_00aa82bc_0061FE60[corner];
		if (mirror)
			u ^= 1;
		if (flags & kRotateTexture)
		{
			int oldU = u;
			u = v;
			v = oldU ^ 1;
		}
		if (flags & kFlipTexture)
		{
			u ^= 1;
			v ^= 1;
		}
		vertex.u = (float)u;
		vertex.v = (float)v;
	}
	quad->heightOffset = heightOffset;
	SetVertexHeights_0061FE60(quad, cell, minHeights, ignoreTerrain);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
