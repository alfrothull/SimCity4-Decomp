#include <map>
#include <list>
#include "cIGZDate.h"
#include "cISC4Demand.h"
#include "cISC4Simulator.h"

class cISC4Developer_00699270
{
public:
	virtual bool QueryInterface(uint32_t, void **);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual long GetDeveloperType();   // +0x18
	virtual uint32_t GetID();   // +0x1c
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual cISC4Demand *GetDemand();   // +0x48
};
extern cISC4Simulator *gSimulator_00699270;   // 0x00B43D5C

struct tGrowthProfile_00699270
{
	cISC4Developer_00699270 *developer;
	int x;
	int z;
	char kind;
};
struct cLotHash_00699270
{
	uint32_t &operator[](const tGrowthProfile_00699270 &profile);   // 0x00698970
	char data[0x14];
};
struct cQueuedLot_00699270
{
	uint32_t day;
	int x;
	int z;
	cISC4Developer_00699270 *developer;
	char kind;
};
class cSC4TractDeveloper_00699270
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual int Grow(const tGrowthProfile_00699270 &profile, std::list<int> &outcomes, bool &retry);   // +0x14
};

// Member and method names are inferred from their use here.
class cSC4BuildingDevelopmentSimulator
{
public:
	void ProcessQueue();

private:
	char pad_0x00[0x68];
	cSC4TractDeveloper_00699270 *tractDeveloper;   // +0x68
	char pad_0x6c[0x7c - 0x6c];
	std::list<cQueuedLot_00699270> queue;        // +0x7c
	char pad_0x80[0x9c - 0x80];
	cLotHash_00699270 recentLots;                // +0x9c
	std::map<long, long> lastBuildDay;  // +0xb0
};

// Works off the queued lots that are due: drops those without demand, stops after the first lot that grows or at
// outcome 20, and remembers the day of the lots that failed for one of the listed reasons and may not be retried.
#pragma code_seg(".text$00699270")
void cSC4BuildingDevelopmentSimulator::ProcessQueue()
{
	uint32_t today = gSimulator_00699270->GetSimDate()->DayNumber();
	std::list<cQueuedLot_00699270>::iterator it = queue.begin();
	while (it != queue.end())
	{
		std::list<cQueuedLot_00699270>::iterator next;
		if (today >= it->day)
		{
			if ((int)it->developer->GetDemand()->QueryActiveDemandValue() <= 5)
			{
				next = queue.erase(it);
			}
			else
			{
				tGrowthProfile_00699270 profile;
				profile.developer = it->developer;
				profile.x = it->x;
				profile.z = it->z;
				profile.kind = it->kind;
				std::list<int> outcomes;
				bool retry = false;
				if (tractDeveloper->Grow(profile, outcomes, retry) > 0)
				{
					lastBuildDay[it->developer->GetDeveloperType()] = today;
					queue.erase(it);
					return;
				}
				int outcome = outcomes.back();
				if (outcome == 20)
					return;
				switch (outcome)
				{
				case 10:
				case 11:
				case 12:
				case 14:
				case 15:
				case 16:
				case 17:
				case 18:
				case 22:
					if (!retry)
						recentLots[profile] = today;
					break;
				}
				next = queue.erase(it);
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
