//@@block 007D8550
#include <math.h>
typedef unsigned int uint32_t;
struct cS3DVector3_007D8550
{
	float x, y, z;
	cS3DVector3_007D8550() {}
	float &operator[](int i) { return (&x)[i]; }
	cS3DVector3_007D8550(float newX, float newY, float newZ) : x(newX), y(newY), z(newZ) {}
	cS3DVector3_007D8550(const cS3DVector3_007D8550 &other) : x(other.x), y(other.y), z(other.z) {}
	cS3DVector3_007D8550 &operator=(const cS3DVector3_007D8550 &other) { x = other.x; y = other.y; z = other.z; return *this; }
	cS3DVector3_007D8550 &operator+=(const cS3DVector3_007D8550 &other) { x += other.x; y += other.y; z += other.z; return *this; }
	cS3DVector3_007D8550 &operator*=(float scale) { x *= scale; y *= scale; z *= scale; return *this; }
	cS3DVector3_007D8550 operator+(const cS3DVector3_007D8550 &other) const { return cS3DVector3_007D8550(x + other.x, y + other.y, z + other.z); }
	cS3DVector3_007D8550 operator-(const cS3DVector3_007D8550 &other) const { return cS3DVector3_007D8550(x - other.x, y - other.y, z - other.z); }
	cS3DVector3_007D8550 operator*(float scale) const { return cS3DVector3_007D8550(x * scale, y * scale, z * scale); }
	cS3DVector3_007D8550 operator*(const cS3DVector3_007D8550 &other) const { return cS3DVector3_007D8550(x * other.x, y * other.y, z * other.z); }
};
// codegen-only: __forceinline here and on GetNetworkOccupant_007D8550; as plain inline each stays a call in this function (tested)
__forceinline cS3DVector3_007D8550 Lerp_007D8550(const cS3DVector3_007D8550 &from, const cS3DVector3_007D8550 &to, float amount) { return (to - from) * amount + from; }
inline const float &Max(const float &a, const float &b) { return a < b ? b : a; }
struct cS3DBoundingBox_007D8550
{
	cS3DVector3_007D8550 min, max;
	cS3DBoundingBox_007D8550() : min(1.0f, 1.0f, 1.0f), max(0.0f, 0.0f, 0.0f) {}   // empty
	cS3DVector3_007D8550 Center() const { return (max + min) * 0.5f; }
	void GetCenter(cS3DVector3_007D8550 *center);                              // 0x0046FFC0
};
struct cIGZUnknown
{
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual void AddRef();
	virtual void Release();
};
template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : object(0) {}
	cRZAutoRefCount(const cRZAutoRefCount &other) : object(other.object) { if (object) object->AddRef(); }
	~cRZAutoRefCount() { if (object) object->Release(); }
	T *operator->() const { return object; }
	operator T *() const { return object; }
	void **AsPPVoidFresh() { return reinterpret_cast<void **>(&object); }   // for a pointer that is still null
