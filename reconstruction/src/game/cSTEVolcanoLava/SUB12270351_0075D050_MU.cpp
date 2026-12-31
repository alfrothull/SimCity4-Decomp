// cSTEVolcanoLava_0075D050: draws the visible lava rows through the vertex buffer. Members as in the constructor 0075E820.
#include "SC4DrawContext.h"

struct tSurfacePoint_0075D050                 // 0x20 bytes
{
	float x, y, z;
	unsigned char color[4];
	float u0, v0, u1, v1;
};

struct cCellRect_0075D050
{
	int left, top, right, bottom;
};

class cSTEVertBufExtn_0075D050
{
public:
	void SetIndices(unsigned short *indices, bool oneBlockPerRow);   // 0x0075CAB0
	bool Lock();                                                     // 0x0075C9F0
	void Flush();                                                    // 0x0075CAD0
	void DrawSpan(int row, int first, int last);                     // 0x0075CB50
};

extern tSurfacePoint_0075D050 *DAT_00b4c8b4_0075D050;    // source vertices of the vertex buffer
extern unsigned short DAT_00b4c8d0_0075D050[];  // indices of one row

class cSTEVolcanoLava_0075D050
{
public:
	void DrawSurface(SC4DrawContext *context, cSTEVertBufExtn_0075D050 *vertexBuffer);

private:
	// Inline test of a vertex and the one in the next row. Written directly into the loop's `if`, the same condition puts the
	// "not visible" arm first and drops the running x + 1 that the binary keeps in a stack slot (rel 0.752).
	bool IsCellVisible_0075D050(int vertex) const
	{
		return mSurfacePoints[vertex].color[3] > 0 || mSurfacePoints[vertex + mVertexCountX].color[3] > 0;
	}
	unsigned char pad_0x00[0x20];
	int mCellCountX, mCellCountZ;      // +0x20
	unsigned char pad_0x28[0x10];
	int mVertexCountX;                 // +0x38
	unsigned char pad_0x3c[8];
	tSurfacePoint_0075D050 *mSurfacePoints;     // +0x44
	unsigned char pad_0x48[0x24];
	cCellRect_0075D050 mBounds;                 // +0x6c
	cCellRect_0075D050 mVisibleRect;            // +0x7c
};

#pragma code_seg(".text$0075D050")
void cSTEVolcanoLava_0075D050::DrawSurface(SC4DrawContext *context, cSTEVertBufExtn_0075D050 *vertexBuffer)
{
	DAT_00b4c8b4_0075D050 = mSurfacePoints;
	vertexBuffer->SetIndices(DAT_00b4c8d0_0075D050, false);
	vertexBuffer->Lock();
	for (int z = mVisibleRect.top; z < mVisibleRect.bottom; ++z)
	{
		int first = -1;
		int x = mVisibleRect.left;
		int vertex = z * mVertexCountX + x;
		for (; x <= mVisibleRect.right; ++x, ++vertex)
		{
			if (IsCellVisible_0075D050(vertex))
			{
				if (first < 0)
				{
					first = x - 1;
					if (first < 0)
						first = 0;
				}
			}
			else if (first >= 0)
			{
				int last = x + 1;
				if (last > mCellCountX)
					last = mCellCountX;
				if (last > first)
					vertexBuffer->DrawSpan(z, first, last);
				first = -1;
			}
		}
		if (first >= 0)
		{
			if (x > mBounds.right)
				x = mBounds.right;
			if (x > first)
				vertexBuffer->DrawSpan(z, first, x);
		}
	}
	vertexBuffer->Flush();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
