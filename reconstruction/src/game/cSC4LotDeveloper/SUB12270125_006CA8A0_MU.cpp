#include <vector>
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct cS3DVector3_006CA8A0
{
	float x, y, z;
	cS3DVector3_006CA8A0(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
};
struct cCellRect_006CA8A0 { int left, top, right, bottom; };

class cISC4Occupant_006CA8A0
{
public:
	virtual void vfn_0x00_006CA8A0(); virtual void vfn_0x04_006CA8A0(); virtual void vfn_0x08_006CA8A0(); virtual void vfn_0x0c_006CA8A0();
	virtual void vfn_0x10_006CA8A0(); virtual void vfn_0x14_006CA8A0(); virtual void vfn_0x18_006CA8A0(); virtual void vfn_0x1c_006CA8A0();
	virtual void vfn_0x20_006CA8A0(); virtual void vfn_0x24_006CA8A0(); virtual void vfn_0x28_006CA8A0(); virtual void vfn_0x2c_006CA8A0();
	virtual void vfn_0x30_006CA8A0(); virtual void vfn_0x34_006CA8A0(); virtual void vfn_0x38_006CA8A0();
	virtual void PostOccupantMessage(uint32_t message, uint32_t data);   // +0x3c
	virtual void vfn_0x40_006CA8A0(); virtual void vfn_0x44_006CA8A0(); virtual void vfn_0x48_006CA8A0(); virtual void vfn_0x4c_006CA8A0();
	virtual void vfn_0x50(); virtual void vfn_0x54_006CA8A0(); virtual void vfn_0x58_006CA8A0(); virtual void vfn_0x5c_006CA8A0();
	virtual void vfn_0x60(); virtual void vfn_0x64_006CA8A0(); virtual void vfn_0x68_006CA8A0(); virtual void vfn_0x6c_006CA8A0();
	virtual void vfn_0x70_006CA8A0(); virtual void vfn_0x74_006CA8A0(); virtual void vfn_0x78_006CA8A0(); virtual void vfn_0x7c_006CA8A0();
	virtual bool IsFlagSet(uint32_t flag);   // +0x80
};
class cISC4LotBaseTextureOccupant_006CA8A0
{
public:
	struct LotBaseTextureSpecification_006CA8A0
	{
		uint32_t textureID;
		uint8_t x, z, rotation, mirrored;
		uint8_t pad_0x08[8];
		LotBaseTextureSpecification_006CA8A0();   // 0x5CA770
	};
	virtual void vfn_0x00_006CA8A0(); virtual void vfn_0x04_006CA8A0();
	virtual uint32_t Release();            // +0x08
	virtual cISC4Occupant_006CA8A0 *AsOccupant();   // +0x0c
	virtual void vfn_0x10_006CA8A0(); virtual void vfn_0x14_006CA8A0(); virtual void vfn_0x18_006CA8A0(); virtual void vfn_0x1c_006CA8A0();
	virtual void SetTextureSpecification(const LotBaseTextureSpecification_006CA8A0 *textures, uint32_t count, bool *changed);   // +0x20
};
typedef cISC4LotBaseTextureOccupant_006CA8A0::LotBaseTextureSpecification_006CA8A0 tTexture_006CA8A0;
class cISC4OccupantManager_006CA8A0
{
public:
	virtual void vfn_0x00_006CA8A0(); virtual void vfn_0x04_006CA8A0(); virtual void vfn_0x08_006CA8A0(); virtual void vfn_0x0c_006CA8A0();
	virtual void vfn_0x10_006CA8A0(); virtual void vfn_0x14_006CA8A0(); virtual void vfn_0x18_006CA8A0(); virtual void vfn_0x1c_006CA8A0();
	virtual void vfn_0x20_006CA8A0(); virtual void vfn_0x24_006CA8A0(); virtual void vfn_0x28_006CA8A0(); virtual void vfn_0x2c_006CA8A0();
	virtual void vfn_0x30_006CA8A0(); virtual void vfn_0x34_006CA8A0(); virtual void vfn_0x38_006CA8A0(); virtual void vfn_0x3c_006CA8A0();
	virtual void vfn_0x40_006CA8A0(); virtual void vfn_0x44_006CA8A0(); virtual void vfn_0x48_006CA8A0(); virtual void vfn_0x4c_006CA8A0();
	virtual void vfn_0x50(cISC4Occupant_006CA8A0 *occupant, int);
	virtual void vfn_0x54_006CA8A0(); virtual void vfn_0x58_006CA8A0(); virtual void vfn_0x5c_006CA8A0();
	virtual void vfn_0x60(cISC4Occupant_006CA8A0 *occupant, int);
};
class cISC4Lot_006CA8A0
{
public:
	virtual void vfn_0x00_006CA8A0(); virtual void vfn_0x04_006CA8A0(); virtual void vfn_0x08_006CA8A0(); virtual void vfn_0x0c_006CA8A0();
	virtual void vfn_0x10_006CA8A0(); virtual void vfn_0x14_006CA8A0(); virtual void vfn_0x18_006CA8A0(); virtual void vfn_0x1c_006CA8A0();
	virtual void vfn_0x20_006CA8A0(); virtual void vfn_0x24_006CA8A0(); virtual void vfn_0x28_006CA8A0(); virtual void vfn_0x2c_006CA8A0();
	virtual void vfn_0x30_006CA8A0(); virtual void vfn_0x34_006CA8A0();
	virtual void GetBoundingRect(cCellRect_006CA8A0 &rect) const;   // +0x38
	virtual void vfn_0x3c_006CA8A0(); virtual void vfn_0x40_006CA8A0(); virtual void vfn_0x44_006CA8A0(); virtual void vfn_0x48_006CA8A0();
	virtual void vfn_0x4c_006CA8A0(); virtual void vfn_0x50(); virtual void vfn_0x54_006CA8A0(); virtual void vfn_0x58_006CA8A0();
	virtual void vfn_0x5c_006CA8A0(); virtual void vfn_0x60(); virtual void vfn_0x64_006CA8A0(); virtual void vfn_0x68_006CA8A0();
	virtual void vfn_0x6c_006CA8A0(); virtual void vfn_0x70_006CA8A0(); virtual void vfn_0x74_006CA8A0(); virtual void vfn_0x78_006CA8A0();
	virtual int GetZoneType() const;   // +0x7c
};
struct cSC4LotConfigurationObject_006CA8A0
{
	uint8_t type;      // 2: texture
	uint8_t flags, rotation, mirrored;
	float x, y, z;
	int bounds[4];
	uint32_t foundation, objectID;
	std::vector<uint32_t> ids;   // 0x28
};
class cISC4LotConfiguration_006CA8A0
{
public:
	virtual void vfn_0x00_006CA8A0(); virtual void vfn_0x04_006CA8A0(); virtual void vfn_0x08_006CA8A0(); virtual void vfn_0x0c_006CA8A0();
	virtual void vfn_0x10_006CA8A0(); virtual void vfn_0x14_006CA8A0(); virtual void vfn_0x18_006CA8A0(); virtual void vfn_0x1c_006CA8A0();
	virtual void vfn_0x20_006CA8A0(); virtual void vfn_0x24_006CA8A0(); virtual void vfn_0x28_006CA8A0(); virtual void vfn_0x2c_006CA8A0();
	virtual void vfn_0x30_006CA8A0(); virtual void vfn_0x34_006CA8A0(); virtual void vfn_0x38_006CA8A0(); virtual void vfn_0x3c_006CA8A0();
	virtual void vfn_0x40_006CA8A0(); virtual void vfn_0x44_006CA8A0(); virtual void vfn_0x48_006CA8A0(); virtual void vfn_0x4c_006CA8A0();
	virtual void vfn_0x50(); virtual void vfn_0x54_006CA8A0(); virtual void vfn_0x58_006CA8A0();
	virtual std::vector<cSC4LotConfigurationObject_006CA8A0> *GetLotConfigurationObjectArray();   // +0x5c
};


extern float DAT_00b49aec_006CA8A0;

class cSC4LotDeveloper_006CA8A0
{
public:
	virtual void vfn_0x00_006CA8A0(); virtual void vfn_0x04_006CA8A0(); virtual void vfn_0x08_006CA8A0(); virtual void vfn_0x0c_006CA8A0();
	virtual void vfn_0x10_006CA8A0(); virtual void vfn_0x14_006CA8A0(); virtual void vfn_0x18_006CA8A0(); virtual void vfn_0x1c_006CA8A0();
	virtual void vfn_0x20_006CA8A0(); virtual void vfn_0x24_006CA8A0(); virtual void vfn_0x28_006CA8A0(); virtual void vfn_0x2c_006CA8A0();
	virtual void vfn_0x30_006CA8A0(); virtual void vfn_0x34_006CA8A0(); virtual void vfn_0x38_006CA8A0(); virtual void vfn_0x3c_006CA8A0();
	virtual void vfn_0x40_006CA8A0(); virtual void vfn_0x44_006CA8A0(); virtual void vfn_0x48_006CA8A0(); virtual void vfn_0x4c_006CA8A0();
	virtual void vfn_0x50(); virtual void vfn_0x54_006CA8A0(); virtual void vfn_0x58_006CA8A0(); virtual void vfn_0x5c_006CA8A0();
	virtual void vfn_0x60(); virtual void vfn_0x64_006CA8A0(); virtual void vfn_0x68_006CA8A0(); virtual void vfn_0x6c_006CA8A0();
	virtual void vfn_0x70_006CA8A0(); virtual void vfn_0x74_006CA8A0(); virtual void vfn_0x78_006CA8A0(); virtual void vfn_0x7c_006CA8A0();
	virtual void vfn_0x80_006CA8A0(); virtual void vfn_0x84_006CA8A0(); virtual void vfn_0x88_006CA8A0(); virtual void vfn_0x8c_006CA8A0();
	virtual void vfn_0x90_006CA8A0(); virtual void vfn_0x94_006CA8A0(); virtual void vfn_0x98_006CA8A0();
	virtual bool GetPositionForLotConfigurationObject_006CA8A0(cISC4Lot_006CA8A0 *lot, cISC4LotConfiguration_006CA8A0 *configuration,
		const cSC4LotConfigurationObject_006CA8A0 &object, cS3DVector3_006CA8A0 &position, uint32_t &rotation);   // +0x9c
	virtual void GetPositionForBuilding_006CA8A0();   // +0xa0
	virtual bool GetLotBaseTextureOccupant_006CA8A0(cISC4Lot_006CA8A0 *lot, cISC4LotBaseTextureOccupant_006CA8A0 **occupant, bool create);   // +0xa4
	virtual void GetBoundaryLotTexture_006CA8A0();    // +0xa8
	virtual void SetEmptyLotBaseTexture_006CA8A0(cISC4Lot_006CA8A0 *lot);   // +0xac
	virtual void SetNormalLotBaseTexture(cISC4Lot_006CA8A0 *lot, cISC4LotConfiguration_006CA8A0 *configuration, bool);   // +0xb0

	uint32_t PickTexture_006CA8A0(cISC4Lot_006CA8A0 *lot, const std::vector<uint32_t> &ids);   // 0x6C60C0, name inferred

	char pad_0x04[0x24];
	cISC4OccupantManager_006CA8A0 *occupantManager;   // 0x28
	char pad_0x2c[0x20];
	uint32_t cityCellsZ, cityCellsX;         // 0x4c, 0x50
	char pad_0x54[8];
	bool forceEmptyLotBaseTextures;          // 0x5c
};
#pragma code_seg(".text$006CA8A0")
// Collects the base textures of the lot configuration and hands them to the lot's base texture occupant.
void cSC4LotDeveloper_006CA8A0::SetNormalLotBaseTexture(cISC4Lot_006CA8A0 *lot, cISC4LotConfiguration_006CA8A0 *configuration, bool)
{
	if (!lot || !configuration)
		return;
	if (forceEmptyLotBaseTextures)
	{
		switch (lot->GetZoneType())
		{
		case 0:
		case 11:
		case 12:
		case 15:
			break;
		default:
			SetEmptyLotBaseTexture_006CA8A0(lot);
			return;
		}
	}
	std::vector<tTexture_006CA8A0> textures;
	cCellRect_006CA8A0 bounds;
	lot->GetBoundingRect(bounds);
	std::vector<cSC4LotConfigurationObject_006CA8A0> *objects = configuration->GetLotConfigurationObjectArray();
	if (!objects)
		return;
	int count = objects->size();
	for (int i = 0; i < count; i++)
	{
		const cSC4LotConfigurationObject_006CA8A0 &object = (*objects)[i];
		if (object.type == 2)
		{
			cS3DVector3_006CA8A0 position(DAT_00b49aec_006CA8A0, DAT_00b49aec_006CA8A0, DAT_00b49aec_006CA8A0);
			uint32_t rotation;
			uint32_t textureID = 0;
			GetPositionForLotConfigurationObject_006CA8A0(lot, configuration, object, position, rotation);
			bool found = false;
			if (!object.ids.empty())
			{
				if (object.ids[0] == 0)
					found = true;
				else
				{
					textureID = PickTexture_006CA8A0(lot, object.ids);
					found = textureID != 0;
				}
			}
			if (found)
			{
				tTexture_006CA8A0 texture;
				texture.textureID = textureID;
				texture.x = (uint8_t)(position.x * 0.0625f);
				texture.z = (uint8_t)(position.z * 0.0625f);
				texture.rotation = (uint8_t)rotation;
				texture.mirrored = object.mirrored;
				if (texture.x < cityCellsX && texture.z < cityCellsZ)
					textures.push_back(texture);
			}
		}
	}
	if (!textures.empty())
	{
		cISC4LotBaseTextureOccupant_006CA8A0 *textureOccupant;
		if (GetLotBaseTextureOccupant_006CA8A0(lot, &textureOccupant, true))
		{
			textureOccupant->SetTextureSpecification(&textures[0], textures.size(), 0);
			cISC4Occupant_006CA8A0 *occupant = textureOccupant->AsOccupant();
			if (occupant->IsFlagSet(1))
			{
				occupantManager->vfn_0x60(occupant, 0);
				occupant->PostOccupantMessage(0x99ef1145, 0);
			}
			else
				occupantManager->vfn_0x50(occupant, 0);
			textureOccupant->Release();
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
