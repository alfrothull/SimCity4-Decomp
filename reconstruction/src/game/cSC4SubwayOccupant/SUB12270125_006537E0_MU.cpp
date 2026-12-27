#include <hash_map>
#include <vector>
#include <math.h>
#include <string.h>
#pragma intrinsic(sqrt)
typedef unsigned int uint32_t;
extern float DAT_00b46824_006537E0; // value of an unset component
struct cS3DVector3_006537E0
{
	float x, y, z;
	cS3DVector3_006537E0() : x(DAT_00b46824_006537E0), y(DAT_00b46824_006537E0), z(DAT_00b46824_006537E0) {}
	cS3DVector3_006537E0(float px, float py, float pz) : x(px), y(py), z(pz) {}
	cS3DVector3_006537E0 &operator=(const cS3DVector3_006537E0 &other) { x = other.x; y = other.y; z = other.z; return *this; }
	cS3DVector3_006537E0 operator-(const cS3DVector3_006537E0 &other) const { return cS3DVector3_006537E0(x - other.x, y - other.y, z - other.z); }
	float &operator[](int axis) { return (&x)[axis]; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};
struct sPath_006537E0 { std::vector<cS3DVector3_006537E0> points; float length; };
typedef std::hash_map<int, sPath_006537E0> PathMap_006537E0;
struct cGZPersistResourceKey
{
	uint32_t type, group, instance;
	cGZPersistResourceKey(uint32_t t, uint32_t g, uint32_t i) : type(t), group(g), instance(i) {}
};
class cSC4SubwayOccupant_006537E0;
struct cISC4PathInfo_006537E0
{
	virtual void vfn_0x00_006537E0(); virtual void vfn_0x04_006537E0(); virtual void vfn_0x08_006537E0(); virtual void vfn_0x0c_006537E0(); virtual void vfn_0x10_006537E0(); virtual void vfn_0x14_006537E0(); virtual void vfn_0x18_006537E0(); virtual void vfn_0x1c_006537E0(); virtual void vfn_0x20_006537E0(); virtual void vfn_0x24_006537E0(); virtual void vfn_0x28_006537E0(); virtual void vfn_0x2c_006537E0(); virtual void vfn_0x30_006537E0(); virtual void vfn_0x34_006537E0(); virtual void vfn_0x38_006537E0(); virtual void vfn_0x3c_006537E0(); virtual void vfn_0x40_006537E0(); virtual void vfn_0x44_006537E0(); virtual void vfn_0x48_006537E0(); virtual void vfn_0x4c_006537E0(); virtual void vfn_0x50_006537E0(); virtual void vfn_0x54_006537E0(); virtual void vfn_0x58_006537E0(); virtual void vfn_0x5c_006537E0(); virtual void vfn_0x60_006537E0(); virtual void vfn_0x64_006537E0(); virtual void vfn_0x68_006537E0();
	virtual void InitializeNetworkConnectionBitmap(cSC4SubwayOccupant_006537E0 *occupant);   // +0x6c
	virtual void vfn_0x70_006537E0(); virtual void vfn_0x74_006537E0();
	virtual PathMap_006537E0 *GetPathMap();   // +0x78
	virtual void vfn_0x7c_006537E0(); virtual void vfn_0x80_006537E0(); virtual void vfn_0x84_006537E0(); virtual void vfn_0x88_006537E0(); virtual void vfn_0x8c_006537E0(); virtual void vfn_0x90_006537E0(); virtual void vfn_0x94_006537E0(); virtual void vfn_0x98_006537E0(); virtual void vfn_0x9c_006537E0();
	virtual void VerifyPathEdges(cSC4SubwayOccupant_006537E0 *occupant);   // +0xa0
};
struct cISC4PathResource_006537E0
{
	virtual void vfn_0x00_006537E0(); virtual void vfn_0x04_006537E0();
	virtual uint32_t Release();   // +0x08
	virtual void vfn_0x0c_006537E0(); virtual void vfn_0x10_006537E0(); virtual void vfn_0x14_006537E0(); virtual void vfn_0x18_006537E0(); virtual void vfn_0x1c_006537E0(); virtual void vfn_0x20_006537E0(); virtual void vfn_0x24_006537E0(); virtual void vfn_0x28_006537E0(); virtual void vfn_0x2c_006537E0(); virtual void vfn_0x30_006537E0(); virtual void vfn_0x34_006537E0(); virtual void vfn_0x38_006537E0(); virtual void vfn_0x3c_006537E0(); virtual void vfn_0x40_006537E0();
	virtual void SetFlag(int value);   // +0x44
	virtual void vfn_0x48_006537E0(); virtual void vfn_0x4c_006537E0(); virtual void vfn_0x50_006537E0(); virtual void vfn_0x54_006537E0(); virtual void vfn_0x58_006537E0(); virtual void vfn_0x5c_006537E0(); virtual void vfn_0x60_006537E0();
	virtual cISC4PathInfo_006537E0 *CreatePathInfo(cSC4SubwayOccupant_006537E0 *occupant);   // +0x64
};
struct cIGZPersistResourceManager_006537E0
{
	virtual void vfn_0x00_006537E0(); virtual void vfn_0x04_006537E0(); virtual void vfn_0x08_006537E0();
	virtual bool GetResource(const cGZPersistResourceKey &key, uint32_t iid, void **resource, uint32_t a, void *factory);   // +0x0c
};
extern cIGZPersistResourceManager_006537E0 *gResourceManager_006537E0;            // 0xB45254
class cSC4SubwayOccupant_006537E0
{
public:
	virtual void vfn_0x00_006537E0(); virtual void vfn_0x04_006537E0(); virtual void vfn_0x08_006537E0(); virtual void vfn_0x0c_006537E0(); virtual void vfn_0x10_006537E0(); virtual void vfn_0x14_006537E0(); virtual void vfn_0x18_006537E0(); virtual void vfn_0x1c_006537E0(); virtual void vfn_0x20_006537E0(); virtual void vfn_0x24_006537E0(); virtual void vfn_0x28_006537E0(); virtual void vfn_0x2c_006537E0(); virtual void vfn_0x30_006537E0(); virtual void vfn_0x34_006537E0(); virtual void vfn_0x38_006537E0(); virtual void vfn_0x3c_006537E0(); virtual void vfn_0x40_006537E0(); virtual void vfn_0x44_006537E0(); virtual void vfn_0x48_006537E0(); virtual void vfn_0x4c_006537E0(); virtual void vfn_0x50_006537E0(); virtual void vfn_0x54_006537E0(); virtual void vfn_0x58_006537E0();
	virtual uint32_t PieceId_006537E0();   // +0x5c
	virtual void vfn_0x60_006537E0(); virtual void vfn_0x64_006537E0(); virtual void vfn_0x68_006537E0(); virtual void vfn_0x6c_006537E0(); virtual void vfn_0x70_006537E0(); virtual void vfn_0x74_006537E0(); virtual void vfn_0x78_006537E0(); virtual void vfn_0x7c_006537E0(); virtual void vfn_0x80_006537E0(); virtual void vfn_0x84_006537E0(); virtual void vfn_0x88_006537E0(); virtual void vfn_0x8c_006537E0(); virtual void vfn_0x90_006537E0(); virtual void vfn_0x94_006537E0(); virtual void vfn_0x98_006537E0(); virtual void vfn_0x9c_006537E0(); virtual void vfn_0xa0_006537E0(); virtual void vfn_0xa4_006537E0(); virtual void vfn_0xa8_006537E0(); virtual void vfn_0xac_006537E0(); virtual void vfn_0xb0_006537E0(); virtual void vfn_0xb4_006537E0(); virtual void vfn_0xb8_006537E0(); virtual void vfn_0xbc_006537E0(); virtual void vfn_0xc0_006537E0(); virtual void vfn_0xc4_006537E0(); virtual void vfn_0xc8_006537E0(); virtual void vfn_0xcc_006537E0(); virtual void vfn_0xd0_006537E0(); virtual void vfn_0xd4_006537E0(); virtual void vfn_0xd8_006537E0(); virtual void vfn_0xdc_006537E0();
	virtual float GetAltitude_006537E0(float x, float z);   // +0xe0
	virtual void vfn_0xe4_006537E0(); virtual void vfn_0xe8_006537E0(); virtual void vfn_0xec_006537E0(); virtual void vfn_0xf0_006537E0(); virtual void vfn_0xf4_006537E0(); virtual void vfn_0xf8_006537E0(); virtual void vfn_0xfc_006537E0(); virtual void vfn_0x100_006537E0(); virtual void vfn_0x104_006537E0(); virtual void vfn_0x108_006537E0(); virtual void vfn_0x10c_006537E0(); virtual void vfn_0x110_006537E0(); virtual void vfn_0x114_006537E0(); virtual void vfn_0x118_006537E0(); virtual void vfn_0x11c_006537E0(); virtual void vfn_0x120_006537E0(); virtual void vfn_0x124_006537E0(); virtual void vfn_0x128_006537E0(); virtual void vfn_0x12c_006537E0(); virtual void vfn_0x130_006537E0(); virtual void vfn_0x134_006537E0(); virtual void vfn_0x138_006537E0(); virtual void vfn_0x13c_006537E0(); virtual void vfn_0x140_006537E0(); virtual void vfn_0x144_006537E0(); virtual void vfn_0x148_006537E0(); virtual void vfn_0x14c_006537E0(); virtual void vfn_0x150_006537E0(); virtual void vfn_0x154_006537E0();
	virtual void SetVisibility_006537E0(int value);   // +0x158
	virtual void vfn_0x15c_006537E0(); virtual void vfn_0x160_006537E0(); virtual void vfn_0x164_006537E0(); virtual void vfn_0x168_006537E0(); virtual void vfn_0x16c_006537E0(); virtual void vfn_0x170_006537E0(); virtual void vfn_0x174_006537E0(); virtual void vfn_0x178_006537E0(); virtual void vfn_0x17c_006537E0(); virtual void vfn_0x180_006537E0(); virtual void vfn_0x184_006537E0(); virtual void vfn_0x188_006537E0(); virtual void vfn_0x18c_006537E0(); virtual void vfn_0x190_006537E0(); virtual void vfn_0x194_006537E0(); virtual void vfn_0x198_006537E0(); virtual void vfn_0x19c_006537E0(); virtual void vfn_0x1a0_006537E0(); virtual void vfn_0x1a4_006537E0();
	virtual void InitPathBottomQuad_006537E0();   // +0x1a8
	char pad_0x04[0x13c];
	cISC4PathInfo_006537E0 *pathInfo;               // +0x140
	uint32_t field_0x144[8];
	uint32_t pathInstance;                 // +0x164
	char pad_0x168[0xfa];
	bool isUpdateSuppressed;               // +0x262
	cISC4PathInfo_006537E0 *GetPathInfo();
};
#pragma code_seg(".text$006537E0")
cISC4PathInfo_006537E0 *cSC4SubwayOccupant_006537E0::GetPathInfo()
{
	if (!pathInfo)
	{
		if (!isUpdateSuppressed)
			SetVisibility_006537E0(0);
		InitPathBottomQuad_006537E0();
		cISC4PathResource_006537E0 *resource = 0;
		cGZPersistResourceKey key(0x296678f7, 0xa966883f, PieceId_006537E0() | 0x6000000);
		if (pathInstance)
			key.instance = pathInstance;
		gResourceManager_006537E0->GetResource(key, 0xa9667793, (void **)&resource, 0, 0);
		if (resource)
		{
			resource->SetFlag(0);
			cISC4PathInfo_006537E0 *newPathInfo = resource->CreatePathInfo(this);
			resource->Release();
			if (newPathInfo)
			{
				PathMap_006537E0 *paths = newPathInfo->GetPathMap();
				PathMap_006537E0::iterator it;
				for (it = paths->begin(); it != paths->end(); ++it)
				{
					sPath_006537E0 &path = it->second;
					path.length = 0.0f;
					cS3DVector3_006537E0 previous;
					for (std::vector<cS3DVector3_006537E0>::iterator point = path.points.begin(); point != path.points.end(); ++point)
					{
						(*point)[1] = GetAltitude_006537E0(point->x, point->z);
						if (point != path.points.begin())
							path.length += (*point - previous).Length();
						previous = *point;
					}
				}
				pathInfo = newPathInfo;
			}
		}
		if (pathInfo)
		{
			pathInfo->VerifyPathEdges(this);
			memset(field_0x144, 0, sizeof(field_0x144));
			pathInfo->InitializeNetworkConnectionBitmap(this);
		}
	}
	return pathInfo;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
