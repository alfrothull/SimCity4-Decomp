#include "cS3DVector3.h"
#include "cISTETerrain.h"

extern "C" double __cdecl floor(double);

struct cS3DTransform_005FB360
{
	unsigned char changeCount;
	unsigned char changeFlags;
	float rotation[9]; // +0x04
	cS3DVector3 position; // +0x28
	float scale; // +0x34

	cS3DTransform_005FB360()
	{
		rotation[0] = 1.0f; rotation[3] = 0.0f; rotation[6] = 0.0f;
		rotation[1] = 0.0f; rotation[4] = 1.0f; rotation[7] = 0.0f;
		rotation[2] = 0.0f; rotation[5] = 0.0f; rotation[8] = 1.0f;
		position.x = 0.0f;
		position.y = 0.0f;
		position.z = 0.0f;
		scale = 1.0f;
		changeFlags = 0;
		changeCount = 0;
	}
	void SetScale(float newScale)
	{
		scale = newScale;
		if (newScale == 1.0f)
			changeFlags &= ~2;
		else
			changeFlags |= 2;
		++changeCount;
	}
	void SetPosition(const cS3DVector3 &newPosition)
	{
		position = newPosition;
		changeFlags |= 1;
		++changeCount;
	}
};

class cISC4Effect
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void SetTransform(const cS3DTransform_005FB360 &transform); // +0x20
};

extern cISTETerrain *DAT_00b43cf4_005FB360;

class cSC4LocalGridHelper
{
public:
	void SetPosition(const cS3DVector3 &position);

private:
	cISC4Effect *mGrid;
};

// The corner of the terrain cell that holds the coordinate, moved in by a sixteenth of a cell.
// __forceinline because plain inline leaves two calls; the original expands them.
__forceinline float SnapToCell_005FB360(cISTETerrain *terrain, float coordinate)
{
	double cellWidth = terrain->CellWidth();
	double corner = floor(coordinate / cellWidth) * cellWidth;
	return corner + terrain->CellWidth() / 16.0;
}

// Moves the helper grid to the terrain cell under the position.
#pragma code_seg(".text$005FB360")
void cSC4LocalGridHelper::SetPosition(const cS3DVector3 &position)
{
	if (mGrid)
	{
		cISTETerrain *terrain = DAT_00b43cf4_005FB360;
		cS3DTransform_005FB360 transform;
		cS3DVector3 corner;
		corner.x = SnapToCell_005FB360(terrain, position.x);
		corner.y = position.y;
		corner.z = SnapToCell_005FB360(terrain, position.z);
		transform.SetScale(terrain->CellWidth() * 16.0f);
		transform.SetPosition(corner);
		mGrid->SetTransform(transform);
	}
}
#pragma code_seg()
