#include <list>
#include "cISC4Demand.h"
#include "cISC4Simulator.h"

#define SLOT(n) virtual void vfn_##n();   // slots are named after their vtable offset

class cISC4Developer_00696A50
{
public:
	SLOT(0x00) SLOT(0x04) SLOT(0x08) SLOT(0x0c) SLOT(0x10) SLOT(0x14) SLOT(0x18) SLOT(0x1c)
	SLOT(0x20) SLOT(0x24) SLOT(0x28) SLOT(0x2c) SLOT(0x30) SLOT(0x34) SLOT(0x38) SLOT(0x3c)
	SLOT(0x40) SLOT(0x44)
	virtual cISC4Demand *GetDemand();         // +0x48
};
class cIGZDate
{
public:
	SLOT(0x00) SLOT(0x04) SLOT(0x08) SLOT(0x0c) SLOT(0x10) SLOT(0x14) SLOT(0x18) SLOT(0x1c)
	SLOT(0x20) SLOT(0x24) SLOT(0x28) SLOT(0x2c) SLOT(0x30) SLOT(0x34) SLOT(0x38) SLOT(0x3c)
	SLOT(0x40) SLOT(0x44) SLOT(0x48) SLOT(0x4c) SLOT(0x50) SLOT(0x54) SLOT(0x58) SLOT(0x5c)
	SLOT(0x60) SLOT(0x64)
	virtual uint32_t DayNumber();             // +0x68
};
extern cISC4Simulator *gSimulator_00696A50;   // 0x00B43D5C

struct tScheduledDecline_00696A50
{
	uint32_t day;
	int x;
	int z;
	cISC4Developer_00696A50 *developer;
	char kind;
};
struct tGrowthProfile_00696A50
{
	cISC4Developer_00696A50 *developer;
	int x;
	int z;
	char kind;
};
class cSC4TractDeveloper_00696A50
{
public:
	SLOT(0x00) SLOT(0x04) SLOT(0x08) SLOT(0x0c) SLOT(0x10) SLOT(0x14)
	virtual int Decline(const tGrowthProfile_00696A50 &profile);   // +0x18
};

// Member and method names are inferred from their use here.
class cSC4BuildingDevelopmentSimulator
{
public:
	void ProcessDeclines();

private:
	char pad_0x00[0x68];
	cSC4TractDeveloper_00696A50 *mTractDeveloper;      // +0x68
	char pad_0x6c[0x80 - 0x6c];
	std::list<tScheduledDecline_00696A50> mSchedule;   // +0x80
};

// Works off the scheduled declines that are due: drops those whose demand has recovered and stops after the first one that succeeds.
#pragma code_seg(".text$00696A50")
void cSC4BuildingDevelopmentSimulator::ProcessDeclines()
{
	uint32_t today = gSimulator_00696A50->GetSimDate()->DayNumber();
	std::list<tScheduledDecline_00696A50>::iterator it = mSchedule.begin();
	while (it != mSchedule.end())
	{
		std::list<tScheduledDecline_00696A50>::iterator next;
		if (today >= it->day)
		{
			if ((int)it->developer->GetDemand()->QueryActiveDemandValue() > -20)
			{
				next = mSchedule.erase(it);
			}
			else
			{
				tGrowthProfile_00696A50 profile;
				profile.developer = it->developer;
				profile.x = it->x;
				profile.z = it->z;
				profile.kind = it->kind;
				std::list<int> outcomes;   // not used, but the binary builds and destroys it
				if (mTractDeveloper->Decline(profile) > 0)
				{
					mSchedule.erase(it);
					return;
				}
				next = mSchedule.erase(it);
			}
		}
		else
		{
			next = it;
			++next;
		}
		it = next;
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
