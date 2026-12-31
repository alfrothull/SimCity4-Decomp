// flags: o1
#include "gzcom.h"
#include <stddef.h>
#include "cRZCriticalSection.h"

#define SC4_ASSERT_00876180(c) typedef char sc4_assert_[(c) ? 1 : -1]

// the sound manager that owns the buffer (only the slot used here)
class cISndManager_00876180
{
public:
	virtual void vfn_0x00_00876180() = 0;
	virtual void vfn_0x04_00876180() = 0;
	virtual void vfn_0x08_00876180() = 0;
	virtual void vfn_0x0C_00876180() = 0;
	virtual void vfn_0x10_00876180() = 0;
	virtual void vfn_0x14_00876180() = 0;
	virtual void vfn_0x18_00876180() = 0;
	virtual void vfn_0x1C_00876180() = 0;
	virtual void vfn_0x20_00876180() = 0;
	virtual void vfn_0x24_00876180() = 0;
	virtual void vfn_0x28_00876180() = 0;
	virtual void vfn_0x2C_00876180() = 0;
	virtual void vfn_0x30_00876180() = 0;
	virtual void vfn_0x34_00876180() = 0;
	virtual void vfn_0x38_00876180() = 0;
	virtual void vfn_0x3C_00876180() = 0;
	virtual void vfn_0x40_00876180() = 0;
	virtual void vfn_0x44_00876180() = 0;
	virtual bool IsEnabled() = 0;             // +0x48
};

// The sound stream/buffer class with the vtable at 0x00AC2C88. The names are
// inferred from the code.
class cSndBuffer_00876180
{
public:
	virtual void vfn_0x00_00876180() = 0;
	virtual void vfn_0x04_00876180() = 0;
	virtual void vfn_0x08_00876180() = 0;
	virtual void vfn_0x0C_00876180() = 0;
	virtual void vfn_0x10_00876180() = 0;
	virtual void vfn_0x14_00876180() = 0;
	virtual void vfn_0x18_00876180() = 0;
	virtual void vfn_0x1C_00876180() = 0;
	virtual void vfn_0x20_00876180() = 0;
	virtual void vfn_0x24_00876180() = 0;
	virtual void vfn_0x28_00876180() = 0;
	virtual void vfn_0x2C_00876180() = 0;
	virtual void vfn_0x30_00876180() = 0;
	virtual void vfn_0x34_00876180() = 0;
	virtual bool Load();                     // +0x38, 0x00876180
	virtual void vfn_0x3C_00876180() = 0;
	virtual bool HasBuffer_00876180() = 0;            // +0x40, 0x008761F3
	virtual void vfn_0x44_00876180() = 0;
	virtual void vfn_0x48_00876180() = 0;
	virtual void vfn_0x4C_00876180() = 0;
	virtual void vfn_0x50_00876180() = 0;
	virtual void vfn_0x54_00876180() = 0;
	virtual void vfn_0x58_00876180() = 0;
	virtual void vfn_0x5C_00876180() = 0;
	virtual void vfn_0x60_00876180() = 0;
	virtual void vfn_0x64_00876180() = 0;
	virtual void vfn_0x68_00876180() = 0;
	virtual void vfn_0x6C_00876180() = 0;
	virtual void vfn_0x70_00876180() = 0;
	virtual void vfn_0x74_00876180() = 0;
	virtual void vfn_0x78_00876180() = 0;
	virtual void vfn_0x7C_00876180() = 0;
	virtual void vfn_0x80_00876180() = 0;
	virtual void vfn_0x84_00876180() = 0;
	virtual void vfn_0x88_00876180() = 0;
	virtual void vfn_0x8C_00876180() = 0;
	virtual void vfn_0x90_00876180() = 0;
	virtual void vfn_0x94_00876180() = 0;
	virtual void vfn_0x98_00876180() = 0;
	virtual void vfn_0x9C_00876180() = 0;
	virtual void vfn_0xA0_00876180() = 0;
	virtual void vfn_0xA4_00876180() = 0;
	virtual void vfn_0xA8_00876180() = 0;
	virtual bool LoadStatic_00876180() = 0;           // +0xAC, 0x00876504
	virtual bool LoadStream_00876180(bool create) = 0;   // +0xB0, 0x00876C73

	uint8_t pad_0x04[0x45];
	bool isStream;
	uint8_t pad_0x4A[0x1A];
	cRZCriticalSection criticalSection;      // +0x64
	uint8_t pad_0x6C[0x50];
	bool isStreamLoaded;
	uint8_t pad_0xBD[0x13];
	cISndManager_00876180 *manager;                   // +0xD0
};
SC4_ASSERT_00876180(offsetof(cSndBuffer_00876180, manager) == 0xD0);

// Loads the sound data into its DirectSound buffer: LoadStream_00876180() creates and
// fills the stream buffer, LoadStatic_00876180() loads the whole sound. True if it is
// already loaded or sound is off.
#pragma code_seg(".text$00876180")
bool cSndBuffer_00876180::Load()
{
	if (!manager->IsEnabled())
		return true;

	cRZCriticalSectionHolder lock(criticalSection);
	bool hasBuffer = HasBuffer_00876180();
	if (hasBuffer && !isStream)
		return true;
	if (isStream)
	{
		if (isStreamLoaded)
			return true;
		return LoadStream_00876180(true);
	}
	return LoadStatic_00876180();
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
