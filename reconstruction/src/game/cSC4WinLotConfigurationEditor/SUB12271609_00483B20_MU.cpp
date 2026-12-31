// cSC4WinLotConfigurationEditor_00483B20: starts an empty lot named "New Lot" (method names from the class tables and the Mac symbols; slot 155 of the vtable).
#include <string.h>
#include <string>
#include "cRZString.h"
#include "cGZPersistResourceKey.h"
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

#include "cRZAutoRefCount.h"

// The configuration of the lot being edited.
class cSC4LotConfiguration_00483B20 : public cIGZUnknown
{
public:
	cSC4LotConfiguration_00483B20();   // 0x004797A0
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	int field_0x04;
	int field_0x08;
	cRZString mName;             // +0x0c
	uint8_t mWidth, mDepth;      // +0x20, in tiles
	char pad_0x22[0x30 - 0x22];
	float field_0x30;
	float field_0x34;
	float field_0x38;
	char pad_0x3c[0x42 - 0x3c];
	bool field_0x42;
	char pad_0x43[0xc0 - 0x43];
};

class cSC4WinLotConfigurationEditor_00483B20
{
public:
	bool CreateNewLotConfiguration();
private:
	void SetTitle_00483B20();              // 0x0047F0B0
	char pad_0x00[0x12c];
	bool mModified;                  // +0x12c
	char pad_0x12d[0x164 - 0x12d];
	// +0x164 to +0x187 is one record: 0x00485390 copies it whole and 0x004852A0 takes the address of the key
	uint32_t field_0x164;
	cGZPersistResourceKey mFileKey;  // +0x168
	cRZString mFileName;             // +0x174
	cIGZUnknown *field_0x188;
	cIGZUnknown *field_0x18c;
	cRZAutoRefCount<cSC4LotConfiguration_00483B20> mLot;   // +0x190
};

#pragma code_seg(".text$00483B20")
bool cSC4WinLotConfigurationEditor_00483B20::CreateNewLotConfiguration()
{
	field_0x164 = 0;
	mFileKey = cGZPersistResourceKey(0, 0, 0);
	mFileName.erase();
	if (field_0x188)
	{
		field_0x188->Release();
		field_0x188 = 0;
	}
	if (field_0x18c)
	{
		field_0x18c->Release();
		field_0x18c = 0;
	}
	mLot = new cSC4LotConfiguration_00483B20;
	mLot->field_0x08 = 0;
	mLot->mName = "New Lot";
	mLot->mWidth = 1;
	mLot->mDepth = 1;
	mLot->field_0x38 = 5.0f;
	mLot->field_0x30 = 90.0f;
	mLot->field_0x34 = 0.0f;
	mLot->field_0x42 = false;
	mModified = false;
	SetTitle_00483B20();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
