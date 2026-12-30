#include <algorithm>
#include <hash_map>
#include <set>
#include "gzcom.h"

#define SLOTS4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define SLOTS16(a) SLOTS4(a##0) SLOTS4(a##1) SLOTS4(a##2) SLOTS4(a##3)

class cISC4NetworkOccupant
{
public:
	SLOTS16(slotA) SLOTS4(slotB) virtual void vfn_0x50(); virtual void vfn_0x54();
	virtual bool IsOfType(int networkType);   // +0x58
	SLOTS16(slotC) SLOTS16(slotD) SLOTS4(slotE)
	virtual void GetOccupiedCell(int &x, int &z);           // +0xEC
};
typedef std::set<cISC4NetworkOccupant *> tNetworkOccupantSet;

class cISC4TrafficSimulator
{
public:
	SLOTS4(slotA) SLOTS4(slotB) SLOTS4(slotC)
	virtual const unsigned short *GetTrafficEdgeDensity(int x, int z, int travelType, bool returnTrip);   // +0x30
};
extern cISC4TrafficSimulator *gpTrafficSimulator;   // 0x00B43DA8

// one of the four edges of an intersection cell; 0x004AFB80 counts the time down and switches the signal
struct tIntersectionEdge
{
	int type;          // 2 = signal
	bool isGreen;
	bool changesSoon;  // +0x05, less than 0.75 left
	float greenTime;
	float redTime;
	float timeLeft;    // +0x10, until the signal switches
};
struct tIntersectionInfo
{
	tIntersectionEdge edges[4];
	char pad_0x50[0x68 - 0x50];
};
struct NetworkOccupantHash { size_t operator()(cISC4NetworkOccupant *occupant) const { return reinterpret_cast<size_t>(occupant); } };
typedef std::hash_map<cISC4NetworkOccupant *, tIntersectionInfo, NetworkOccupantHash> tIntersectionMap;

extern float gSignalPhaseTime;         // 0x00B21C78
extern float gRoadSignalPhaseTime;     // 0x00B21C7C
extern float gAvenueSignalPhaseTime;   // 0x00B21C80
static const float kMaxRatio = 2.0f;   // 0x00A8FDD8
static float sMinRatio = 0.5f;         // 0x00B09584

class cSC4TrafficNetworkMap
{
public:
	SLOTS4(slotA) SLOTS4(slotB) SLOTS4(slotC) virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual cISC4NetworkOccupant **GetTileInfoAtNeighborEdge(cISC4NetworkOccupant *occupant, unsigned char edge, bool, int pathType);   // +0x3C

	void SynchronizeSignals(cISC4NetworkOccupant *occupant, tIntersectionInfo *info);

private:
	void UpdateIntersection(cISC4NetworkOccupant *occupant, tIntersectionInfo &info, bool);   // 0x004AE850

	char pad_0x04[0x24];
	tIntersectionMap mIntersections;   // +0x28
};

