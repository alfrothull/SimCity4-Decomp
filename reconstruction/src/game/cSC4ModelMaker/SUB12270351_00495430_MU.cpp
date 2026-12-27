#include <math.h>
#pragma intrinsic(sin, cos)
#include <vector>

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	~cRZAutoRefCount()
	{
		if (p)
			p->Release();
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }

	T *p;
};

// Array with room for N elements inside the object; larger ones come from the heap.
template <class T, int N> class cRZLocalArray_00495430
{
public:
	cRZLocalArray_00495430() : heapCount_00495430(-1), heap(0) {}
	~cRZLocalArray_00495430()
	{
		if (heapCount_00495430 != -1 && heap)
			FreeHeap_00495430(heap);
	}
	T *Allocate(uint32_t count);             // 0x0048EE50
	static void FreeHeap_00495430(T *block);          // 0x005E5620

	int heapCount_00495430;
	T *heap;
	T local[N];
};

struct cS3DMatrix3_00495430
{
	float m[3][3];
	void SetIdentity()
	{
		m[0][0] = 1.0f;
		m[1][0] = 0.0f;
		m[2][0] = 0.0f;
		m[0][1] = 0.0f;
		m[1][1] = 1.0f;
		m[2][1] = 0.0f;
		m[0][2] = 0.0f;
		m[1][2] = 0.0f;
		m[2][2] = 1.0f;
	}
	// codegen-only: forced (tested: as a plain member cl calls it, rel 0.298)
	__forceinline void SetRotation(float angleX, float angleY, float angleZ)
	{
		float cosX = cosf(angleX);
		float sinX = sinf(angleX);
		float cosY = cosf(angleY);
		float sinY = sinf(angleY);
		float cosZ = cosf(angleZ);
		float sinZ = sinf(angleZ);
		float cosXsinY = cosX * sinY;
		float sinXsinY = sinX * sinY;
		m[0][0] = cosZ * cosY;
		m[0][1] = -(sinZ * cosY);
		m[0][2] = sinY;
		m[1][0] = cosZ * sinXsinY + sinZ * cosX;
		m[1][1] = cosZ * cosX - sinXsinY * sinZ;
		m[1][2] = -(cosY * sinX);
		m[2][0] = sinZ * sinX - cosXsinY * cosZ;
		m[2][1] = cosXsinY * sinZ + cosZ * sinX;
		m[2][2] = cosY * cosX;
	}
};

struct cS3DTransform_00495430
{
	uint8_t serial;
	uint8_t flags;
	cS3DMatrix3_00495430 rotation;                       // +0x04
	float translation[3];                    // +0x28
	float scale;                             // +0x34

	void Reset()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		translation[0] = 0.0f;
		translation[1] = 0.0f;
		translation[2] = 0.0f;
		flags = 0;
		serial = 0;
	}
	// codegen-only: forced (tested: as a plain member cl calls it, rel 0.298)
	__forceinline void SetRotation(float angleX, float angleY, float angleZ)
	{
		rotation.SetRotation(angleX, angleY, angleZ);
		flags |= 4;
		++serial;
	}
};

class cISC43DModel_00495430
{
public:
	virtual void vfn_0x00_00495430() = 0;
	virtual void vfn_0x04_00495430() = 0;
	virtual void vfn_0x08_00495430() = 0;
	virtual void vfn_0x0c_00495430() = 0;
	virtual void vfn_0x10_00495430() = 0;
	virtual void vfn_0x14_00495430() = 0;
	virtual void vfn_0x18_00495430() = 0;
	virtual void vfn_0x1c_00495430() = 0;
	virtual void vfn_0x20_00495430() = 0;
	virtual void GetTransform(cS3DTransform_00495430 *transform) = 0;
	virtual void SetTransform(const cS3DTransform_00495430 *transform) = 0;
};

class cISCPropertyHolder_00495430
{
public:
	virtual void vfn_0x00_00495430() = 0;
	virtual void vfn_0x04_00495430() = 0;
	virtual void vfn_0x08_00495430() = 0;
	virtual bool HasProperty(uint32_t id) = 0;
	virtual void vfn_0x10_00495430() = 0;
	virtual void vfn_0x14_00495430() = 0;
	virtual void vfn_0x18_00495430() = 0;
	virtual void vfn_0x1c_00495430() = 0;
	virtual void vfn_0x20_00495430() = 0;
	virtual int GetProperty(uint32_t id) = 0;
};

class cISC43DPlaceableObject_00495430
{
public:
	virtual void vfn_0x00_00495430() = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual uint32_t GetModelCount() = 0;
	virtual void GetModels(cISC43DModel_00495430 **models, uint32_t *count) = 0;
	virtual void vfn_0x14_00495430() = 0;
	virtual void vfn_0x18_00495430() = 0;
	virtual void vfn_0x1c_00495430() = 0;
	virtual void vfn_0x20_00495430() = 0;
	virtual void vfn_0x24_00495430() = 0;
	virtual void vfn_0x28_00495430() = 0;
	virtual void vfn_0x2c_00495430() = 0;
	virtual uint32_t GetZoomLevelsCreatedFor() = 0;
	virtual void SetZoomLevelsCreatedFor(uint32_t mask) = 0;
	virtual uint32_t GetRotationsCreatedFor() = 0;
	virtual void SetRotationsCreatedFor(uint32_t mask) = 0;
};

