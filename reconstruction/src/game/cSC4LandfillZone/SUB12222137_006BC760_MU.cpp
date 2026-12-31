#include "cGZPersistResourceKey.h"
#include "cS3DVector3.h"
#include "cIGZPersistResourceManager.h"
#include "cISC4City.h"
#include "cISC4OccupantManager.h"
#include "cISCPropertyHolder.h"
#include "cISTETerrain.h"

class cISC4Occupant_006BC760;
class cSC4OccupantBase_006BC760
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual cISC4Occupant_006BC760 *AsOccupant();   // +0x14
};
class cISC4Occupant_006BC760
{
public:
	virtual void vfn_0x00_006BC760(); virtual void vfn_0x04_006BC760(); virtual void vfn_0x08_006BC760(); virtual void vfn_0x0c_006BC760();
	virtual void vfn_0x10_006BC760(); virtual void vfn_0x14_006BC760(); virtual void vfn_0x18_006BC760(); virtual void vfn_0x1c_006BC760();
	virtual void vfn_0x20_006BC760();
	virtual void SetPosition(const cS3DVector3 *position);   // +0x24
	virtual void vfn_0x28_006BC760(); virtual void vfn_0x2c_006BC760();
	virtual void SetRemovalFlags(int mode);                    // +0x30
	virtual void vfn_0x34_006BC760(); virtual void vfn_0x38_006BC760(); virtual void vfn_0x3c_006BC760(); virtual void vfn_0x40_006BC760();
	virtual void vfn_0x44_006BC760(); virtual void vfn_0x48_006BC760(); virtual void vfn_0x4c_006BC760(); virtual void vfn_0x50_006BC760();
	virtual void vfn_0x54_006BC760(); virtual void vfn_0x58_006BC760(); virtual void vfn_0x5c_006BC760(); virtual void vfn_0x60_006BC760();
	virtual void vfn_0x64_006BC760(); virtual void vfn_0x68_006BC760(); virtual void vfn_0x6c_006BC760(); virtual void vfn_0x70_006BC760();
	virtual void SetFlag(int flags);                // +0x74
	char pad_0x04[0x1c - 4];
};
class cIPropertyOwner_006BC760
{
public:
	virtual void vfn_0x00_006BC760(); virtual void vfn_0x04_006BC760(); virtual void vfn_0x08_006BC760();
	virtual void SetPropertyHolder(cISCPropertyHolder *holder);   // +0x0c
	char pad_0x04[0x44 - 4];
};
class cSC4LandfillOccupant_006BC760 : public cSC4OccupantBase_006BC760, public cISC4Occupant_006BC760, public cIPropertyOwner_006BC760
{
public:
	cSC4LandfillOccupant_006BC760(int texture, int rotation);   // 0x00477270
	void *operator new(unsigned size);                 // 0x00477320
	bool isEmpty;                                      // +0x64
};
extern cIGZPersistResourceManager *gResourceManager_006BC760;   // 0x00B43CA8
extern int gEmptyLandfillTexture_006BC760;                      // 0x00B0D2D4