#pragma code_seg(".text$004B1110")
// Gives all signals that are connected to this intersection the same phase, with green times by traffic density.
// The second argument, the entry of this intersection, is not used.
void cSC4TrafficNetworkMap::SynchronizeSignals(cISC4NetworkOccupant *occupant, tIntersectionInfo *)
{
	tNetworkOccupantSet pending;
	tNetworkOccupantSet connected;
	tNetworkOccupantSet rejected;

	pending.insert(occupant);
	tNetworkOccupantSet::iterator next = pending.begin();
	while (next != pending.end())
	{
		cISC4NetworkOccupant *current = *next;
		bool hasSignal = false;
		tIntersectionMap::iterator found = mIntersections.find(current);
		if (found != mIntersections.end())
		{
			if (found->second.edges[0].type == 2)
				hasSignal = true;
			if (found->second.edges[1].type == 2)
				hasSignal = true;
			if (found->second.edges[2].type == 2)
				hasSignal = true;
			if (found->second.edges[3].type == 2)
				hasSignal = true;
		}
		if (!hasSignal)
			rejected.insert(current);
		else
		{
			connected.insert(current);
			for (int edge = 0; edge < 4; edge++)
			{
				cISC4NetworkOccupant **link = GetTileInfoAtNeighborEdge(current, edge, true, 1);
				if (link)
				{
					cISC4NetworkOccupant *neighbor = *link;
					if (mIntersections.count(neighbor) && connected.find(neighbor) == connected.end() && rejected.find(neighbor) == rejected.end())
						pending.insert(neighbor);
				}
			}
		}
		pending.erase(next);
		next = pending.begin();
	}
	if (connected.empty())
		return;

	int alongTraffic = 0;
	int acrossTraffic = 0;
	tNetworkOccupantSet::iterator last = connected.end();   // codegen-only: read once for both loops; known only from the bytes
	for (tNetworkOccupantSet::iterator it = connected.begin(); it != last; ++it)
	{
		cISC4TrafficSimulator *simulator = gpTrafficSimulator;   // codegen-only: read before the cell; known only from the bytes
		int x, z;
		(*it)->GetOccupiedCell(x, z);
		const unsigned short *traffic = simulator->GetTrafficEdgeDensity(x, z, 1, false);
		alongTraffic += traffic[0] + traffic[1] + traffic[2] + traffic[3] + traffic[8] + traffic[9] + traffic[10] + traffic[11];
		acrossTraffic += traffic[4] + traffic[5] + traffic[6] + traffic[7] + traffic[12] + traffic[13] + traffic[14] + traffic[15];
	}
	float ratio;
	if (alongTraffic > 0)
	{
		if (acrossTraffic > 0)
		{
			ratio = static_cast<float>(acrossTraffic) / alongTraffic;
			ratio = std::max(std::min(ratio, kMaxRatio), sMinRatio);
		}
		else
			ratio = sMinRatio;
	}
	else if (acrossTraffic > 0)
		ratio = kMaxRatio;
	else
		ratio = 1.0f;

	float phaseTime = gSignalPhaseTime;
	if (occupant->IsOfType(0))
		phaseTime = gRoadSignalPhaseTime;
	else if (occupant->IsOfType(6))
		phaseTime = gAvenueSignalPhaseTime;
	float cycleTime = phaseTime * 2.0f;
	float alongTime = cycleTime / (ratio + 1.0f);
	float acrossTime = cycleTime - alongTime;

	bool synchronized = false;
	bool acrossIsGreen;   // state of edges 1 and 3; edges 0 and 2 have the opposite one
	float timeLeft;
	for (tNetworkOccupantSet::iterator it = connected.begin(); it != last; ++it)
	{
		cISC4NetworkOccupant *current = *it;
		tIntersectionMap::iterator found = mIntersections.find(current);
		if (found != mIntersections.end())
		{
			tIntersectionInfo &info = found->second;
			if (!synchronized)
			{
				for (int edge = 0; edge < 4 && !synchronized; edge++)
				{
					if (info.edges[edge].type == 2)
					{
						timeLeft = info.edges[edge].timeLeft;
						acrossIsGreen = info.edges[edge].isGreen;
						if (edge == 0 || edge == 2)
							acrossIsGreen = !acrossIsGreen;
						synchronized = true;
					}
				}
				if (!synchronized)
					return;
			}
			bool changed = false;
			for (int edge = 0; edge < 4; edge++)
			{
				if (info.edges[edge].type == 2)
				{
					if (edge & 1)
					{
						info.edges[edge].greenTime = acrossTime;
						info.edges[edge].redTime = alongTime;
						info.edges[edge].timeLeft = timeLeft;
						if (info.edges[edge].isGreen != acrossIsGreen)
						{
							info.edges[edge].isGreen = acrossIsGreen;
							changed = true;
						}
					}
					else
					{
						info.edges[edge].greenTime = alongTime;
						info.edges[edge].redTime = acrossTime;
						info.edges[edge].timeLeft = timeLeft;
						if (info.edges[edge].isGreen == acrossIsGreen)
						{
							changed = true;   // codegen-only: set before the state here; known only from the bytes
							info.edges[edge].isGreen = !acrossIsGreen;
						}
					}
				}
			}
			if (changed)
				UpdateIntersection(current, info, false);
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
