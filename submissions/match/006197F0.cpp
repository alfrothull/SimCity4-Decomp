// cSC4NetworkOccupant::GetAltitude (0x006197F0): height of the network surface at (x, z), from the
// triangle of the tile's four corners that holds the point.
struct cS3DVector3 { float x, y, z; };
struct cNetworkVertex
{
	cS3DVector3 position;
	cS3DVector3 normal;
};

class cSC4NetworkOccupant
{
public:
	float GetAltitude(float x, float z);

	char pad_0x0[0x9c];
	cNetworkVertex mVertices[4];   // +0x9c
};

#pragma code_seg(".text$006197F0")
float cSC4NetworkOccupant::GetAltitude(float x, float z)
{
	float dx = x - mVertices[0].position.x;
	float dz = z - mVertices[0].position.z;
	float altitude = mVertices[0].position.y;
	float opposite = mVertices[2].position.y;
	if (dx <= dz)
	{
		float corner = mVertices[1].position.y;
		dx *= opposite - corner;
		dx += (corner - altitude) * dz;
		dx *= 0.0625f;
		dx += altitude;
		return dx;
	}
	float corner = mVertices[3].position.y;
	dz *= opposite - corner;
	dz += (corner - altitude) * dx;
	dz *= 0.0625f;
	dz += altitude;
	return dz;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
