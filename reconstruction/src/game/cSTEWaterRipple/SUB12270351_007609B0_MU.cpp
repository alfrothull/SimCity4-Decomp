#include <vector>
#include <algorithm>
#include "gzcom.h"
#include "cS3DVector3.h"
#include "cISTETerrain.h"

inline int FloorToInt_007609B0(float value)
{
	// adding 1.5 * 2^23 leaves the rounded integer in the low bits of the float
	float rounded = value - 0.5f + 12582912.0f;
	int result = *reinterpret_cast<int *>(&rounded) - 0x4b400000;
	int next = result + 1;
	if (value == (float)next)
		result = next;
	return result;
}
inline int CeilToInt_007609B0(float value)
{
	float rounded = value + 0.5f;
	rounded += 12582912.0f;
	int result = *reinterpret_cast<int *>(&rounded) - 0x4b400000;
	int previous = result - 1;
	if (value == (float)previous)
		result = previous;
	return result;
}

// a rect of cells
struct cCellRect_007609B0
{
	void Union(const cCellRect_007609B0 &other)
	{
		left = left < other.left ? left : other.left;
		top = top < other.top ? top : other.top;
		right = right > other.right ? right : other.right;
		bottom = bottom > other.bottom ? bottom : other.bottom;
	}
	int left, top, right, bottom;
};
struct cFloatRect_007609B0
{
	float left, top, right, bottom;
};
struct cVertex_007609B0
{
	cS3DVector3 position;
	char pad_0x0c[0x18 - 0x0c];
};
// a mesh over the terrain, with one cell rect for every 20 vertices
struct cTerrainMesh_007609B0
{
	std::vector<cVertex_007609B0> vertices;     // 0x00
	char pad_0x0c[0x18 - 0x0c];
	cCellRect_007609B0 cells;                   // 0x18
	std::vector<cCellRect_007609B0> chunkCells; // 0x28
	cS3DVector3 minCorner;             // 0x34
	cS3DVector3 maxCorner;             // 0x40
};
extern cCellRect_007609B0 DAT_00b0d7ec_007609B0;   // the empty rect, start of a union
static float DAT_00b0d7cc = 0.0625f;   // cells per metre; file-static: only this function refers to it in the binary

class cSC4TerrainMeshOwner_007609B0
{
public:
	void UpdateBounds(cTerrainMesh_007609B0 &mesh);

	char pad_0x00[0x14];
	cISTETerrain *terrain;   // 0x14
};
#pragma code_seg(".text$007609B0")
// computes the cells under each run of 20 vertices, the cells under the whole mesh and its box
void cSC4TerrainMeshOwner_007609B0::UpdateBounds(cTerrainMesh_007609B0 &mesh)
{
	mesh.cells = DAT_00b0d7ec_007609B0;
	mesh.chunkCells.clear();
	int count = mesh.vertices.size();
	int chunkCount = count / 20;
	if (count % 20)
		chunkCount++;
	mesh.chunkCells.resize(chunkCount);
	int i = 0;
	for (int chunk = 0; chunk < chunkCount; chunk++)
	{
		int end = i + 20;
		if (end > count)
			end = count;
		const cS3DVector3 &first = mesh.vertices[i].position;
		cFloatRect_007609B0 box;
		box.left = box.right = first.x;
		box.top = box.bottom = first.z;
		for (i++; i < end; i++)
		{
			const cS3DVector3 &position = mesh.vertices[i].position;
			if (position.x < box.left)
				box.left = position.x;
			else if (position.x > box.right)
				box.right = position.x;
			if (position.z < box.top)
				box.top = position.z;
			else if (position.z > box.bottom)
				box.bottom = position.z;
		}
		cCellRect_007609B0 &cells = mesh.chunkCells[chunk];
		cells.left = FloorToInt_007609B0(DAT_00b0d7cc * box.left);
		cells.right = CeilToInt_007609B0(DAT_00b0d7cc * box.right);
		cells.top = FloorToInt_007609B0(DAT_00b0d7cc * box.top);
		cells.bottom = CeilToInt_007609B0(DAT_00b0d7cc * box.bottom);
		mesh.cells.Union(cells);
	}
	mesh.minCorner.x = (float)mesh.cells.left * 16.0f;
	mesh.maxCorner.x = (float)mesh.cells.right * 16.0f;
	mesh.minCorner.z = (float)mesh.cells.top * 16.0f;
	mesh.maxCorner.z = (float)mesh.cells.bottom * 16.0f;
	mesh.maxCorner.y = mesh.minCorner.y = terrain->GetSeaLevel();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