class cISC4Occupant_00495430
{
public:
	virtual void vfn_0x00_00495430() = 0;
	virtual void vfn_0x04_00495430() = 0;
	virtual void vfn_0x08_00495430() = 0;
	virtual void vfn_0x0c_00495430() = 0;
	virtual void vfn_0x10_00495430() = 0;
	virtual void vfn_0x14_00495430() = 0;
	virtual cISCPropertyHolder_00495430 *AsPropertyHolder() = 0;
	virtual uint32_t GetType() = 0;
	virtual void vfn_0x20_00495430() = 0;
	virtual void vfn_0x24_00495430() = 0;
	virtual void vfn_0x28_00495430() = 0;
	virtual void vfn_0x2c_00495430() = 0;
	virtual void vfn_0x30_00495430() = 0;
	virtual void vfn_0x34_00495430() = 0;
	virtual void vfn_0x38_00495430() = 0;
	virtual void vfn_0x3c_00495430() = 0;
	virtual void vfn_0x40_00495430() = 0;
	virtual void vfn_0x44_00495430() = 0;
	virtual void vfn_0x48_00495430() = 0;
	virtual cISC43DPlaceableObject_00495430 *GetPlaceableObject() = 0;
};

typedef std::vector<uint32_t> ResourceKey_00495430;
uint32_t GetResourceKeyType_00495430(cISC4Occupant_00495430 *occupant);                                            // 0x00496950
void GetOccupantState_00495430(cISC4Occupant_00495430 *occupant, uint32_t *variation, uint32_t *state);            // 0x00496670
void MakeResourceKey_00495430(ResourceKey_00495430 *key, int unused, cISC4Occupant_00495430 *occupant, int zoom, int rotation,
	uint32_t state, bool isFixed, uint32_t variation, int, int);                                 // 0x00497120
bool KeysEqual_00495430(const ResourceKey_00495430 &a, const ResourceKey_00495430 &b);                                      // 0x0048FFA0

class cSC4ModelMaker_00495430
{
public:
	void UpdateResourcesForOccupant(cISC4Occupant_00495430 *occupant, int zoom, int rotation);
	void LoadModel_00495430(cISC4Occupant_00495430 *occupant, int zoom, int rotation, uint32_t type, int flags);   // 0x00494390
	void UnloadModel_00495430(cISC4Occupant_00495430 *occupant, uint32_t type);                                    // 0x00493340
	int ZoomFromMask_00495430(uint32_t mask);                                                             // 0x0048EA00
	int RotationFromMask_00495430(uint32_t mask);                                                         // 0x0048EA30

	char pad_0x00[0xf8];
	float viewAngle;                                                                             // +0xf8
};

#pragma code_seg(".text$00495430")
void cSC4ModelMaker_00495430::UpdateResourcesForOccupant(cISC4Occupant_00495430 *occupant, int zoom, int rotation)
{
	cISCPropertyHolder_00495430 *properties = occupant->AsPropertyHolder();
	uint32_t zoomMask = 1 << zoom;
	uint32_t rotationMask = 1 << rotation;
	uint32_t groupZooms = 0;
	uint32_t groupRotations = 0;
	cRZAutoRefCount<cISC43DPlaceableObject_00495430> group(occupant->GetPlaceableObject());
	if (group)
	{
		groupZooms = group->GetZoomLevelsCreatedFor();
		groupRotations = group->GetRotationsCreatedFor();
		if ((groupZooms & zoomMask) && (rotationMask & groupRotations))
			return;
	}
	uint32_t modelCount = 0;
	uint32_t type = occupant->GetType();
	if (group)
		modelCount = group->GetModelCount();
	if (modelCount == 0)
	{
		LoadModel_00495430(occupant, zoom, rotation, type, 1);
		return;
	}
	if (GetResourceKeyType_00495430(occupant) == 0xaa123bf9)
		return;
	bool isFixed = properties->HasProperty(0xe83a081d);
	int groupZoom = ZoomFromMask_00495430(groupZooms);
	int groupRotation = RotationFromMask_00495430(groupRotations);
	ResourceKey_00495430 oldKey_00495430(4);
	ResourceKey_00495430 newKey_00495430(4);
	uint32_t variation;
	uint32_t state;
	GetOccupantState_00495430(occupant, &variation, &state);
	MakeResourceKey_00495430(&newKey_00495430, 0, occupant, zoom, rotation, state, isFixed, variation, 0, 0);
	if (groupZoom != 5 && groupRotation != 4)
		MakeResourceKey_00495430(&oldKey_00495430, 0, occupant, groupZoom, groupRotation, state, isFixed, variation, 0, 0);
	bool isChanged = !KeysEqual_00495430(oldKey_00495430, newKey_00495430);
	if (!isChanged && groupRotation != rotation && properties->GetProperty(0x4835c6a6))
		isChanged = true;
	if (isChanged)
	{
		UnloadModel_00495430(occupant, type);
		LoadModel_00495430(occupant, zoom, rotation, type, 1);
	}
	else if (!isFixed && groupRotation != rotation)
	{
		cRZLocalArray_00495430<cISC43DModel_00495430 *, 10> modelArray;
		cISC43DModel_00495430 **models = modelArray.Allocate(modelCount);
		group->GetModels(models, &modelCount);
		for (uint32_t i = 0; i < modelCount; ++i)
		{
			cISC43DModel_00495430 *model = models[i];
			cS3DTransform_00495430 transform;
			transform.Reset();
			model->GetTransform(&transform);
			transform.SetRotation(0.0f, -viewAngle, 0.0f);
			model->SetTransform(&transform);
		}
		group->SetZoomLevelsCreatedFor(zoomMask);
		group->SetRotationsCreatedFor(rotationMask);
		return;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
