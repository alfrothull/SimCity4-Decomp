// Class and member names are inferred. AsZone_00687CA0() hands the zone part to the visitor without the
// null test that a plain pointer conversion of this would add (the original has none).
#include "gzcom.h"

void *__cdecl operator new[](unsigned int size);
void __cdecl operator delete[](void *block);

class cISCProperty_00687CA0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00687CA0() = 0;
	virtual void vfn_0x10_00687CA0() = 0;
	virtual void vfn_0x14_00687CA0() = 0;
	virtual void vfn_0x18_00687CA0() = 0;
	virtual void vfn_0x1C_00687CA0() = 0;
	virtual void vfn_0x20_00687CA0() = 0;
	virtual void vfn_0x24_00687CA0() = 0;
	virtual void vfn_0x28_00687CA0() = 0;
	virtual void vfn_0x2C_00687CA0() = 0;
	virtual void vfn_0x30_00687CA0() = 0;
	virtual void vfn_0x34_00687CA0() = 0;
	virtual void vfn_0x38_00687CA0() = 0;
	virtual void vfn_0x3C_00687CA0() = 0;
	virtual void vfn_0x40_00687CA0() = 0;
	virtual void vfn_0x44_00687CA0() = 0;
	virtual void vfn_0x48_00687CA0() = 0;
	virtual void vfn_0x4C_00687CA0() = 0;
	virtual void vfn_0x50_00687CA0() = 0;
	virtual void vfn_0x54_00687CA0() = 0;
	virtual void vfn_0x58_00687CA0() = 0;
	virtual void vfn_0x5C_00687CA0() = 0;
	virtual void vfn_0x60_00687CA0() = 0;
	virtual void vfn_0x64_00687CA0() = 0;
	virtual void vfn_0x68_00687CA0() = 0;
	virtual void vfn_0x6C_00687CA0() = 0;
	virtual void vfn_0x70_00687CA0() = 0;
	virtual void vfn_0x74_00687CA0() = 0;
	virtual uint32_t GetTextureIndex() = 0;
};

// Property holder part of the object, 0xD8 bytes.
class cPropertyOwner_00687CA0
{
public:
	virtual void vfn_0x00_00687CA0() = 0;
	virtual void vfn_0x04_00687CA0() = 0;
	virtual void vfn_0x08_00687CA0() = 0;
	virtual void vfn_0x0C_00687CA0() = 0;
	virtual void vfn_0x10_00687CA0() = 0;
	virtual void vfn_0x14_00687CA0() = 0;
	virtual void vfn_0x18_00687CA0() = 0;
	virtual void vfn_0x1C_00687CA0() = 0;
	virtual void vfn_0x20_00687CA0() = 0;
	virtual void vfn_0x24_00687CA0() = 0;
	virtual void vfn_0x28_00687CA0() = 0;
	virtual void vfn_0x2C_00687CA0() = 0;
	virtual void vfn_0x30_00687CA0() = 0;
	virtual void vfn_0x34_00687CA0() = 0;
	virtual void vfn_0x38_00687CA0() = 0;
	virtual void vfn_0x3C_00687CA0() = 0;
	virtual void vfn_0x40_00687CA0() = 0;
	virtual void vfn_0x44_00687CA0() = 0;
	virtual void vfn_0x48_00687CA0() = 0;
	virtual void vfn_0x4C_00687CA0() = 0;
	virtual void vfn_0x50_00687CA0() = 0;
	virtual void vfn_0x54_00687CA0() = 0;
	virtual void vfn_0x58_00687CA0() = 0;
	virtual void vfn_0x5C_00687CA0() = 0;
	virtual void vfn_0x60_00687CA0() = 0;
	virtual void vfn_0x64_00687CA0() = 0;
	virtual void vfn_0x68_00687CA0() = 0;
	virtual void vfn_0x6C_00687CA0() = 0;
	virtual void vfn_0x70_00687CA0() = 0;
	virtual void vfn_0x74_00687CA0() = 0;
	virtual void vfn_0x78_00687CA0() = 0;
	virtual void vfn_0x7C_00687CA0() = 0;
	virtual void vfn_0x80_00687CA0() = 0;
	virtual void vfn_0x84_00687CA0() = 0;
	virtual cIGZUnknown *GetProperty_00687CA0(uint32_t id) = 0;

private:
	uint8_t pad_0x04[0xD4];
};

class cITexturedZone_00687CA0;

