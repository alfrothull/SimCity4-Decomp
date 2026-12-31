#include "cS3DVector3.h"
#include "cISTETerrain.h"
class cSC4PowerLineTool_0064EFE0
{
public:
	void ComputePolePosition(int x, int z, cS3DVector3 &position);

	char pad_0x00[0x44];
	cISTETerrain *terrain;                                       // +0x44
};

#pragma code_seg(".text$0064EFE0")
void cSC4PowerLineTool_0064EFE0::ComputePolePosition(int x, int z, cS3DVector3 &position)
{
	float cellSize = terrain->CellWidth();
	float highest = -3.4028235e38f;
	position.x = (x + 0.5f) * cellSize;
	position.z = (z + 0.5f) * cellSize;
	if (terrain->CellHasWater(x, z))
	{
		position.y = terrain->GetWaterLevel(position.x, position.z) + 0.5f;
		return;
	}
	float altitudes[4];
	terrain->GetCellCornerAltitudes(x, z, altitudes);
	for (int i = 0; i < 4; ++i)
	{
		if (altitudes[i] > highest)
			highest = altitudes[i];
	}
	position.y = highest + 0.5f;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
