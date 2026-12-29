struct cS3DVector2 { float x, y; };
struct cS3DVector3
{
	float x, y, z;
	cS3DVector3() {}
	cS3DVector3(const cS3DVector3 &o) : x(o.x), y(o.y), z(o.z) {}
};
class cISTETerrain
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual float GetAltitude(float x, float z);         // +0x34
};
extern cISTETerrain *gTerrain;                           // 0x00B43CF8
class cSC4EffectsManager
{
public:
	cS3DVector3 SurfacePointTo3D(const cS3DVector2 &point);
};
#pragma code_seg(".text$0058DE30")
// The point on the terrain surface above a map position.
cS3DVector3 cSC4EffectsManager::SurfacePointTo3D(const cS3DVector2 &point)
{
	float x = point.x;
	float z = point.y;
	cS3DVector3 result;
	result.x = point.x;
	result.z = z;
	result.y = gTerrain->GetAltitude(x, z);
	return result;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 0058DE30