class cITextureVisitor_00687CA0
{
public:
	virtual void vfn_0x00_00687CA0() = 0;
	virtual void vfn_0x04_00687CA0() = 0;
	virtual void vfn_0x08_00687CA0() = 0;
	virtual void vfn_0x0C_00687CA0() = 0;
	virtual void vfn_0x10_00687CA0() = 0;
	virtual void vfn_0x14_00687CA0() = 0;
	virtual void Visit(cITexturedZone_00687CA0 *zone) = 0;
};

class cITextureSource_00687CA0
{
public:
	virtual void vfn_0x00_00687CA0() = 0;
	virtual void vfn_0x04_00687CA0() = 0;
	virtual void vfn_0x08_00687CA0() = 0;
	virtual void vfn_0x0C_00687CA0() = 0;
	virtual void vfn_0x10_00687CA0() = 0;
	virtual void vfn_0x14_00687CA0() = 0;
	virtual void vfn_0x18_00687CA0() = 0;
	virtual void AssignTextures(cITextureVisitor_00687CA0 *visitor) = 0;
};

class cITexturedZone_00687CA0
{
public:
	virtual void vfn_0x00_00687CA0() = 0;
	virtual void vfn_0x04_00687CA0() = 0;
	virtual void vfn_0x08_00687CA0() = 0;
	virtual int GetTextureMode_00687CA0() = 0; cITexturedZone_00687CA0 *AsZone_00687CA0() { return this; }
	virtual uint32_t GetTextureCount_00687CA0() = 0;
	virtual void vfn_0x14_00687CA0() = 0;
	virtual void vfn_0x18_00687CA0() = 0;
	virtual void vfn_0x1C_00687CA0() = 0;
	virtual void vfn_0x20_00687CA0() = 0;
	virtual void vfn_0x24_00687CA0() = 0;
	virtual void vfn_0x28_00687CA0() = 0;
	virtual void vfn_0x2C_00687CA0() = 0;
	virtual void vfn_0x30_00687CA0() = 0;
	virtual void vfn_0x34_00687CA0() = 0;
	virtual void SetTexture(uint32_t texture) = 0;
	virtual void vfn_0x3C_00687CA0() = 0;
	virtual void vfn_0x40_00687CA0() = 0;
	virtual void vfn_0x44_00687CA0() = 0;
	virtual void vfn_0x48_00687CA0() = 0;
	virtual void vfn_0x4C_00687CA0() = 0;
	virtual void vfn_0x50_00687CA0() = 0;
	virtual void vfn_0x54_00687CA0() = 0;
	virtual void vfn_0x58_00687CA0() = 0;
	virtual void vfn_0x5C_00687CA0() = 0;
	virtual void vfn_0x60_00687CA0() = 0;
	virtual void vfn_0x64_00687CA0() = 0;
	virtual void vfn_0x68_00687CA0() = 0;
	virtual void vfn_0x6C_00687CA0() = 0;
	virtual void vfn_0x70_00687CA0() = 0;
	virtual void vfn_0x74_00687CA0() = 0;
	virtual void vfn_0x78_00687CA0() = 0;
	virtual void vfn_0x7C_00687CA0() = 0;
	virtual void vfn_0x80_00687CA0() = 0;
	virtual void vfn_0x84_00687CA0() = 0;
	virtual void vfn_0x88_00687CA0() = 0;
	virtual void vfn_0x8C_00687CA0() = 0;
	virtual void vfn_0x90_00687CA0() = 0;
	virtual void vfn_0x94_00687CA0() = 0;
	virtual void vfn_0x98_00687CA0() = 0;
	virtual void vfn_0x9C_00687CA0() = 0;
	virtual void vfn_0xA0_00687CA0() = 0;
	virtual void vfn_0xA4_00687CA0() = 0;
	virtual void vfn_0xA8_00687CA0() = 0;
	virtual void vfn_0xAC_00687CA0() = 0;
	virtual void vfn_0xB0_00687CA0() = 0;
	virtual void vfn_0xB4_00687CA0() = 0;
	virtual void vfn_0xB8_00687CA0() = 0;
	virtual void vfn_0xBC_00687CA0() = 0;
	virtual void vfn_0xC0_00687CA0() = 0;
	virtual void vfn_0xC4_00687CA0() = 0;
	virtual void vfn_0xC8_00687CA0() = 0;
	virtual void vfn_0xCC_00687CA0() = 0;
	virtual void vfn_0xD0_00687CA0() = 0;
	virtual void vfn_0xD4_00687CA0() = 0;
	virtual void vfn_0xD8_00687CA0() = 0;
	virtual void vfn_0xDC_00687CA0() = 0;
	virtual void vfn_0xE0_00687CA0() = 0;
	virtual void vfn_0xE4_00687CA0() = 0;
	virtual void vfn_0xE8_00687CA0() = 0;
	virtual void vfn_0xEC_00687CA0() = 0;
	virtual void vfn_0xF0_00687CA0() = 0;
	virtual void vfn_0xF4_00687CA0() = 0;
	virtual void vfn_0xF8_00687CA0() = 0;
	virtual void vfn_0xFC_00687CA0() = 0;
	virtual void vfn_0x100_00687CA0() = 0;
	virtual void vfn_0x104_00687CA0() = 0;
	virtual void vfn_0x108_00687CA0() = 0;
	virtual void vfn_0x10C_00687CA0() = 0;
	virtual void vfn_0x110_00687CA0() = 0;
	virtual void vfn_0x114_00687CA0() = 0;
	virtual void vfn_0x118_00687CA0() = 0;
	virtual void vfn_0x11C_00687CA0() = 0;
	virtual void vfn_0x120_00687CA0() = 0;
	virtual void vfn_0x124_00687CA0() = 0;
	virtual void vfn_0x128_00687CA0() = 0;
	virtual void vfn_0x12C_00687CA0() = 0;
	virtual void vfn_0x130_00687CA0() = 0;
	virtual void vfn_0x134_00687CA0() = 0;
	virtual void vfn_0x138_00687CA0() = 0;
	virtual void vfn_0x13C_00687CA0() = 0;
	virtual void vfn_0x140_00687CA0() = 0;
	virtual void vfn_0x144_00687CA0() = 0;
	virtual void vfn_0x148_00687CA0() = 0;
	virtual void vfn_0x14C_00687CA0() = 0;
	virtual void vfn_0x150_00687CA0() = 0;
	virtual void vfn_0x154_00687CA0() = 0;
	virtual void vfn_0x158_00687CA0() = 0;
	virtual void vfn_0x15C_00687CA0() = 0;
	virtual void vfn_0x160_00687CA0() = 0;
	virtual void vfn_0x164_00687CA0() = 0;
	virtual void vfn_0x168_00687CA0() = 0;
	virtual void vfn_0x16C_00687CA0() = 0;
	virtual void vfn_0x170_00687CA0() = 0;
	virtual void vfn_0x174_00687CA0() = 0;
	virtual void SetTextures_00687CA0(const uint8_t *textures, uint32_t count) = 0;
};

