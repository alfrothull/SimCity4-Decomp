#include <map>
#include <list>
typedef unsigned int uint32_t;

class cISC4Demand
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual float QueryActiveDemandValue();   // +0x30
};
class cISC4Developer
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
class cIGZDate
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64();
	virtual uint32_t DayNumber();   // +0x68
};
class cISC4Simulator
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual cIGZDate *GetSimDate();   // +0x1c
};
extern cISC4Simulator *gSimulator;   // 0x00B43D5C

struct tGrowthProfile
{
	cISC4Developer *developer;
	int x;
	int z;
	char kind;
};
struct cLotHash
{
	uint32_t &operator[](const tGrowthProfile &profile);   // 0x00698970
	char data[0x14];
};
struct cQueuedLot
{
	uint32_t day;
	int x;
	int z;
	cISC4Developer *developer;
	char kind;
};
class cSC4TractDeveloper
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual int Grow(const tGrowthProfile &profile, std::list<int> &outcomes, bool &retry);   // +0x14
};

// Member and method names are inferred from their use here.
class cSC4BuildingDevelopmentSimulator
{
public:
	void ProcessQueue();

private:
	char pad_0x00[0x68];
	cSC4TractDeveloper *tractDeveloper;   // +0x68
	char pad_0x6c[0x7c - 0x6c];
	std::list<cQueuedLot> queue;        // +0x7c
	char pad_0x80[0x9c - 0x80];
	cLotHash recentLots;                // +0x9c
	std::map<long, long> lastBuildDay;  // +0xb0
};

// Works off the queued lots that are due: drops those without demand, stops after the first lot that grows or at
// outcome 20, and remembers the day of the lots that failed for one of the listed reasons and may not be retried.
#pragma code_seg(".text$00699270")
void cSC4BuildingDevelopmentSimulator::ProcessQueue()
{
	uint32_t today = gSimulator->GetSimDate()->DayNumber();
	std::list<cQueuedLot>::iterator it = queue.begin();
	while (it != queue.end())
	{
		std::list<cQueuedLot>::iterator next;
		if (today >= it->day)
		{
			if ((int)it->developer->GetDemand()->QueryActiveDemandValue() <= 5)
			{
				next = queue.erase(it);
			}
			else
			{
				tGrowthProfile profile;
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
