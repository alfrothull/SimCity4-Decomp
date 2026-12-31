#include <vector>
#include "cS3DVector3.h"

struct sPrimitive_008014D0
{
	int start, count;
};

struct sVertexBuffer_008014D0
{
	char pad_0x00[6];
	unsigned short count;
};

struct sIndexBuffer_008014D0
{
	int field_0x00;
	std::vector<sPrimitive_008014D0> primitives;   // +0x04
};

class cMeshBuilder_008014D0
{
public:
	void Begin(int primitiveType);                         // 0x00801200
	cMeshBuilder_008014D0 &AddVertex(const cS3DVector3 &corner);   // 0x00801380

	sVertexBuffer_008014D0 *vertices;
	int field_0x04;
	sIndexBuffer_008014D0 *indices;
	int fields_0x0c[3];
	cS3DVector3 normal;   // +0x18
};

#pragma code_seg(".text$008014D0")
// Adds the six sides of a box given by its eight corners.
void AddBox_008014D0(cMeshBuilder_008014D0 &builder, const cS3DVector3 *corners)
{
	builder.Begin(6);
	builder.normal.Set(0, 0, -1.0f);
	builder.AddVertex(corners[2]).AddVertex(corners[3]).AddVertex(corners[1]).AddVertex(corners[0]);
	builder.normal.Set(0, 0, 1.0f);
	builder.AddVertex(corners[4]).AddVertex(corners[5]).AddVertex(corners[7]).AddVertex(corners[6]);
	builder.normal.Set(0, -1.0f, 0);
	builder.AddVertex(corners[0]).AddVertex(corners[1]).AddVertex(corners[5]).AddVertex(corners[4]);
	builder.normal.Set(1.0f, 0, 0);
	builder.AddVertex(corners[1]).AddVertex(corners[3]).AddVertex(corners[7]).AddVertex(corners[5]);
	builder.normal.Set(0, 1.0f, 0);
	builder.AddVertex(corners[3]).AddVertex(corners[2]).AddVertex(corners[6]).AddVertex(corners[7]);
	builder.normal.Set(-1.0f, 0, 0);
	builder.AddVertex(corners[2]).AddVertex(corners[0]).AddVertex(corners[4]).AddVertex(corners[6]);
	if (!builder.indices->primitives.empty())
		builder.indices->primitives.back().count = builder.vertices->count - builder.indices->primitives.back().start;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