// The texture part of the occupant; it reads its settings through the property part of the
// complete object, 0xD8 bytes in front of it.
class cTexturedZoneOccupantTextures_00687CA0 : public cITextureSource_00687CA0, public cITexturedZone_00687CA0
{
public:
protected:
	uint8_t pad_0x08[0x20];
	const uint8_t *mTextureMap;
};

class cTexturedZoneOccupant_00687CA0 : public cPropertyOwner_00687CA0, public cTexturedZoneOccupantTextures_00687CA0
{
public:
	virtual void AssignTextures(cITextureVisitor_00687CA0 *visitor);
	uint8_t GetTexture(uint32_t index) const { return mTextureMap[index]; }
};

#pragma code_seg(".text$00687CA0")
void cTexturedZoneOccupant_00687CA0::AssignTextures(cITextureVisitor_00687CA0 *visitor)
{
	cISCProperty_00687CA0 *property = 0;
	if (GetTextureMode_00687CA0() == 2)
	{
		cIGZUnknown *found = GetProperty_00687CA0(0xC7C34B1A);
		if (found && found->QueryInterface(0x412CE496, (void **)&property))
		{
			SetTexture(GetTexture(property->GetTextureIndex()));
			property->Release();
		}
	}
	else
	{
		uint8_t *textures = new uint8_t[GetTextureCount_00687CA0()];
		for (uint8_t i = 0; i < GetTextureCount_00687CA0(); ++i)
		{
			cIGZUnknown *found = GetProperty_00687CA0(0xC7C34B1A + i);
			if (found && found->QueryInterface(0x412CE496, (void **)&property))
			{
				textures[i] = GetTexture(property->GetTextureIndex());
				property->Release();
			}
		}
		SetTextures_00687CA0(textures, GetTextureCount_00687CA0());
		delete[] textures;
	}
	visitor->Visit(AsZone_00687CA0());
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
