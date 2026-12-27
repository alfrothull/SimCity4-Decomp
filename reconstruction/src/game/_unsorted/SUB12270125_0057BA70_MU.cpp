#include <list>
#include "cRZUnknown.h"

void *__cdecl operator new(unsigned int size);   // 0x005E55E0

class cIGZMessage2_0057BA70;
class cISC4Occupant_0057BA70;
class cIGZMessageTarget2_0057BA70 : public cIGZUnknown
{
public:
	virtual bool DoMessage(cIGZMessage2_0057BA70 *message);
};

// +0x08 of every disaster manager (vtable 0x00A9E2F4)
class cISC4DisasterManager_0057BA70 : public cIGZUnknown
{
public:
	virtual bool Init();
	virtual void vfn_0x10_0057BA70();
	virtual void vfn_0x14_0057BA70();
	virtual bool AttemptDisasterStart_0057BA70(int x, int z);
	virtual void vfn_0x1c_0057BA70();
	virtual void vfn_0x20_0057BA70();
	virtual void vfn_0x24_0057BA70();
	virtual void vfn_0x28_0057BA70();
	virtual void vfn_0x2c_0057BA70();
};

// The instance of a running fire (vtable 0x00A9E5B0, +0x08 of the instance object)
class cISC4DisasterInstanceFire_0057BA70 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual void vfn_0x10_0057BA70() = 0;
	virtual void vfn_0x14_0057BA70() = 0;
	virtual void Ignite_0057BA70(cISC4Occupant_0057BA70 *occupant, int, int, int) = 0;                                       // +0x18
	virtual void IgniteCell_0057BA70(unsigned long x, unsigned long z, bool, bool, unsigned long) = 0;                      // +0x1c
	virtual void vfn_0x20_0057BA70() = 0;
	virtual void QuickBurnCell_0057BA70(unsigned long x, unsigned long z) = 0;                                              // +0x24
	virtual void IgniteCellRadius(unsigned long x, unsigned long z, unsigned long, unsigned long) = 0;             // +0x28
};

class cSC4DisasterInstanceFire_0057BA70 : public cRZUnknown, public cISC4DisasterInstanceFire_0057BA70
{
public:
	cSC4DisasterInstanceFire_0057BA70();   // 0x0057AD90
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual void vfn_0x10_0057BA70();
	virtual void vfn_0x14_0057BA70();
	virtual void Ignite_0057BA70(cISC4Occupant_0057BA70 *occupant, int, int, int);
	virtual void IgniteCell_0057BA70(unsigned long x, unsigned long z, bool, bool, unsigned long);
	virtual void vfn_0x20_0057BA70();
	virtual void QuickBurnCell_0057BA70(unsigned long x, unsigned long z);
	virtual void IgniteCellRadius(unsigned long x, unsigned long z, unsigned long, unsigned long);
	cISC4DisasterInstanceFire_0057BA70 *AsISC4DisasterInstanceFire() { return this; }

private:
	unsigned char pad_0x0c[0x100 - 0x0c];
};

class cSC4DisasterManager_0057BA70 : public cRZUnknown, public cISC4DisasterManager_0057BA70, public cIGZMessageTarget2_0057BA70
{
public:
	cSC4DisasterManager_0057BA70();   // 0x00578160
	virtual ~cSC4DisasterManager_0057BA70();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x18_0057BA70();
	virtual void vfn_0x1C_0057BA70();
	virtual bool Init();
	virtual void vfn_0x10_0057BA70();
	virtual void vfn_0x20_0057BA70();
	virtual void vfn_0x24_0057BA70();
	virtual void vfn_0x28_0057BA70();
	virtual void vfn_0x2c_0057BA70();
	virtual bool DoMessage(cIGZMessage2_0057BA70 *message);

protected:
	bool field_0x10;
	std::list<cIGZUnknown *> mInstances;   // +0x14
	bool field_0x18;
	void *list_0x1c;
	void *list_0x20;
};


class cISC4DisasterManagerFire_0057BA70 : public cIGZUnknown
{
public:
	virtual cISC4DisasterManager_0057BA70 *AsISC4DisasterManager_0057BA70() = 0;
	virtual bool IgniteOccupant_0057BA70(cISC4Occupant_0057BA70 *occupant) = 0;
	virtual bool IgniteCell_0057BA70(unsigned long x, unsigned long z, bool, bool, unsigned long) = 0;
	virtual bool ExtinguishCell_0057BA70(unsigned long x, unsigned long z, int) = 0;
	virtual bool QuickBurnCell_0057BA70(unsigned long x, unsigned long z) = 0;
	virtual bool IgniteCellRadius(unsigned long x, unsigned long z, unsigned long, unsigned long) = 0;
	virtual void SetCause_0057BA70(unsigned long cause) = 0;
	virtual unsigned long GetCause_0057BA70() = 0;
	virtual cISC4DisasterInstanceFire_0057BA70 *GetFireInstance_0057BA70() = 0;
};

class cSC4DisasterManagerFire_0057BA70 : public cSC4DisasterManager_0057BA70, public cISC4DisasterManagerFire_0057BA70
{
public:
	virtual ~cSC4DisasterManagerFire_0057BA70();   // 0x00579B40
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x18_0057BA70();
	virtual void vfn_0x1C_0057BA70();
	virtual bool Init();
	virtual void vfn_0x10_0057BA70();
	virtual void vfn_0x14_0057BA70();
	virtual bool AttemptDisasterStart_0057BA70(int x, int z);
	virtual void vfn_0x1c_0057BA70();
	virtual cISC4DisasterManager_0057BA70 *AsISC4DisasterManager_0057BA70();
	virtual bool IgniteOccupant_0057BA70(cISC4Occupant_0057BA70 *occupant);
	virtual bool IgniteCell_0057BA70(unsigned long x, unsigned long z, bool, bool, unsigned long);
	virtual bool ExtinguishCell_0057BA70(unsigned long x, unsigned long z, int);
	virtual bool QuickBurnCell_0057BA70(unsigned long x, unsigned long z);
	virtual bool IgniteCellRadius(unsigned long x, unsigned long z, unsigned long, unsigned long);
	virtual void SetCause_0057BA70(unsigned long cause);
	virtual unsigned long GetCause_0057BA70();
	virtual cISC4DisasterInstanceFire_0057BA70 *GetFireInstance_0057BA70();

private:
	// also expanded on its own at 0x0057B800
	cISC4DisasterInstanceFire_0057BA70 *GetOrCreateFireInstance_0057BA70()
	{
		if (mInstances.empty())
		{
			cSC4DisasterInstanceFire_0057BA70 *fire = new cSC4DisasterInstanceFire_0057BA70;
			fire->Init();
			fire->AddRef();
			return fire->AsISC4DisasterInstanceFire();
		}
		return GetFireInstance_0057BA70();
	}
};

#pragma code_seg(".text$0057BA70")
bool cSC4DisasterManagerFire_0057BA70::IgniteCellRadius(unsigned long x, unsigned long z, unsigned long radius, unsigned long flags)
{
	cISC4DisasterInstanceFire_0057BA70 *fire = GetOrCreateFireInstance_0057BA70();
	if (fire)
	{
		fire->IgniteCellRadius(x, z, radius, flags);
		fire->Release();
		return true;
	}
	return false;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
