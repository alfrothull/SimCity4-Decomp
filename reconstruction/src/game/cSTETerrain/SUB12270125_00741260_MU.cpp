// rounds down through the mantissa of a float
inline int FloorToInt_00741260(float value)
{
	float biased = (value - 0.5f) + 12582912.0f;
	return *(int *)&biased - 0x4B400000;
}

struct cTerrainVertex_00741260
{
	float mAltitude;
	unsigned char pad_0x04[0x20];
};

class cSTETerrain_00741260
{
public:
	virtual void vfn_0x00_00741260();
	virtual void vfn_0x04_00741260();
	virtual void vfn_0x08_00741260();
	virtual void vfn_0x0C_00741260();
	virtual void vfn_0x10_00741260();
	virtual void vfn_0x14_00741260();
	virtual void vfn_0x18_00741260();
	virtual void vfn_0x1C_00741260();
	virtual void vfn_0x20_00741260();
	virtual void vfn_0x24_00741260();
	virtual void vfn_0x28_00741260();
	virtual bool LocationIsInBounds_00741260(float x, float z);
	virtual void vfn_0x30_00741260();
	virtual float GetAltitude(float x, float z);

private:
	unsigned char pad_0x04[0x2C];
	unsigned int mMaxCellX;      // +0x30
	unsigned int mMaxCellZ;      // +0x34
	unsigned int mVertexPitch;   // +0x38
	unsigned char pad_0x3C[0x30];
	cTerrainVertex_00741260 *mVertices;   // +0x6C
};

extern const float DAT_00b0d688_00741260;  // cells per metre, 1/16

#pragma code_seg(".text$00741260")
float cSTETerrain_00741260::GetAltitude(float x, float z)
{
	if (!LocationIsInBounds_00741260(x, z))
		return 0.0f;

	float gridX = DAT_00b0d688_00741260 * x;
	unsigned int cellX = FloorToInt_00741260(gridX);
	if ((float)(int)(cellX + 1) == gridX)
		++cellX;
	float gridZ = DAT_00b0d688_00741260 * z;
	unsigned int cellZ = FloorToInt_00741260(gridZ);
	if ((float)(int)(cellZ + 1) == gridZ)
		++cellZ;
	if (cellX > mMaxCellX)
		cellX = mMaxCellX;
	if (cellZ > mMaxCellZ)
		cellZ = mMaxCellZ;

	const cTerrainVertex_00741260 *top = &mVertices[mVertexPitch * cellZ + cellX];
	float altitude = top->mAltitude;
	// position of the cell corner, held in locals as in 0x00745A40; the binary subtracts them only after both products (0x74136B)
	float cornerX = cellX * 16.0f;
	float cornerZ = cellZ * 16.0f;
	float dx = x - cornerX;
	float dz = z - cornerZ;
	const cTerrainVertex_00741260 *bottom = &mVertices[(cellZ + 1) * mVertexPitch + cellX];
	float opposite = bottom[1].mAltitude;
	if (dx <= dz)
	{
		float corner = bottom[0].mAltitude;
		return ((opposite - corner) * dx + (corner - altitude) * dz) * DAT_00b0d688_00741260 + altitude;
	}
	float corner = top[1].mAltitude;
	return ((opposite - corner) * dz + (corner - altitude) * dx) * DAT_00b0d688_00741260 + altitude;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
