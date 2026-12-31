#include <map>
#include "cRZRandom.h"
#include "cS3DMatrix3.h"
#define SLOT_00749310(n) virtual void vfn_0x##n();
#define SLOT4_00749310(n) SLOT_00749310(n##0) SLOT_00749310(n##4) SLOT_00749310(n##8) SLOT_00749310(n##c)

inline void SetColumn(cS3DMatrix3 &matrix, int i, float x, float y, float z) { matrix.rows[0][i] = x; matrix.rows[1][i] = y; matrix.rows[2][i] = z; }
struct cS3DTransform_00749310
{
	unsigned char changeCount;
	unsigned char changeFlags;
	cS3DMatrix3 rotation;                               // +0x04
	cS3DVector3 position;                               // +0x28
	float scale;                                        // +0x34
	// codegen-only: __forceinline as in the integrated transform classes, plain form tested (stays a call, 0.216)
	__forceinline cS3DTransform_00749310()
	{
		SetColumn(rotation, 0, 1.0f, 0.0f, 0.0f);
		SetColumn(rotation, 1, 0.0f, 1.0f, 0.0f);
		SetColumn(rotation, 2, 0.0f, 0.0f, 1.0f);
		scale = 1.0f;
		position.Set(0.0f, 0.0f, 0.0f);
		changeFlags = 0;
		changeCount = 0;
	}
	void SetPosition(const cS3DVector3 &newPosition) { position.Set(newPosition.x, newPosition.y, newPosition.z); changeFlags |= 1; ++changeCount; }
};
class cISTEProp_00749310
{
public:
	SLOT_00749310(00) SLOT_00749310(04)
	virtual unsigned int Release();                     // +0x08
	virtual void vfn_0x0c(int value);
	SLOT4_00749310(1)
	virtual void SetTransform(const cS3DTransform_00749310 &transform);   // +0x20
};
class cISTEPropManager_00749310
{
public:
	SLOT4_00749310(0) SLOT_00749310(10) SLOT_00749310(14)
	virtual bool CreateProp(unsigned int groupId, unsigned int instanceId, cISTEProp_00749310 **prop);   // +0x18
};
struct cFloraType_00749310
{
	char pad_0x00[0x28];
	unsigned char finalStage;                           // +0x28
	char pad_0x29[3];
	unsigned int maxPerCell;                            // +0x2c
	char pad_0x30[8];
	unsigned int groupId, instanceId;                   // +0x38
};
struct cFloraState_00749310
{
	char pad_0x00[0x14];
	unsigned char stage;                                // +0x14
	char pad_0x15[0xb];
	cFloraType_00749310 *type;                                   // +0x20
};
extern cRZRandom gFloraRandom_00749310;                          // 0xB4BC78
typedef std::map<unsigned int, unsigned int> tCellCountMap_00749310;

class cSTETerrain_00749310
{
public:
	SLOT4_00749310(0) SLOT4_00749310(1) SLOT4_00749310(2) SLOT_00749310(30)
	virtual float GetAltitude_00749310(float x, float z);        // +0x34
	bool AddFloraToCell(unsigned int cellIndex, cFloraState_00749310 *flora);
	char pad_0x04[0x34];
	unsigned int cellCountX;                            // +0x38
	char pad_0x3c[0x14];
	float sizeX, sizeZ;                                 // +0x50
	char pad_0x58[0x24];
	float seaLevel;                                     // +0x7c
	char pad_0x80[0x7c];
	cISTEPropManager_00749310 *propManager;                      // +0xfc
	char pad_0x100[0xd4];
	tCellCountMap_00749310 floraPerCell;                         // +0x1d4
};
static const float kCellSize = 16.0f;
#pragma code_seg(".text$00749310")
// creates a prop at a random point of the cell when the cell still has room for this type of flora
bool cSTETerrain_00749310::AddFloraToCell(unsigned int cellIndex, cFloraState_00749310 *flora)
{
	if (!flora->type || flora->stage == flora->type->finalStage)
		return false;
	unsigned int x = cellIndex % cellCountX;
	unsigned int z = cellIndex / cellCountX;
	unsigned int key = z * cellCountX + x;
	cISTEProp_00749310 *prop;
	unsigned int *count;
	tCellCountMap_00749310::iterator it = floraPerCell.find(key);
	if (it != floraPerCell.end())
		count = &it->second;
	else
		count = &floraPerCell.insert(tCellCountMap_00749310::value_type(key, 0)).first->second;
	if (*count <= flora->type->maxPerCell)
	{
		if (propManager->CreateProp(flora->type->groupId, flora->type->instanceId, &prop))
		{
			float minX = static_cast<int>(x) * kCellSize;
			++*count;
			cS3DTransform_00749310 transform;
			float minZ = static_cast<int>(z) * kCellSize;
			float maxX = minX + kCellSize;
			float maxZ = minZ + kCellSize;
			if (maxX > sizeX)
				maxX = sizeX;
			if (maxZ > sizeZ)
				maxZ = sizeZ;
			cS3DVector3 position;
			position.x = static_cast<float>(gFloraRandom_00749310.RandomDoubleRangeUniform(minX, maxX));
			position.z = static_cast<float>(gFloraRandom_00749310.RandomDoubleRangeUniform(minZ, maxZ));
			position.y = GetAltitude_00749310(position.x, position.z);
			if (position.y < seaLevel)
				position.y = seaLevel;
			transform.SetPosition(position);
			prop->SetTransform(transform);
			prop->vfn_0x0c(0);
			prop->Release();
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
