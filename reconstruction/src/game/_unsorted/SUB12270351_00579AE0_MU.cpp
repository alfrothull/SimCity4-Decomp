#include "cRZUnknown.h"

void *__cdecl operator new(unsigned int size);   // 0x005E55E0

class cIGZMessage2_00579AE0;
class cIGZMessageTarget2_00579AE0 : public cIGZUnknown
{
public:
	virtual bool DoMessage(cIGZMessage2_00579AE0 *message);
};

// +0x08 of every disaster manager (vtable 0x00A9E2F4)
class cISC4DisasterManager_00579AE0 : public cIGZUnknown
{
public:
	virtual bool Init();
	virtual void vfn_0x10_00579AE0();
	virtual void vfn_0x14_00579AE0();
	virtual bool AttemptDisasterStart_00579AE0(int x, int z);
	virtual void vfn_0x1c_00579AE0();
	virtual void vfn_0x20_00579AE0();
	virtual void vfn_0x24_00579AE0();
	virtual void vfn_0x28_00579AE0();
	virtual void vfn_0x2c_00579AE0();
};

class cSC4DisasterManager_00579AE0 : public cRZUnknown, public cISC4DisasterManager_00579AE0, public cIGZMessageTarget2_00579AE0
{
public:
	cSC4DisasterManager_00579AE0();   // 0x00578160
	virtual ~cSC4DisasterManager_00579AE0();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x18_00579AE0();
	virtual void vfn_0x1C_00579AE0();
	virtual bool Init();
	virtual void vfn_0x10_00579AE0();
	virtual void vfn_0x20_00579AE0();
	virtual void vfn_0x24_00579AE0();
	virtual void vfn_0x28_00579AE0();
	virtual void vfn_0x2c_00579AE0();
	virtual bool DoMessage(cIGZMessage2_00579AE0 *message);

private:
	bool field_0x10;
	void *list_0x14;
	bool field_0x18;
	void *list_0x1c;
	void *list_0x20;
};

class cISC4Occupant_00579AE0;
class cISC4DisasterInstance_00579AE0;

class cISC4DisasterManagerFire_00579AE0 : public cIGZUnknown
{
public:
	virtual cISC4DisasterManager_00579AE0 *AsISC4DisasterManager_00579AE0() = 0;
	virtual bool IgniteOccupant_00579AE0(cISC4Occupant_00579AE0 *occupant) = 0;
	virtual bool IgniteCell_00579AE0(unsigned long x, unsigned long z, bool, bool, unsigned long) = 0;
	virtual bool ExtinguishCell_00579AE0(unsigned long x, unsigned long z, int) = 0;
	virtual bool QuickBurnCell_00579AE0(unsigned long x, unsigned long z) = 0;
	virtual bool IgniteCellRadius_00579AE0(unsigned long x, unsigned long z, unsigned long, unsigned long) = 0;
	virtual void SetCause_00579AE0(unsigned long cause) = 0;
	virtual unsigned long GetCause_00579AE0() = 0;
	virtual cISC4DisasterInstance_00579AE0 *GetFireInstance_00579AE0() = 0;
};

// Base at +0x28: its destructor (0x00579570) clears the instance pointer.
template <class T> class cSingleton_00579AE0
{
public:
	cSingleton_00579AE0() { sInstance = static_cast<T *>(this); }
	virtual ~cSingleton_00579AE0() { sInstance = 0; }

	static T *sInstance;
};

class cSC4DisasterManagerFire_00579AE0 : public cSC4DisasterManager_00579AE0, public cISC4DisasterManagerFire_00579AE0,
	public cSingleton_00579AE0<cSC4DisasterManagerFire_00579AE0>
{
public:
	virtual ~cSC4DisasterManagerFire_00579AE0();   // 0x00579B40
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x18_00579AE0();
	virtual void vfn_0x1C_00579AE0();
	virtual bool Init();
	virtual void vfn_0x10_00579AE0();
	virtual void vfn_0x14_00579AE0();
	virtual bool AttemptDisasterStart_00579AE0(int x, int z);
	virtual void vfn_0x1c_00579AE0();
	virtual cISC4DisasterManager_00579AE0 *AsISC4DisasterManager_00579AE0();
	virtual bool IgniteOccupant_00579AE0(cISC4Occupant_00579AE0 *occupant);
	virtual bool IgniteCell_00579AE0(unsigned long x, unsigned long z, bool, bool, unsigned long);
	virtual bool ExtinguishCell_00579AE0(unsigned long x, unsigned long z, int);
	virtual bool QuickBurnCell_00579AE0(unsigned long x, unsigned long z);
	virtual bool IgniteCellRadius_00579AE0(unsigned long x, unsigned long z, unsigned long, unsigned long);
	virtual void SetCause_00579AE0(unsigned long cause);
	virtual unsigned long GetCause_00579AE0();
	virtual cISC4DisasterInstance_00579AE0 *GetFireInstance_00579AE0();
};

#pragma code_seg(".text$00579AE0")
cISC4DisasterManagerFire_00579AE0 *CreateFireDisasterManager_00579AE0()
{
	return new cSC4DisasterManagerFire_00579AE0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
