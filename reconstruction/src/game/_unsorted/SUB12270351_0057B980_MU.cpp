#include <list>
#include "cRZUnknown.h"

void *__cdecl operator new(unsigned int size);   // 0x005E55E0

class cIGZMessage2_0057B980;
class cISC4Occupant_0057B980;
class cIGZMessageTarget2_0057B980 : public cIGZUnknown
{
public:
	virtual bool DoMessage(cIGZMessage2_0057B980 *message);
};

// +0x08 of every disaster manager (vtable 0x00A9E2F4)
class cISC4DisasterManager_0057B980 : public cIGZUnknown
{
public:
	virtual bool Init();
	virtual void vfn_0x10_0057B980();
	virtual void vfn_0x14_0057B980();
	virtual bool AttemptDisasterStart_0057B980(int x, int z);
	virtual void vfn_0x1c_0057B980();
	virtual void vfn_0x20_0057B980();
	virtual void vfn_0x24_0057B980();
	virtual void vfn_0x28_0057B980();
	virtual void vfn_0x2c_0057B980();
};

// The instance of a running fire (vtable 0x00A9E5B0, +0x08 of the instance object)
class cISC4DisasterInstanceFire_0057B980 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual void vfn_0x10_0057B980() = 0;
	virtual void vfn_0x14_0057B980() = 0;
	virtual void Ignite_0057B980(cISC4Occupant_0057B980 *occupant, int, int, int) = 0;                                       // +0x18
	virtual void IgniteCell(unsigned long x, unsigned long z, bool, bool, unsigned long) = 0;                      // +0x1c
	virtual void vfn_0x20_0057B980() = 0;
	virtual void QuickBurnCell(unsigned long x, unsigned long z) = 0;                                              // +0x24
	virtual void IgniteCellRadius_0057B980(unsigned long x, unsigned long z, unsigned long, unsigned long) = 0;             // +0x28
};

class cSC4DisasterInstanceFire_0057B980 : public cRZUnknown, public cISC4DisasterInstanceFire_0057B980
{
public:
	cSC4DisasterInstanceFire_0057B980();   // 0x0057AD90
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual void vfn_0x10_0057B980();
	virtual void vfn_0x14_0057B980();
	virtual void Ignite_0057B980(cISC4Occupant_0057B980 *occupant, int, int, int);
	virtual void IgniteCell(unsigned long x, unsigned long z, bool, bool, unsigned long);
	virtual void vfn_0x20_0057B980();
	virtual void QuickBurnCell(unsigned long x, unsigned long z);
	virtual void IgniteCellRadius_0057B980(unsigned long x, unsigned long z, unsigned long, unsigned long);
	cISC4DisasterInstanceFire_0057B980 *AsISC4DisasterInstanceFire() { return this; }

private:
	unsigned char pad_0x0c[0x100 - 0x0c];
};

class cSC4DisasterManager_0057B980 : public cRZUnknown, public cISC4DisasterManager_0057B980, public cIGZMessageTarget2_0057B980
{
public:
	cSC4DisasterManager_0057B980();   // 0x00578160
	virtual ~cSC4DisasterManager_0057B980();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x18_0057B980();
	virtual void vfn_0x1C_0057B980();
	virtual bool Init();
	virtual void vfn_0x10_0057B980();
	virtual void vfn_0x20_0057B980();
	virtual void vfn_0x24_0057B980();
	virtual void vfn_0x28_0057B980();
	virtual void vfn_0x2c_0057B980();
	virtual bool DoMessage(cIGZMessage2_0057B980 *message);

protected:
	bool field_0x10;
	std::list<cIGZUnknown *> mInstances;   // +0x14
	bool field_0x18;
	void *list_0x1c;
	void *list_0x20;
};


class cISC4DisasterManagerFire_0057B980 : public cIGZUnknown
{
public:
	virtual cISC4DisasterManager_0057B980 *AsISC4DisasterManager_0057B980() = 0;
	virtual bool IgniteOccupant_0057B980(cISC4Occupant_0057B980 *occupant) = 0;
	virtual bool IgniteCell(unsigned long x, unsigned long z, bool, bool, unsigned long) = 0;
	virtual bool ExtinguishCell_0057B980(unsigned long x, unsigned long z, int) = 0;
	virtual bool QuickBurnCell(unsigned long x, unsigned long z) = 0;
	virtual bool IgniteCellRadius_0057B980(unsigned long x, unsigned long z, unsigned long, unsigned long) = 0;
	virtual void SetCause_0057B980(unsigned long cause) = 0;
	virtual unsigned long GetCause_0057B980() = 0;
	virtual cISC4DisasterInstanceFire_0057B980 *GetFireInstance_0057B980() = 0;
};

class cSC4DisasterManagerFire_0057B980 : public cSC4DisasterManager_0057B980, public cISC4DisasterManagerFire_0057B980
{
public:
	virtual ~cSC4DisasterManagerFire_0057B980();   // 0x00579B40
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x18_0057B980();
	virtual void vfn_0x1C_0057B980();
	virtual bool Init();
	virtual void vfn_0x10_0057B980();
	virtual void vfn_0x14_0057B980();
	virtual bool AttemptDisasterStart_0057B980(int x, int z);
	virtual void vfn_0x1c_0057B980();
	virtual cISC4DisasterManager_0057B980 *AsISC4DisasterManager_0057B980();
	virtual bool IgniteOccupant_0057B980(cISC4Occupant_0057B980 *occupant);
	virtual bool IgniteCell(unsigned long x, unsigned long z, bool, bool, unsigned long);
	virtual bool ExtinguishCell_0057B980(unsigned long x, unsigned long z, int);
	virtual bool QuickBurnCell(unsigned long x, unsigned long z);
	virtual bool IgniteCellRadius_0057B980(unsigned long x, unsigned long z, unsigned long, unsigned long);
	virtual void SetCause_0057B980(unsigned long cause);
	virtual unsigned long GetCause_0057B980();
	virtual cISC4DisasterInstanceFire_0057B980 *GetFireInstance_0057B980();

private:
	// also expanded on its own at 0x0057B800
	cISC4DisasterInstanceFire_0057B980 *GetOrCreateFireInstance_0057B980()
	{
		if (mInstances.empty())
		{
			cSC4DisasterInstanceFire_0057B980 *fire = new cSC4DisasterInstanceFire_0057B980;
			fire->Init();
			fire->AddRef();
			return fire->AsISC4DisasterInstanceFire();
		}
		return GetFireInstance_0057B980();
	}
};

#pragma code_seg()

#pragma code_seg(".text$0057B980")
bool cSC4DisasterManagerFire_0057B980::IgniteCell(unsigned long x, unsigned long z, bool a, bool b, unsigned long c)
{
	cISC4DisasterInstanceFire_0057B980 *fire = GetOrCreateFireInstance_0057B980();
	if (fire)
	{
		fire->IgniteCell(x, z, a, b, c);
		fire->Release();
		return true;
	}
	return false;
}
#pragma code_seg()

#pragma code_seg(".text$0057BA00")
bool cSC4DisasterManagerFire_0057B980::QuickBurnCell(unsigned long x, unsigned long z)
{
	cISC4DisasterInstanceFire_0057B980 *fire = GetOrCreateFireInstance_0057B980();
	if (fire)
	{
		fire->QuickBurnCell(x, z);
		fire->Release();
		return true;
	}
	return false;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
