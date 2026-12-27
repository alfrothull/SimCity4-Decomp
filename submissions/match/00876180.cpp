// flags: o1
#include "gzcom.h"
#include <stddef.h>

#define SC4_ASSERT(c) typedef char sc4_assert_[(c) ? 1 : -1]

class cRZCriticalSection
{
public:
	virtual ~cRZCriticalSection();
	virtual uint32_t Lock();
	virtual uint32_t Unlock();
private:
	void *platformData;
};
class cRZCriticalSectionHolder
{
public:
	cRZCriticalSectionHolder(cRZCriticalSection &cs);
	~cRZCriticalSectionHolder() { cs->Unlock(); }
private:
	const void *vtable;
	cRZCriticalSection *cs;
};
// the sound manager that owns the buffer (only the slot used here)
class cISndManager
{
public:
	virtual void vfn_0x00() = 0;
	virtual void vfn_0x04() = 0;
	virtual void vfn_0x08() = 0;
	virtual void vfn_0x0C() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1C() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2C() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void vfn_0x38() = 0;
	virtual void vfn_0x3C() = 0;
	virtual void vfn_0x40() = 0;
	virtual void vfn_0x44() = 0;
	virtual bool IsEnabled() = 0;             // +0x48
};

// The sound stream/buffer class with the vtable at 0x00AC2C88. The names are
// inferred from the code.
class cSndBuffer
{
public:
	virtual void vfn_0x00() = 0;
	virtual void vfn_0x04() = 0;
	virtual void vfn_0x08() = 0;
	virtual void vfn_0x0C() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1C() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2C() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual bool Load();                     // +0x38, 0x00876180
	virtual void vfn_0x3C() = 0;
	virtual bool HasBuffer() = 0;            // +0x40, 0x008761F3
	virtual void vfn_0x44() = 0;
	virtual void vfn_0x48() = 0;
	virtual void vfn_0x4C() = 0;
	virtual void vfn_0x50() = 0;
	virtual void vfn_0x54() = 0;
	virtual void vfn_0x58() = 0;
	virtual void vfn_0x5C() = 0;
	virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0;
	virtual void vfn_0x68() = 0;
	virtual void vfn_0x6C() = 0;
	virtual void vfn_0x70() = 0;
	virtual void vfn_0x74() = 0;
	virtual void vfn_0x78() = 0;
	virtual void vfn_0x7C() = 0;
	virtual void vfn_0x80() = 0;
	virtual void vfn_0x84() = 0;
	virtual void vfn_0x88() = 0;
	virtual void vfn_0x8C() = 0;
	virtual void vfn_0x90() = 0;
	virtual void vfn_0x94() = 0;
	virtual void vfn_0x98() = 0;
	virtual void vfn_0x9C() = 0;
	virtual void vfn_0xA0() = 0;
	virtual void vfn_0xA4() = 0;
	virtual void vfn_0xA8() = 0;
	virtual bool LoadStatic() = 0;           // +0xAC, 0x00876504
	virtual bool LoadStream(bool create) = 0;   // +0xB0, 0x00876C73

	uint8_t pad_0x04[0x45];
	bool isStream;
	uint8_t pad_0x4A[0x1A];
	cRZCriticalSection criticalSection;      // +0x64
	uint8_t pad_0x6C[0x50];
	bool isStreamLoaded;
	uint8_t pad_0xBD[0x13];
	cISndManager *manager;                   // +0xD0
};
SC4_ASSERT(offsetof(cSndBuffer, manager) == 0xD0);

// Loads the sound data into its DirectSound buffer: LoadStream() creates and
// fills the stream buffer, LoadStatic() loads the whole sound. True if it is
// already loaded or sound is off.
#pragma code_seg(".text$00876180")
bool cSndBuffer::Load()
{
	if (!manager->IsEnabled())
		return true;

	cRZCriticalSectionHolder lock(criticalSection);
	bool hasBuffer = HasBuffer();
	if (hasBuffer && !isStream)
		return true;
	if (isStream)
	{
		if (isStreamLoaded)
			return true;
		return LoadStream(true);
	}
	return LoadStatic();
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
