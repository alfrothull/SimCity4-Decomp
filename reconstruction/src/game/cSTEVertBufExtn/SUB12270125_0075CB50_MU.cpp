// cSTEVertBufExtn_0075CB50::DrawSpan (0075CB50): copies two rows of vertices into the locked vertex buffer and collects the indices of the cells between them.
#include <vector>

struct tSurfacePoint_0075CB50                          // 0x20 bytes
{
	float x, y, z;
	unsigned char color[4];
	float u0, v0, u1, v1;
};

class cIGZVertexBuffer_0075CB50
{
public:
	virtual void vfn_0x00_0075CB50();
	virtual void vfn_0x04_0075CB50();
	virtual void vfn_0x08_0075CB50();
	virtual void vfn_0x0c_0075CB50();
	virtual void vfn_0x10_0075CB50();
	virtual void vfn_0x14_0075CB50();
	virtual tSurfacePoint_0075CB50 *Lock(int buffer, unsigned int vertexCount);
	virtual void vfn_0x1c_0075CB50();
	virtual void Unlock(int buffer);
	virtual void vfn_0x24_0075CB50();
	virtual void vfn_0x28_0075CB50();
	virtual void vfn_0x2c();
};

extern int DAT_00b4c884_0075CB50;                      // indices per row in the index table
extern int DAT_00b4c888_0075CB50;                      // vertices per row
extern int DAT_00b4c890_0075CB50;                      // highest index that belongs to the upper vertex row
extern bool DAT_00b4c894_0075CB50;                     // the index table has one block per row
extern unsigned short *DAT_00b4c898_0075CB50;          // index table
extern int DAT_00b4c89c_0075CB50;                      // indices collected
extern unsigned int DAT_00b4c8a0_0075CB50;             // vertices written
extern unsigned int DAT_00b4c8a4_0075CB50;             // vertices that fit into the buffer
extern int DAT_00b4c8a8_0075CB50;                      // vertex buffer
extern tSurfacePoint_0075CB50 *DAT_00b4c8ac_0075CB50;           // locked vertices
extern cIGZVertexBuffer_0075CB50 *DAT_00b4c8b0_0075CB50;
extern std::vector<unsigned short> DAT_00b4c8bc_0075CB50;   // indices collected

class cSTEVertBufExtn_0075CB50
{
public:
	void Flush();                                      // 0x0075CAD0
	void CopyVertices_0075CB50(int row, int first, int count);  // 0x0075CA30
	void DrawSpan(int row, int first, int last);
};

#pragma code_seg(".text$0075CB50")
void cSTEVertBufExtn_0075CB50::DrawSpan(int row, int first, int last)
{
	const int cellCount = last - first;
	const int vertexCount = cellCount + 1;       // the binary computes it on its own at each use: lea eax,[ebx+1]; lea edx,[ecx+eax*2]
	if (DAT_00b4c8a0_0075CB50 + vertexCount * 2 > DAT_00b4c8a4_0075CB50)
	{
		Flush();
		DAT_00b4c8ac_0075CB50 = DAT_00b4c8b0_0075CB50->Lock(DAT_00b4c8a8_0075CB50, DAT_00b4c8a4_0075CB50);
	}
	if (DAT_00b4c8ac_0075CB50)
	{
		int upperVertex, lowerVertex;
		__try
		{
			upperVertex = DAT_00b4c8a0_0075CB50;
			CopyVertices_0075CB50(row, first, vertexCount);
			lowerVertex = DAT_00b4c8a0_0075CB50;
			CopyVertices_0075CB50(row + 1, first, vertexCount);
		}
		__except (1)
		{
			DAT_00b4c8b0_0075CB50->Unlock(DAT_00b4c8a8_0075CB50);
			DAT_00b4c8ac_0075CB50 = 0;
			DAT_00b4c8b0_0075CB50->vfn_0x2c();
			DAT_00b4c8a0_0075CB50 = 0;
			DAT_00b4c89c_0075CB50 = 0;
			return;
		}
		const int indexCount = cellCount * 6;
		const int newIndexCount = DAT_00b4c89c_0075CB50 + indexCount;
		if (DAT_00b4c8bc_0075CB50.size() < newIndexCount)
			DAT_00b4c8bc_0075CB50.resize(newIndexCount + 16);
		const int upperOffset = upperVertex - first;
		const int lowerOffset = lowerVertex - DAT_00b4c888_0075CB50 - first;
		const unsigned short *source = DAT_00b4c898_0075CB50 + first * 6;
		if (DAT_00b4c894_0075CB50)
			source += row * DAT_00b4c884_0075CB50;
		const unsigned short *sourceEnd = source + indexCount;
		unsigned short *target = &DAT_00b4c8bc_0075CB50[DAT_00b4c89c_0075CB50];
		for (; source < sourceEnd; ++source)
		{
			if (*source > DAT_00b4c890_0075CB50)
				*target++ = *source + lowerOffset;
			else
				*target++ = *source + upperOffset;
		}
		DAT_00b4c89c_0075CB50 = newIndexCount;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