private:
	T *object;
};
struct cISC4Occupant_007D8550 : cIGZUnknown
{
	virtual void vfn_0x0c_007D8550(); virtual void vfn_0x10_007D8550(); virtual void vfn_0x14_007D8550(); virtual void vfn_0x18_007D8550();
	virtual uint32_t GetType();                                       // +0x1c
	virtual void vfn_0x20_007D8550(); virtual void vfn_0x24_007D8550(); virtual void vfn_0x28_007D8550(); virtual void vfn_0x2c_007D8550(); virtual void vfn_0x30_007D8550(); virtual void vfn_0x34_007D8550(); virtual void vfn_0x38_007D8550(); virtual void vfn_0x3c_007D8550();
	virtual void vfn_0x40_007D8550(); virtual void vfn_0x44_007D8550(); virtual void vfn_0x48_007D8550(); virtual void vfn_0x4c_007D8550(); virtual void vfn_0x50_007D8550(); virtual void vfn_0x54_007D8550();
	virtual bool IsOccupantGroup(uint32_t group);                     // +0x58
};
struct cISC4NetworkOccupant_007D8550 : cIGZUnknown
{
	static const uint32_t kIID = 0xa821ef94;
	virtual void vfn_0x0c_007D8550(); virtual void vfn_0x10_007D8550(); virtual void vfn_0x14_007D8550(); virtual void vfn_0x18_007D8550(); virtual void vfn_0x1c_007D8550();
	virtual bool HasNetworkFlag(uint32_t flags);                   // +0x20
};
struct cISC4Model_007D8550
{
	virtual void vfn_0x00_007D8550(); virtual void vfn_0x04_007D8550(); virtual void vfn_0x08_007D8550();
	virtual cIGZUnknown *GetOwner();                                  // +0x0c
	virtual void vfn_0x10_007D8550(); virtual void vfn_0x14_007D8550(); virtual void vfn_0x18_007D8550(); virtual void vfn_0x1c_007D8550();
	virtual void GetBoundingBox(cS3DBoundingBox_007D8550 *box);                // +0x20
};
__forceinline cRZAutoRefCount<cISC4NetworkOccupant_007D8550> GetNetworkOccupant_007D8550(cIGZUnknown *owner)
{
	cRZAutoRefCount<cISC4NetworkOccupant_007D8550> occupant;
	owner->QueryInterface(cISC4NetworkOccupant_007D8550::kIID, occupant.AsPPVoidFresh());
	return occupant;
}
extern float gDefaultShade_007D8550;           // 0x00B0DC60
extern float gGroupShade_007D8550;             // 0x00B0DC5C
extern float gTypeShade_007D8550;              // 0x00B0DC64
extern float gSmallModelSize_007D8550;         // 0x00B0DC74
extern float gNormalScale_007D8550;            // 0x00B0DCA0
extern cS3DVector3_007D8550 gWhite_007D8550;            // 0x00B0DCA4
extern bool gShowModelPositions_007D8550;      // 0x00B4E32D
extern float gInitialNormal_007D8550;          // 0x00B4E334
class cSC4LightingManager_007D8550
{
public:
	bool GetModelLight(cISC4Model_007D8550 *model, cS3DVector3_007D8550 *light);
	cS3DVector3_007D8550 GetGlobalColor_007D8550(const cS3DVector3_007D8550 &normal);            // 0x007D83C0
	bool GetTerrainNormal_007D8550(float x, float z, cS3DVector3_007D8550 *normal);     // 0x007D8340
	float GetShadowDepth_007D8550(const cS3DVector3_007D8550 *position);                // 0x007D6950
	cS3DVector3_007D8550 BendNormal_007D8550(const cS3DVector3_007D8550 *normal, float depth);   // 0x007D68B0
	char pad_0x00[0x8c];
	cS3DVector3_007D8550 tint;                 // +0x8c
	char pad_0x98[0x13c - 0x98];
	float cityWidth, cityDepth;       // +0x13c
	char pad_0x144[0x1d4 - 0x144];
	bool shadowsOnModels;             // +0x1d4
};
#pragma code_seg(".text$007D8550")
bool cSC4LightingManager_007D8550::GetModelLight(cISC4Model_007D8550 *model, cS3DVector3_007D8550 *light)
{
	float shade = gDefaultShade_007D8550;
	cS3DBoundingBox_007D8550 box;
	model->GetBoundingBox(&box);
	cS3DVector3_007D8550 normal;
	cIGZUnknown *owner = model->GetOwner();
	if (owner)
	{
		cRZAutoRefCount<cISC4Occupant_007D8550> occupant;
		if (owner->QueryInterface(0x26bb767e, occupant.AsPPVoidFresh()))
		{
			uint32_t type = occupant->GetType();
			cRZAutoRefCount<cISC4NetworkOccupant_007D8550> network_007D8550(GetNetworkOccupant_007D8550(model->GetOwner()));
			if (network_007D8550 && network_007D8550->HasNetworkFlag(0x40000))
			{
				normal = cS3DVector3_007D8550(0.0f, 1.0f, 0.0f);
				*light = Lerp_007D8550(GetGlobalColor_007D8550(normal), gWhite_007D8550, 1.0 - shade) * tint;
				return true;
			}
			if (type == 0x74758926 || occupant->IsOccupantGroup(0x5004))
				shade = gGroupShade_007D8550;
			else if (type == 0xc7cc75f1 || type == 0x496e5783 || type == 0x480e6151 || type == 0x897f7ec2)
				shade = gTypeShade_007D8550;
		}
	}
	if (gShowModelPositions_007D8550)
	{
		(*light)[0] = fmod(box.Center().x, 256.0f) / 256.0;
		(*light)[1] = fmod(box.Center().z, 256.0f) / 256.0;
		(*light)[2] = 1.0f;
		return true;
	}
	normal = cS3DVector3_007D8550(gInitialNormal_007D8550, gInitialNormal_007D8550, gInitialNormal_007D8550);
	if (!shadowsOnModels)
	{
		cS3DVector3_007D8550 size = box.max - box.min;
		if (Max(size.x, size.z) < gSmallModelSize_007D8550)
		{
			cS3DVector3_007D8550 center;
			box.GetCenter(&center);
			GetTerrainNormal_007D8550(center.x, center.z, &normal);
		}
		else
		{
			cS3DVector3_007D8550 corner(gInitialNormal_007D8550, gInitialNormal_007D8550, gInitialNormal_007D8550);
			cS3DVector3_007D8550 low = box.min;
			cS3DVector3_007D8550 high = box.max;
			GetTerrainNormal_007D8550(low.x, low.z, &corner);
			normal = corner;
			GetTerrainNormal_007D8550(low.x, high.z, &corner);
			normal += corner;
			GetTerrainNormal_007D8550(high.x, low.z, &corner);
			normal += corner;
			GetTerrainNormal_007D8550(high.x, high.z, &corner);
			normal += corner;
			normal *= gNormalScale_007D8550 * 0.25f;
		}
	}
	else
	{
		normal = cS3DVector3_007D8550(0.0f, 1.0f, 0.0f);
		cS3DVector3_007D8550 center = (box.max + box.min) * 0.5f;
		if (center.x >= 0.0f && center.z >= 0.0f && center.x < cityWidth && center.z < cityDepth)
		{
			float depth = GetShadowDepth_007D8550(&center);
			if (depth > 0.0f)
				normal = BendNormal_007D8550(&normal, depth);
		}
	}
	*light = Lerp_007D8550(GetGlobalColor_007D8550(normal), gWhite_007D8550, 1.0 - shade) * tint;
	return true;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
