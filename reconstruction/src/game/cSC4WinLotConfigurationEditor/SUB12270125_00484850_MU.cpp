#include <stddef.h>
#include <vector>
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

// The bounds of a lot object, larger corner first (offsets from the binary).
struct sObjectBounds_00484850
{
	float maxX, maxZ, minX, minZ;
	// A member with four value parameters: the original evaluates all four sums, last one first, before the first store.
	void Set(float newMinX, float newMinZ, float newMaxX, float newMaxZ)
	{
		minX = newMinX;
		minZ = newMinZ;
		maxX = newMaxX;
		maxZ = newMaxZ;
	}
	float Width() const { return maxX - minX; }
	float Depth() const { return maxZ - minZ; }
};
// The game's STL takes resize's fill value by reference (0x6BDF10); this build's STLport takes it by value.
class IdVector_00484850 : public std::vector<unsigned long>
{
public:
	// codegen-only: the body of 0x6BDF10 is visible (from its integrated source) and noinline, because
	// the original calls it but knows that the fill value does not escape (it lives in a dead parameter slot).
	__declspec(noinline) void resize(size_t count, const unsigned long &value = 0)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), value);
	}
};
struct cS3DVector3_00484850
{
	float x, y, z;
	// The original loads x and z before the first store of each object setup (rel 0.12 with three plain assignments).
	void Set(float newX, float newY, float newZ) { x = newX; y = newY; z = newZ; }
};
struct sLotObject_00484850
{
	uint8_t type;            // +0x00
	uint8_t field_0x01;
	uint8_t orientation;     // +0x02
	uint8_t field_0x03;
	cS3DVector3_00484850 position;    // +0x04
	sObjectBounds_00484850 bounds;    // +0x10
	uint32_t flags;          // +0x20
	uint32_t objectId;       // +0x24
	IdVector_00484850 ids;            // +0x28
	sLotObject_00484850();                          // 0x478360
	sLotObject_00484850(const sLotObject_00484850 &other);
	sLotObject_00484850 &operator=(const sLotObject_00484850 &other);
	void *operator new(size_t size);       // 0x5E55E0
	void operator delete(void *p);         // 0x5E5620
};
// std::vector<sLotObject_00484850>; the original calls push_back and insert out of line.
struct LotObjectVector_00484850
{
	sLotObject_00484850 *first, *last, *endOfStorage;
	void push_back(const sLotObject_00484850 &object);                               // 0x479BE0
	sLotObject_00484850 *insert(sLotObject_00484850 *position, const sLotObject_00484850 &object);     // 0x480310
	sLotObject_00484850 *begin() { return first; }
};
struct cSC4LotConfiguration_00484850
{
	char pad_0x00[0x90];     // TODO(layout): only the members used here are named
	LotObjectVector_00484850 objects; // +0x90
};
struct cISC4LotObjectInfo_00484850
{
	virtual void vfn_0x00_00484850(); virtual void vfn_0x04_00484850(); virtual void vfn_0x08_00484850(); virtual void vfn_0x0c_00484850(); virtual void vfn_0x10_00484850(); virtual void vfn_0x14_00484850(); virtual void vfn_0x18_00484850(); virtual void vfn_0x1c_00484850(); virtual void vfn_0x20_00484850(); virtual void vfn_0x24_00484850(); virtual void vfn_0x28_00484850(); virtual void vfn_0x2c_00484850(); virtual void vfn_0x30_00484850(); virtual void vfn_0x34_00484850(); virtual void vfn_0x38_00484850(); virtual void vfn_0x3c_00484850(); virtual void vfn_0x40_00484850(); virtual void vfn_0x44_00484850(); virtual void vfn_0x48_00484850(); virtual void vfn_0x4c_00484850(); virtual void vfn_0x50_00484850(); virtual void vfn_0x54_00484850(); virtual void vfn_0x58_00484850(); virtual void vfn_0x5c_00484850();
	virtual void GetBuildingBounds(const IdVector_00484850 &ids, sObjectBounds_00484850 &bounds);   // +0x60
	virtual void GetFloraBounds(const IdVector_00484850 &ids, sObjectBounds_00484850 &bounds);      // +0x64
	virtual void GetPropBounds(const IdVector_00484850 &ids, sObjectBounds_00484850 &bounds);       // +0x68
};
struct cIGZIdGenerator_00484850 { virtual void vfn_0x00_00484850(); virtual void vfn_0x04_00484850(); virtual void vfn_0x08_00484850(); virtual void vfn_0x0c_00484850(); virtual void vfn_0x10_00484850(); virtual void vfn_0x14_00484850(); virtual void vfn_0x18_00484850(); virtual void GetNextId(uint32_t &id); };   // +0x1c
cIGZIdGenerator_00484850 *GetIdGenerator_00484850();     // 0x90DDF1

