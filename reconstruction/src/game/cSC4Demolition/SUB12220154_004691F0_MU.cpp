#include <vector>
#include <set>
#include <list>
#include "cRZAutoRefCount.h"
#include "cISC4City.h"
#include "cISC4FloraSimulator.h"
#include "cISC4NetworkOccupant.h"
#include "gzcom.h"
struct cISC4Occupant : cIGZUnknown
{
	virtual void vfn_0x0c_004691F0();
	virtual int vfn_0x10();   // +0x10
	virtual void vfn_0x14_004691F0(); virtual void vfn_0x18();
	virtual uint32_t GetType();   // +0x1c
	virtual void vfn_0x20_004691F0(); virtual void vfn_0x24_004691F0(); virtual void vfn_0x28_004691F0(); virtual void vfn_0x2c_004691F0(); virtual void vfn_0x30_004691F0(); virtual void vfn_0x34_004691F0(); virtual void vfn_0x38_004691F0(); virtual void vfn_0x3c_004691F0(); virtual void vfn_0x40_004691F0(); virtual void vfn_0x44_004691F0(); virtual void vfn_0x48_004691F0(); virtual void vfn_0x4c_004691F0(); virtual void vfn_0x50_004691F0(); virtual void vfn_0x54_004691F0(); virtual void vfn_0x58_004691F0(); virtual void vfn_0x5c_004691F0(); virtual void vfn_0x60_004691F0(); virtual void vfn_0x64_004691F0(); virtual void vfn_0x68_004691F0(); virtual void vfn_0x6c_004691F0(); virtual void vfn_0x70_004691F0(); virtual void vfn_0x74_004691F0(); virtual void vfn_0x78_004691F0(); virtual void vfn_0x7c_004691F0();
	virtual bool vfn_0x80(int flag);   // +0x80
	virtual bool vfn_0x84();   // +0x84
};
// An occupant class whose cISC4Occupant base is at +4.
// Same class as the shared cRZAutoRefCount.h; its constructor is the out-of-line 0x4F20C0 here.
struct cSC4OccupantOwner_004691F0 { virtual void vfn_0x00_004691F0(); };
struct cSC4BaseOccupant_004691F0 : cSC4OccupantOwner_004691F0, cISC4Occupant {};
// The interface names below are guesses from how this function uses them.
struct cISC4PowerPoleOccupant_004691F0 : cIGZUnknown
{
	virtual void vfn_0x0c_004691F0();
	virtual int GetNumberOfConnections();   // +0x10
	virtual void vfn_0x14_004691F0();
	virtual void vfn_0x18(int value);   // +0x18
	virtual cISC4Occupant *GetConnectionOccupant(int index);   // +0x1c
	virtual void vfn_0x20_004691F0(); virtual void vfn_0x24_004691F0();
	virtual __int64 GetCostOfDemolition();   // +0x28
};
struct cISC4LotManager_004691F0
{
	virtual void vfn_0x00_004691F0(); virtual void vfn_0x04_004691F0(); virtual void vfn_0x08_004691F0(); virtual void vfn_0x0c_004691F0(); virtual void vfn_0x10(); virtual void vfn_0x14_004691F0(); virtual void vfn_0x18(); virtual void vfn_0x1c_004691F0(); virtual void vfn_0x20_004691F0(); virtual void vfn_0x24_004691F0();
	virtual __int64 GetDemolitionCost(cSC4BaseOccupant_004691F0 *occupant, bool value);   // +0x28
};
struct cISC4OccupantManager_004691F0
{
	virtual void vfn_0x00_004691F0(); virtual void vfn_0x04_004691F0(); virtual void vfn_0x08_004691F0(); virtual void vfn_0x0c_004691F0(); virtual void vfn_0x10(); virtual void vfn_0x14_004691F0(); virtual void vfn_0x18(); virtual void vfn_0x1c_004691F0(); virtual void vfn_0x20_004691F0(); virtual void vfn_0x24_004691F0(); virtual void vfn_0x28_004691F0(); virtual void vfn_0x2c_004691F0(); virtual void vfn_0x30_004691F0(); virtual void vfn_0x34_004691F0(); virtual void vfn_0x38_004691F0(); virtual void vfn_0x3c_004691F0(); virtual void vfn_0x40_004691F0(); virtual void vfn_0x44_004691F0(); virtual void vfn_0x48_004691F0(); virtual void vfn_0x4c_004691F0(); virtual void vfn_0x50_004691F0();
	virtual bool RemoveOccupant(cISC4Occupant *occupant, int a, int b);   // +0x54
};
struct cISC4PropManager_004691F0
{
	virtual void vfn_0x00_004691F0(); virtual void vfn_0x04_004691F0(); virtual void vfn_0x08_004691F0(); virtual void vfn_0x0c_004691F0(); virtual void vfn_0x10(); virtual void vfn_0x14_004691F0(); virtual void vfn_0x18(); virtual void vfn_0x1c_004691F0(); virtual void vfn_0x20_004691F0(); virtual void vfn_0x24_004691F0(); virtual void vfn_0x28_004691F0(); virtual void vfn_0x2c_004691F0(); virtual void vfn_0x30_004691F0(); virtual void vfn_0x34_004691F0(); virtual void vfn_0x38_004691F0(); virtual void vfn_0x3c_004691F0(); virtual void vfn_0x40_004691F0(); virtual void vfn_0x44_004691F0(); virtual void vfn_0x48_004691F0(); virtual void vfn_0x4c_004691F0(); virtual void vfn_0x50_004691F0(); virtual void vfn_0x54_004691F0(); virtual void vfn_0x58_004691F0(); virtual void vfn_0x5c_004691F0(); virtual void vfn_0x60_004691F0(); virtual void vfn_0x64_004691F0(); virtual void vfn_0x68_004691F0(); virtual void vfn_0x6c_004691F0(); virtual void vfn_0x70_004691F0();
	virtual bool RemovePropA(cISC4Occupant *occupant);   // +0x74
};
extern cISC4PropManager_004691F0 *gPropManager_004691F0;    // 0xB43D10
typedef std::vector<cRZAutoRefCount<cISC4Occupant> > OccupantVector_004691F0;
typedef std::set<cRZAutoRefCount<cISC4Occupant> > OccupantSet_004691F0;
struct OccupantList_004691F0 { void push_back(cISC4Occupant *const &occupant); };   // 0x467B50
struct cSC4Demolition_004691F0
{
	char pad_0x00[0x20];
	cISC4City *city;                      // +0x20
	char pad_0x24[4];
	cISC4OccupantManager_004691F0 *occupantManager;   // +0x28
	void SendOccupantMessage_004691F0(uint32_t type, cISC4Occupant *occupant, bool post);   // 0x466C50
	void RemoveNetworkOccupants_004691F0(OccupantSet_004691F0 &occupants);                           // 0x4681A0
	bool DemolishOccupant(bool demolish, cISC4Occupant *occupant, int unused, uint32_t flags, __int64 *totalCost, bool keepNetwork, OccupantList_004691F0 *removed);
};
#pragma code_seg(".text$004691F0")
bool cSC4Demolition_004691F0::DemolishOccupant(bool demolish, cISC4Occupant *occupant, int unused, uint32_t flags, __int64 *totalCost, bool keepNetwork, OccupantList_004691F0 *removed)
{
	bool result = false;
	__int64 cost = 0;
	if (occupant->vfn_0x80(0x40) && (flags & 0x100))
		return false;
	switch (occupant->GetType())
	{
	case 0x2890d4de:
	{
		cISC4PowerPoleOccupant_004691F0 *pole;
		if (occupant->QueryInterface(0xa8c86142, (void **)&pole))
		{
			cost = pole->GetCostOfDemolition();
			result = true;
			if (demolish)
			{
				OccupantVector_004691F0 lines;
				int lineCount = pole->GetNumberOfConnections();
				for (int i = 0; i < lineCount; i++)
				{
					cRZAutoRefCount<cISC4Occupant> line(pole->GetConnectionOccupant(i));
					lines.push_back(line);
				}
				SendOccupantMessage_004691F0(0xaa7a014d, occupant, false);
				result = occupantManager->RemoveOccupant(occupant, 0, 0);
				if (result)
				{
					pole->vfn_0x18(1);
					occupant->vfn_0x10();
					for (int i = 0; i < lineCount; i++)
					{
						if (lines[i]->vfn_0x10() == 0)
						{
							cISC4Occupant *line = 0;
							if (lines[i]->QueryInterface(0x26bb767e, (void **)&line))
							{
								if (removed)
									removed->push_back(line);
								else
									line->Release();
							}
						}
					}
				}
			}
			pole->Release();
		}
		break;
	}
	case 0x278128a0:
	{
		cISC4LotManager_004691F0 *lotManager = reinterpret_cast<cISC4LotManager_004691F0 *>(city->GetBuildingDevelopmentSimulator());
		if (lotManager)
		{
			cSC4BaseOccupant_004691F0 *building = static_cast<cSC4BaseOccupant_004691F0 *>(occupant);
			cost = lotManager->GetDemolitionCost(building, true);
			result = true;
		}
		break;
	}
	case 0x096e763c:
		cost = 0;
		result = true;
		if (demolish)
			result = occupantManager->RemoveOccupant(occupant, 1, 0);
		break;
	case 0x68fd0c69:
		cost = 0;
		result = true;
		if (demolish && occupant->vfn_0x80(1))
			result = occupantManager->RemoveOccupant(occupant, 1, 0);
		break;
	case 0xc772bf98:
	{
		cISC4NetworkOccupant *network;
		if (occupant->QueryInterface(0xa821ef94, (void **)&network))
		{
			cost = network->GetCostOfDemolition();
			result = true;
			if (demolish && !keepNetwork && (result & occupant->vfn_0x84()))
			{
				OccupantSet_004691F0 occupants;
				{
					cRZAutoRefCount<cISC4Occupant> networkOccupant_004691F0(occupant);
					occupants.insert(networkOccupant_004691F0);
				}
				RemoveNetworkOccupants_004691F0(occupants);
			}
			network->Release();
		}
		break;
	}
	case 0xa823821e:
	{
		cISC4PropManager_004691F0 *propManager = gPropManager_004691F0;
		if (propManager)
		{
			cost = 0;
			result = true;
			if (demolish)
			{
				result = propManager->RemovePropA(occupant);
				if (result)
					occupant->vfn_0x10();
			}
		}
		break;
	}
	case 0x74758926:
	{
		cISC4FloraSimulator *flora = city->GetFloraSimulator();
		if (flora)
		{
			cSC4BaseOccupant_004691F0 *plant = static_cast<cSC4BaseOccupant_004691F0 *>(occupant);
			cost = flora->GetCostOfOccupantDemolition(plant, 0);
			result = true;
			if (demolish)
				occupantManager->RemoveOccupant(plant, 1, 0);
		}
		break;
	}
	}
	if (totalCost)
		*totalCost = cost;
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
