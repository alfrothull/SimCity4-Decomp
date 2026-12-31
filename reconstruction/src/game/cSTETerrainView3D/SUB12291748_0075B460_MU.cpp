#include <vector>
#include <list>
#include <set>
#include "SC4DrawContext.h"

struct cSpan_0075B460
{
	int first, last;
	cSpan_0075B460(int first_, int last_) : first(first_), last(last_) {}
};
typedef std::list<cSpan_0075B460> tSpanList_0075B460;
struct cTextureSpans_0075B460                                    // the cells of one terrain row that use a texture
{
	unsigned long texture;
	tSpanList_0075B460 spans;
};
struct cRowSpans_0075B460                                        // the visible cells of one row for the current texture
{
	int row;
	tSpanList_0075B460 spans;
};
typedef std::vector<cRowSpans_0075B460> tRowSpansVector_0075B460;
typedef std::vector<unsigned int> tRowVector_0075B460;
typedef std::set<unsigned long> tTextureSet_0075B460;

struct cTextureWeight_0075B460
{
	unsigned short texture;
	unsigned char alpha;
	char pad_0x03;
};
struct cTextureWeights_0075B460
{
	cTextureWeight_0075B460 weights[3];
	unsigned char GetAlpha(unsigned long texture) const
	{
		for (int i = 0; i < 3; ++i)
		{
			if (weights[i].texture == texture)
				return weights[i].alpha;
			if (weights[i].texture == 0)
				return 0;
		}
		return 0;
	}
};
struct cTerrainVertex_0075B460                                   // 0x24 bytes
{
	char pad_0x00[0x16];
	cTextureWeights_0075B460 textures;                           // +0x16
	char pad_0x22[2];
};
struct cSurfaceVertex_0075B460                                   // 0x20 bytes
{
	char pad_0x00[0xf];
	unsigned char alpha;                                // +0x0f
	char pad_0x10[0x10];
};
struct cSTETerrain_0075B460
{
	char pad_0x00[0x6c];
	cTerrainVertex_0075B460 *vertices;                           // +0x6c
};
extern int gTextureDetail_0075B460;                              // 0xB4C70C
extern int ***gTexturesByDetail_0075B460[];                    // 0xB4C670
extern int gVertexCountX_0075B460;                               // 0xB4C74C
extern cSurfaceVertex_0075B460 *gSurfaceVertices_0075B460;                // 0xB4C758
extern int gRowIndexCount_0075B460;                              // 0xB4C700
extern unsigned short *gRowIndices_0075B460;                     // 0xB4C6F4
extern int *gVisibleRowStart_0075B460;                           // 0xB4C6D8
extern int *gVisibleRowEnd_0075B460;                             // 0xB4C6D4
extern std::list<cTextureSpans_0075B460> *gTextureSpansOfRow_0075B460;    // 0xB4C7E0

class cSTETerrainView3D_0075B460
{
public:
	void DrawTerrainSurfaceRows(SC4DrawContext *context, const tRowVector_0075B460 &rows);
private:
	// Bodies of 0x75B010 and 0x75B1D0 (same behaviour as the integrated ones, not byte-exact here). The caller must see them: it keeps rowSpans.begin() in a register across the calls
	// although the vector is passed by reference.
	bool AddVisibleSpans(int row, const cTextureSpans_0075B460 &source, tRowSpansVector_0075B460 &rowSpans)
	{
		cRowSpans_0075B460 *target = 0;
		for (tSpanList_0075B460::const_iterator span = source.spans.begin(), end = source.spans.end(); span != end; ++span)
		{
			int first = span->first;
			if (first <= gVisibleRowStart_0075B460[row])
				first = gVisibleRowStart_0075B460[row];
			int last = span->last;
			if (last >= gVisibleRowEnd_0075B460[row] - 1)
				last = gVisibleRowEnd_0075B460[row] - 1;
			if (first <= last)
			{
				if (!target)
				{
					rowSpans.push_back(cRowSpans_0075B460());
					target = &rowSpans.back();
					target->row = row;
				}
				target->spans.push_back(cSpan_0075B460(first, last));
			}
		}
		return target != 0;
	}
	void FindNextTexture(const tRowVector_0075B460 &rows, int &index, const tTextureSet_0075B460 &drawnTextures, unsigned long &texture, tRowSpansVector_0075B460 &rowSpans)
	{
		typedef std::list<cTextureSpans_0075B460>::const_iterator tIterator_0075B460;
		rowSpans.clear();
		int count = rows.size();
		for (; index < count; ++index)
		{
			int row = rows[index];
			for (tIterator_0075B460 it = gTextureSpansOfRow_0075B460[row].begin(), end = gTextureSpansOfRow_0075B460[row].end(); it != end; ++it)
			{
				if (drawnTextures.find(it->texture) == drawnTextures.end() && AddVisibleSpans(row, *it, rowSpans))
				{
					texture = it->texture;
					for (int i = index + 1; i < count; ++i)
					{
						int otherRow = rows[i];
						for (tIterator_0075B460 other = gTextureSpansOfRow_0075B460[otherRow].begin(), otherEnd = gTextureSpansOfRow_0075B460[otherRow].end(); other != otherEnd; ++other)
						{
							if (other->texture == texture)
							{
								AddVisibleSpans(otherRow, *other, rowSpans);
								break;
							}
							if (other->texture > texture)
								break;
						}
					}
					return;
				}
			}
		}
	}
	static int GetTexture(unsigned long texture) { return (*gTexturesByDetail_0075B460[gTextureDetail_0075B460][texture & 0xffff0fff])[(texture >> 12) & 0xf]; }
	char pad_0x00[0x20];
	cSTETerrain_0075B460 *terrain;                               // +0x20
};
#pragma code_seg(".text$0075B460")
void cSTETerrainView3D_0075B460::DrawTerrainSurfaceRows(SC4DrawContext *context, const tRowVector_0075B460 &rows)
{
	tTextureSet_0075B460 drawnTextures;
	const cTerrainVertex_0075B460 *vertices = terrain->vertices;
	unsigned long texture;
	tRowSpansVector_0075B460 rowSpans;
	int index = 0;
	for (FindNextTexture(rows, index, drawnTextures, texture, rowSpans); !rowSpans.empty(); FindNextTexture(rows, index, drawnTextures, texture, rowSpans))
	{
		drawnTextures.insert(texture);
		context->SetTexture(GetTexture(texture), 0);
		for (tRowSpansVector_0075B460::iterator it = rowSpans.begin(); it != rowSpans.end(); ++it)
		{
			int rowStart = it->row * gVertexCountX_0075B460;
			context->SetVertexBuffer(0xb, gVertexCountX_0075B460 * 2, gSurfaceVertices_0075B460 + rowStart);
			context->SetIndexBuffer(gRowIndexCount_0075B460, gRowIndices_0075B460 + it->row * gRowIndexCount_0075B460);
			for (tSpanList_0075B460::iterator span = it->spans.begin(), end = it->spans.end(); span != end; ++span)
			{
				int first = span->first;
				int last = span->last;
				int upper = rowStart + first;
				int lower = gVertexCountX_0075B460 + upper;
				int lastVertex = last + rowStart;
				for (; upper <= lastVertex; ++upper, ++lower)
				{
					gSurfaceVertices_0075B460[upper].alpha = vertices[upper].textures.GetAlpha(texture);
					gSurfaceVertices_0075B460[lower].alpha = vertices[lower].textures.GetAlpha(texture);
				}
				int triangleCount = (last - first) * 2;
				if (triangleCount > 0)
					context->DrawPrimsIndexed(0, first * 6, triangleCount * 3);
			}
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
