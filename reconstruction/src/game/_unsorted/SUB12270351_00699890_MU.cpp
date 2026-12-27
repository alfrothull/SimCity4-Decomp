#include <map>
#include <list>
#include <vector>

#define SLOT_00699890(n) virtual void vfn_0x##n();   // slots are named after their vtable offset
#define SLOT4_00699890(n) SLOT_00699890(n##0) SLOT_00699890(n##4) SLOT_00699890(n##8) SLOT_00699890(n##c)

struct tCell_00699890 { int x, z; };
struct tDevelopmentSite_00699890
{
	tCell_00699890 cell;
	int field_0x08;
};
typedef std::vector<tDevelopmentSite_00699890> tDevelopmentSiteList_00699890;
class cISC4Demand_00699890
{
public:
	SLOT4_00699890(0) SLOT4_00699890(1) SLOT4_00699890(2)
	virtual float QueryActiveDemandValue();                             // +0x30
};
class cISC4Developer_00699890
{
public:
	SLOT4_00699890(0) SLOT_00699890(10) SLOT_00699890(14) SLOT_00699890(18)
	virtual int GetDeveloperType();                        // +0x1c
	SLOT4_00699890(2)
	virtual tDevelopmentSiteList_00699890 *GetSites();              // +0x30
	SLOT_00699890(34) SLOT_00699890(38) SLOT_00699890(3c) SLOT_00699890(40) SLOT_00699890(44)
	virtual cISC4Demand_00699890 *GetDemand();                      // +0x48
};
class cIGZDate_00699890
{
public:
	SLOT4_00699890(0) SLOT4_00699890(1) SLOT4_00699890(2) SLOT4_00699890(3) SLOT4_00699890(4) SLOT4_00699890(5) SLOT_00699890(60) SLOT_00699890(64)
	virtual unsigned int DayNumber();                     // +0x68
};
class cISC4Simulator_00699890
{
public:
	SLOT4_00699890(0) SLOT_00699890(10) SLOT_00699890(14) SLOT_00699890(18)
	virtual cIGZDate_00699890 *GetSimDate();                        // +0x1c
};
class cRZRandom_00699890
{
public:
	unsigned int RandomUint32Uniform(unsigned int limit);  // 0x9136B1
};
extern cISC4Simulator_00699890 *DAT_00b43d5c_00699890;
extern cRZRandom_00699890 DAT_00b485f0_00699890;

struct tScheduledDevelopment_00699890
{
	unsigned int day;
	tCell_00699890 cell;
	cISC4Developer_00699890 *developer;
	bool done;
};
// Member and method names are inferred from their use here.
class cSC4BuildingDevelopmentSimulator_00699890
{
public:
	void ScheduleDevelopment();

private:
	typedef std::map<unsigned long, cISC4Developer_00699890 *> tDeveloperMap_00699890;
	char pad_0x00[0x5c];
	tDeveloperMap_00699890 mDevelopers;                             // +0x5c
	char pad_0x68[0x80 - 0x68];
	std::list<tScheduledDevelopment_00699890> mSchedule;            // +0x80
	char pad_0x84[0xcc - 0x84];
	int mDemandBias;                                  // +0xcc
};

#pragma code_seg(".text$00699890")
// Draws the sites of all developers with enough surplus in random order, weighted by that surplus, and queues them.
void cSC4BuildingDevelopmentSimulator_00699890::ScheduleDevelopment()
{
	mSchedule.clear();
	std::map<cISC4Developer_00699890 *, const tDevelopmentSite_00699890 *> nextSites;
	int count = 0;
	int total = 0;
	tDeveloperMap_00699890::iterator it;
	for (it = mDevelopers.begin(); it != mDevelopers.end(); ++it)
	{
		cISC4Developer_00699890 *developer = it->second;
		if (developer->GetDeveloperType() != 5)
		{
			int demand = (int)developer->GetDemand()->QueryActiveDemandValue();
			if (demand < -20)
				total += mDemandBias - demand;
			nextSites[developer] = developer->GetSites()->begin();
		}
	}
	unsigned int today = DAT_00b43d5c_00699890->GetSimDate()->DayNumber();
	bool more;
	do
	{
		int pick = DAT_00b485f0_00699890.RandomUint32Uniform(total);
		for (it = mDevelopers.begin(); it != mDevelopers.end(); ++it)
		{
			cISC4Developer_00699890 *developer = it->second;
			if (developer->GetDeveloperType() != 5)
			{
				int demand = (int)developer->GetDemand()->QueryActiveDemandValue();
				if (demand < -20)
				{
					if (pick < mDemandBias - demand)
					{
						tDevelopmentSiteList_00699890 *sites = developer->GetSites();
						const tDevelopmentSite_00699890 *&site = nextSites[developer];
						if (site != sites->end())
						{
							tScheduledDevelopment_00699890 entry;
							entry.cell = site->cell;
							entry.day = count++;
							entry.developer = developer;
							entry.done = false;
							mSchedule.push_back(entry);
							++site;
						}
						break;
					}
					pick -= mDemandBias - demand;
				}
			}
		}
		more = false;
		for (it = mDevelopers.begin(); it != mDevelopers.end(); ++it)
		{
			cISC4Developer_00699890 *developer = it->second;
			if (developer->GetDeveloperType() != 5)
			{
				int demand = (int)developer->GetDemand()->QueryActiveDemandValue();
				if (demand < -20 && nextSites[developer] != developer->GetSites()->end())
				{
					more = true;
					break;
				}
			}
		}
	}
	while (more);
	if (count > 0)
	{
		for (std::list<tScheduledDevelopment_00699890>::iterator entry = mSchedule.begin(); entry != mSchedule.end(); ++entry)
			entry->day += (float)today;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
