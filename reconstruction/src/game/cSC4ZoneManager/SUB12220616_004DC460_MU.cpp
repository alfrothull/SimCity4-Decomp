#include "cIGZVariant.h"
#include "cGZPersistResourceKey.h"
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
#define SLOT_004DC460(n) virtual void vfn_##n();
#define SLOT4_004DC460(n) SLOT_004DC460(n##0) SLOT_004DC460(n##4) SLOT_004DC460(n##8) SLOT_004DC460(n##c)
class cISCProperty_004DC460
{
public:
	SLOT4_004DC460(0x0) SLOT_004DC460(0x10)
	virtual cIGZVariant *GetPropertyValue();           // +0x14
};
class cISCPropertyHolder_004DC460
{
public:
	SLOT4_004DC460(0x0) SLOT4_004DC460(0x1) SLOT_004DC460(0x20)
	virtual cISCProperty_004DC460 *GetProperty(uint32_t id);    // +0x24
};
class cISCResExemplar_004DC460
{
public:
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();                        // +0x08
	SLOT_004DC460(0xc) SLOT_004DC460(0x10) SLOT_004DC460(0x14) SLOT_004DC460(0x18)
	virtual cISCPropertyHolder_004DC460 *AsISCPropertyHolder();       // +0x1c
};
class cIGZPersistResourceManager_004DC460
{
public:
	SLOT_004DC460(0x0) SLOT_004DC460(0x4) SLOT_004DC460(0x8)
	virtual bool GetResource(const cGZPersistResourceKey &key, uint32_t riid, void **resource, uint32_t unknown, void *factory);   // +0x0c
};
extern cIGZPersistResourceManager_004DC460 *gResourceManager_004DC460;                   // 0xB43CA8
bool GetPropertyValue(cISCPropertyHolder_004DC460 *holder, uint32_t id, uint8_t &value);   // 0x5FD3C0 (0x5FD390 is the one for bool)
class cSC4ZoneManager_004DC460
{
public:
	char pad_0x000[0x11c];
	uint32_t field_0x11c[16];
	uint32_t field_0x15c[16];
	float field_0x19c[16];
	int field_0x1dc;
	__int64 field_0x1e0[16];
	__int64 field_0x260[16];
	int field_0x2e0[16];
	int field_0x320[16];
	uint8_t field_0x360;
	uint8_t field_0x361;
	void ReadSimulatorTunableValues();
};
#pragma code_seg(".text$004DC460")
void cSC4ZoneManager_004DC460::ReadSimulatorTunableValues()
{
	for (int zone = 0; zone < 16; ++zone)
	{
		field_0x1e0[zone] = 0;
		field_0x260[zone] = 0;
	}
	cISCResExemplar_004DC460 *exemplar;
	if (gResourceManager_004DC460->GetResource(cGZPersistResourceKey(0x6534284a, 0xe7e2c2db, 0xe9482490), 0xa52160f5,
	                                  reinterpret_cast<void **>(&exemplar), 0, 0))
	{
		cISCPropertyHolder_004DC460 *holder = exemplar->AsISCPropertyHolder();
		if (cISCProperty_004DC460 *property = holder->GetProperty(0xe94825b2))
		{
			const int32_t *values = property->GetPropertyValue()->RefSint32();
			for (int i = 0; i < 16; ++i)
				field_0x11c[i] = values[i];
		}
		if (cISCProperty_004DC460 *property = holder->GetProperty(0xe94825b3))
		{
			const int32_t *values = property->GetPropertyValue()->RefSint32();
			for (int i = 0; i < 16; ++i)
				field_0x15c[i] = values[i];
		}
		if (cISCProperty_004DC460 *property = holder->GetProperty(0xe94825b9))
		{
			const float *values = property->GetPropertyValue()->RefFloat32();
			for (int i = 0; i < 16; ++i)
				field_0x19c[i] = values[i];
		}
		if (cISCProperty_004DC460 *property = holder->GetProperty(0xe94825b4))
		{
			const __int64 *values = property->GetPropertyValue()->RefSint64();
			for (int i = 0; i < 16; ++i)
				field_0x1e0[i] = values[i];
		}
		if (cISCProperty_004DC460 *property = holder->GetProperty(0xe94825b5))
		{
			const __int64 *values = property->GetPropertyValue()->RefSint64();
			for (int i = 0; i < 16; ++i)
				field_0x260[i] = values[i];
		}
		if (cISCProperty_004DC460 *property = holder->GetProperty(0xe94825b6))
		{
			const uint32_t *values = property->GetPropertyValue()->RefUint32();
			for (int i = 0; i < 16; ++i)
				field_0x2e0[i] = values[i];
		}
		GetPropertyValue(holder, 0xe94825b7, field_0x360);
		field_0x361 = field_0x360;
		if (cISCProperty_004DC460 *property = holder->GetProperty(0xe94825b8))
		{
			const uint32_t *values = property->GetPropertyValue()->RefUint32();
			for (int i = 0; i < 16; ++i)
				field_0x320[i] = values[i];
		}
		exemplar->Release();
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