class cSC4WinLotConfigurationEditor_00484850
{
public:
	virtual void vfn_0x00_00484850(); virtual void vfn_0x04_00484850(); virtual void vfn_0x08_00484850(); virtual void vfn_0x0c_00484850(); virtual void vfn_0x10_00484850(); virtual void vfn_0x14_00484850(); virtual void vfn_0x18_00484850(); virtual void vfn_0x1c_00484850(); virtual void vfn_0x20_00484850(); virtual void vfn_0x24_00484850(); virtual void vfn_0x28_00484850(); virtual void vfn_0x2c_00484850(); virtual void vfn_0x30_00484850(); virtual void vfn_0x34_00484850(); virtual void vfn_0x38_00484850(); virtual void vfn_0x3c_00484850(); virtual void vfn_0x40_00484850(); virtual void vfn_0x44_00484850(); virtual void vfn_0x48_00484850(); virtual void vfn_0x4c_00484850(); virtual void vfn_0x50_00484850(); virtual void vfn_0x54_00484850(); virtual void vfn_0x58_00484850(); virtual void vfn_0x5c_00484850(); virtual void vfn_0x60_00484850(); virtual void vfn_0x64_00484850(); virtual void vfn_0x68_00484850(); virtual void vfn_0x6c_00484850(); virtual void vfn_0x70_00484850(); virtual void vfn_0x74_00484850(); virtual void vfn_0x78_00484850(); virtual void vfn_0x7c_00484850(); virtual void vfn_0x80_00484850(); virtual void vfn_0x84_00484850(); virtual void vfn_0x88_00484850(); virtual void vfn_0x8c_00484850(); virtual void vfn_0x90_00484850(); virtual void vfn_0x94_00484850(); virtual void vfn_0x98_00484850(); virtual void vfn_0x9c_00484850(); virtual void vfn_0xa0_00484850(); virtual void vfn_0xa4_00484850(); virtual void vfn_0xa8_00484850(); virtual void vfn_0xac_00484850(); virtual void vfn_0xb0_00484850(); virtual void vfn_0xb4_00484850(); virtual void vfn_0xb8_00484850(); virtual void vfn_0xbc_00484850(); virtual void vfn_0xc0_00484850(); virtual void vfn_0xc4_00484850(); virtual void vfn_0xc8_00484850(); virtual void vfn_0xcc_00484850(); virtual void vfn_0xd0_00484850(); virtual void vfn_0xd4_00484850(); virtual void vfn_0xd8_00484850(); virtual void vfn_0xdc_00484850(); virtual void vfn_0xe0_00484850(); virtual void vfn_0xe4_00484850(); virtual void vfn_0xe8_00484850(); virtual void vfn_0xec_00484850(); virtual void vfn_0xf0_00484850(); virtual void vfn_0xf4_00484850(); virtual void vfn_0xf8_00484850(); virtual void vfn_0xfc_00484850(); virtual void vfn_0x100_00484850(); virtual void vfn_0x104_00484850(); virtual void vfn_0x108_00484850(); virtual void vfn_0x10c_00484850(); virtual void vfn_0x110_00484850(); virtual void vfn_0x114_00484850(); virtual void vfn_0x118_00484850(); virtual void vfn_0x11c_00484850(); virtual void vfn_0x120_00484850(); virtual void vfn_0x124_00484850(); virtual void vfn_0x128_00484850(); virtual void vfn_0x12c_00484850(); virtual void vfn_0x130_00484850(); virtual void vfn_0x134_00484850(); virtual void vfn_0x138_00484850(); virtual void vfn_0x13c_00484850(); virtual void vfn_0x140_00484850(); virtual void vfn_0x144_00484850(); virtual void vfn_0x148_00484850(); virtual void vfn_0x14c_00484850(); virtual void vfn_0x150_00484850(); virtual void vfn_0x154_00484850(); virtual void vfn_0x158_00484850(); virtual void vfn_0x15c_00484850(); virtual void vfn_0x160_00484850(); virtual void vfn_0x164_00484850(); virtual void vfn_0x168_00484850(); virtual void vfn_0x16c_00484850();
	virtual void InvalidateSelfAndParents();             // +0x170
	char pad_0x004[0x128];              // TODO(layout): only the members used here are named
	bool modified;                      // +0x12c
	char pad_0x12d[0x33];
	cISC4LotObjectInfo_00484850 *objectInfo;     // +0x160
	char pad_0x164[0x2c];
	cSC4LotConfiguration_00484850 *lot;          // +0x190
	char pad_0x194[8];
	int objectMode;                     // +0x19c
	IdVector_00484850 selectedIds;               // +0x1a0
	float unitsPerPixel;                // +0x1ac
	void ClampToLot_00484850(sLotObject_00484850 *object, bool clamp);    // 0x47B480
	void SetSelectedObject_00484850(sLotObject_00484850 *object);         // 0x47B100
	void SetTitle_00484850();                                    // 0x47F0B0
	void Redraw_00484850();                                      // 0x47E060
	void AddNewLotConfigurationObject(int pixelX, int pixelZ, int unused);
};
#pragma code_seg(".text$00484850")
void cSC4WinLotConfigurationEditor_00484850::AddNewLotConfigurationObject(int pixelX, int pixelZ, int unused)
{
	uint32_t objectId;
	GetIdGenerator_00484850()->GetNextId(objectId);
	float x = pixelX * unitsPerPixel;
	float z = pixelZ * unitsPerPixel;
	sLotObject_00484850 *object;
	sObjectBounds_00484850 buildingBounds, floraBounds, propBounds;   // three stack slots in the original
	switch (objectMode)
	{
	case 1:
	{
		if (selectedIds.empty())
			return;
		object = new sLotObject_00484850;
		object->type = 0;
		object->field_0x01 = 0;
		object->orientation = 0;
		object->field_0x03 = 0;
		object->position.Set(x, 0, z);
		object->flags = 0;
		object->ids = selectedIds;
		object->objectId = objectId;
		buildingBounds.maxX = 0.0f;
		buildingBounds.maxZ = 0.0f;
		buildingBounds.minX = 1.0f;
		buildingBounds.minZ = 1.0f;
		objectInfo->GetBuildingBounds(object->ids, buildingBounds);
		object->bounds.Set(object->position.x - buildingBounds.Width() * 0.5f, object->position.z - buildingBounds.Depth() * 0.5f,
			object->position.x + buildingBounds.Width() * 0.5f, object->position.z + buildingBounds.Depth() * 0.5f);
		break;
	}
	case 2:
	{
		if (selectedIds.empty())
			return;
		object = new sLotObject_00484850;
		object->type = 4;
		object->field_0x01 = 0;
		object->orientation = 0;
		object->field_0x03 = 0;
		object->position.Set(x, 0, z);
		object->flags = 0;
		object->ids = selectedIds;
		object->objectId = objectId;
		floraBounds.maxX = 0.0f;
		floraBounds.maxZ = 0.0f;
		floraBounds.minX = 1.0f;
		floraBounds.minZ = 1.0f;
		objectInfo->GetFloraBounds(object->ids, floraBounds);
		object->bounds.Set(object->position.x - floraBounds.Width() * 0.5f, object->position.z - floraBounds.Depth() * 0.5f,
			object->position.x + floraBounds.Width() * 0.5f, object->position.z + floraBounds.Depth() * 0.5f);
		break;
	}
	case 3:
	{
		if (selectedIds.empty())
			return;
		object = new sLotObject_00484850;
		object->type = 1;
		object->field_0x01 = 0;
		object->orientation = 0;
		object->field_0x03 = 0;
		object->position.Set(x, 0, z);
		object->flags = 0;
		object->ids = selectedIds;
		object->objectId = objectId;
		propBounds.maxX = 0.0f;
		propBounds.maxZ = 0.0f;
		propBounds.minX = 1.0f;
		propBounds.minZ = 1.0f;
		objectInfo->GetPropBounds(object->ids, propBounds);
		object->bounds.Set(object->position.x - propBounds.Width() * 0.5f, object->position.z - propBounds.Depth() * 0.5f,
			object->position.x + propBounds.Width() * 0.5f, object->position.z + propBounds.Depth() * 0.5f);
		break;
	}
	case 5:
	{
		if (selectedIds.empty())
			return;
		object = new sLotObject_00484850;
		object->type = 2;
		object->field_0x01 = 0;
		object->orientation = 0;
		object->field_0x03 = 0;
		object->position.Set(x, 0, z);
		object->flags = 0;
		object->ids = selectedIds;
		object->objectId = objectId;
		object->bounds.Set(object->position.x - 8.0f, object->position.z - 8.0f,
			object->position.x + 8.0f, object->position.z + 8.0f);
		break;
	}
	case 4:
	{
		object = new sLotObject_00484850;
		object->type = 7;
		object->field_0x01 = 0;
		object->orientation = 2;
		object->field_0x03 = 0;
		object->position.Set(x, 0, z);
		object->flags = 0;
		object->ids.resize(3);
		object->ids[0] = 0;
		object->ids[1] = 0;
		object->ids[2] = 0x2000000;
		object->ids[3] = 0;   // sic: one past the three elements
		object->objectId = objectId;
		object->bounds.Set(object->position.x - 8.0f, object->position.z - 8.0f,
			object->position.x + 8.0f, object->position.z + 8.0f);
		break;
	}
	case 6:
	case 7:
	{
		object = new sLotObject_00484850;
		object->type = objectMode == 6 ? 5 : 6;
		object->field_0x01 = 0;
		object->orientation = 0;
		object->field_0x03 = 0;
		object->position.Set(x, 0, z);
		object->flags = 0;
		object->ids = selectedIds;
		object->objectId = objectId;
		object->bounds.Set(object->position.x - 8.0f, object->position.z - 8.0f,
			object->position.x + 8.0f, object->position.z + 8.0f);
		break;
	}
	default:
		return;
	}
	ClampToLot_00484850(object, object->type != 4);
	if (object->type == 2)
		lot->objects.push_back(*object);
	else
		lot->objects.insert(lot->objects.begin(), *object);
	SetSelectedObject_00484850(lot->objects.begin());
	delete object;
	modified = true;
	SetTitle_00484850();
	Redraw_00484850();
	InvalidateSelfAndParents();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