class cISC4LotManager_006BC760 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_006BC760(); virtual void vfn_0x10_006BC760(); virtual void vfn_0x14_006BC760(); virtual void vfn_0x18_006BC760();
	virtual void vfn_0x1c_006BC760(); virtual void vfn_0x20_006BC760(); virtual void vfn_0x24_006BC760(); virtual void vfn_0x28_006BC760();
	virtual void vfn_0x2c_006BC760(); virtual void vfn_0x30_006BC760(); virtual void vfn_0x34_006BC760(); virtual void vfn_0x38_006BC760();
	virtual void vfn_0x3c_006BC760(); virtual void vfn_0x40_006BC760(); virtual void vfn_0x44_006BC760(); virtual void vfn_0x48_006BC760();
	virtual void vfn_0x4c_006BC760(); virtual void vfn_0x50_006BC760(); virtual void vfn_0x54_006BC760(); virtual void vfn_0x58_006BC760();
	virtual void vfn_0x5c_006BC760(); virtual void vfn_0x60_006BC760(); virtual void vfn_0x64_006BC760(); virtual void vfn_0x68_006BC760();
	virtual void vfn_0x6c_006BC760(); virtual void vfn_0x70_006BC760(); virtual void vfn_0x74_006BC760(); virtual void vfn_0x78_006BC760();
	virtual void vfn_0x7c_006BC760(); virtual void vfn_0x80_006BC760(); virtual void vfn_0x84_006BC760(); virtual void vfn_0x88_006BC760();
	virtual void vfn_0x8c_006BC760(); virtual void vfn_0x90_006BC760(); virtual void vfn_0x94_006BC760(); virtual void vfn_0x98_006BC760();
	virtual void vfn_0x9c_006BC760(); virtual void vfn_0xa0_006BC760(); virtual void vfn_0xa4_006BC760(); virtual void vfn_0xa8_006BC760();
	virtual void vfn_0xac_006BC760(); virtual void vfn_0xb0_006BC760(); virtual void vfn_0xb4_006BC760(); virtual void vfn_0xb8_006BC760();
	virtual void vfn_0xbc_006BC760(); virtual void vfn_0xc0_006BC760(); virtual void vfn_0xc4_006BC760();
	virtual void SetCellFilled(int cellX, int cellZ, int filled);   // +0xc8
};

class cSC4LandfillZone_006BC760
{
public:
	bool CreateLandfillOccupant(int cellX, int cellZ, int texture, int rotation);
	void RemoveLandfillTile_006BC760(int cellX, int cellZ);   // 0x006BC630
	void MarkCellEmpty_006BC760(int cellX, int cellZ);        // 0x006BA470
	char pad_0x00[0x5c];
	cISC4City *city;                         // +0x5c
	cISTETerrain *terrain;                   // +0x60
	cISC4LotManager_006BC760 *lotManager;             // +0x64
	cISC4OccupantManager *occupantManager;   // +0x68
};

#pragma code_seg(".text$006BC760")
bool cSC4LandfillZone_006BC760::CreateLandfillOccupant(int cellX, int cellZ, int texture, int rotation)
{
	bool result;
	cSC4LandfillOccupant_006BC760 *occupant = 0;
	RemoveLandfillTile_006BC760(cellX, cellZ);
	if (texture == gEmptyLandfillTexture_006BC760)
	{
		cIGZUnknown *existing = 0;
		if (occupantManager->GetFirstOccupantByStandardCityCell(reinterpret_cast<cISC4Occupant *&>(existing), cellX, cellZ, 0x497f6d9d))
		{
			existing->Release();
			result = true;
		}
		else
		{
			MarkCellEmpty_006BC760(cellX, cellZ);
			result = true;
		}
	}
	else
	{
		cISCPropertyHolder *exemplar = 0;
		cGZPersistResourceKey key;
		key.type = 0x6534284a;
		key.group = 0x7bddf1c;
		key.instance = texture;
		gResourceManager_006BC760->GetResource(key, 0xa52160f5, (void **)&exemplar, 0, 0);
		if (exemplar)
		{
			occupant = new cSC4LandfillOccupant_006BC760(texture, rotation);
			occupant->AddRef();
			occupant->SetPropertyHolder(exemplar);
			occupant->SetFlag(4);
			if (gEmptyLandfillTexture_006BC760 != texture)
			{
				occupant->SetRemovalFlags(2);
				lotManager->SetCellFilled(cellX, cellZ, 1);
				occupant->isEmpty = false;
			}
			else
			{
				occupant->SetRemovalFlags(1);
				lotManager->SetCellFilled(cellX, cellZ, 0);
				occupant->isEmpty = true;
				MarkCellEmpty_006BC760(cellX, cellZ);
			}
			cS3DVector3 position;
			city->CellCenterToPosition(cellX, cellZ, position.x, position.z);
			position.y = terrain->GetAltitude(position.x, position.z);
			occupant->SetPosition(&position);
			occupant->Init();
			occupant->Release();
			exemplar->Release();
		}
		result = occupantManager->InsertOccupant(reinterpret_cast<cISC4Occupant *>(occupant->AsOccupant()), 0);
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
