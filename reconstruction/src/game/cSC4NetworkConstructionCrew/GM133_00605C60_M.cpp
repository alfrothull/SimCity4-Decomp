#include <vector>
#include <list>
#include "cISC4NetworkOccupant.h"
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)

typedef std::list<cISC4NetworkOccupant *> tOccupantList;

struct sNetworkPoint { uint32_t x, z; };
struct sNetworkSegment { int start, end, type; };

void __cdecl MarkOccupants(tOccupantList *occupants, bool release);   // 0x00605B30

class cSC4NetworkConstructionCrew
{
public:
	tOccupantList::iterator FindOccupant(tOccupantList *occupants, int x, int z);   // 0x00605C60
	void AddNetworkSegment(tOccupantList *occupants, std::vector<sNetworkSegment> *newSegments, std::vector<sNetworkPoint> *newPoints);

	char pad_0x00[0x2c];                   // TODO(layout): see 0x006070C0
	tOccupantList pending;                 // +0x2c
	std::vector<sNetworkSegment> segments; // +0x30
	std::vector<sNetworkPoint> points;     // +0x3c
};

inline int GridDistance(const sNetworkPoint &a, const sNetworkPoint &b)
{
	float dz = (float)fabs((float)a.z - (float)b.z);
	float dx = (float)fabs((float)a.x - (float)b.x);
	return (int)(dz + dx);
}

// The body has to be visible (it is integrated in GM133_00605C60_M.cpp): cl keeps
// across the later calls although they live in the return slot.
#pragma code_seg(".text$00605C60")
tOccupantList::iterator cSC4NetworkConstructionCrew::FindOccupant(tOccupantList *occupants, int x, int z)
{
	tOccupantList::iterator last = occupants->end();
	for (tOccupantList::iterator it = occupants->begin(); it != last; ++it)
	{
		int cellX, cellZ;
		(*it)->GetOccupiedCell(reinterpret_cast<uint32_t &>(cellX), reinterpret_cast<uint32_t &>(cellZ));
		if (x == cellX && z == cellZ)
			return it;
	}
	return occupants->end();
}
#pragma code_seg()
#pragma code_seg(".text$00606B50")
void cSC4NetworkConstructionCrew::AddNetworkSegment(tOccupantList *occupants, std::vector<sNetworkSegment> *newSegments, std::vector<sNetworkPoint> *newPoints)
{
	if (newSegments->empty() && !occupants->empty())
	{
		MarkOccupants(occupants, false);
		return;
	}
	int firstPoint = points.size();
	int segmentCount = newSegments->size();
	for (int i = 0; i < segmentCount; i++)
	{
		sNetworkSegment &segment = (*newSegments)[i];
		int knownCount = segments.size();
		int start = segment.start;
		sNetworkPoint *newPoint = &(*newPoints)[0];
		int end = segment.end;
		bool known = false;
		for (int k = 0; k < knownCount; k++)
		{
			sNetworkPoint &knownStart = points[segments[k].start];
			sNetworkPoint &knownEnd = points[segments[k].end];
			if (knownStart.x == newPoint[start].x && knownStart.z == newPoint[start].z
				&& knownEnd.x == newPoint[end].x && knownEnd.z == newPoint[end].z
				&& segments[k].type == segment.type)
			{
				known = true;
				break;
			}
		}
		int from = start;
		int to = end;
		int step = 1;
		sNetworkPoint &firstEnd = newPoint[(*newSegments)[0].end];
		sNetworkPoint &firstStart = newPoint[(*newSegments)[0].start];
		if (GridDistance(newPoint[end], firstEnd) < GridDistance(newPoint[start], firstStart))
		{
			from = end;
			to = start;
			step = -1;
		}
		for (int j = from; j != to + step; j += step)
			points.push_back((*newPoints)[j]);
		if (!known)
		{
			segment.start += firstPoint;
			segment.end += firstPoint;
			segments.push_back(segment);
		}
	}
	int pointCount = points.size();
	for (int j = 0; j < pointCount; j++)
	{
		tOccupantList::iterator added = FindOccupant(occupants, points[j].x, points[j].z);
		if (added != occupants->end())
		{
			tOccupantList::iterator old = FindOccupant(&pending, points[j].x, points[j].z);
			if (old != pending.end())
			{
				pending.insert(old, *added);
				(*old)->Release();
				pending.erase(old);
			}
			else
				pending.insert(pending.end(), *added);
			occupants->erase(added);
		}
	}
	MarkOccupants(occupants, false);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/cSC4NetworkConstructionCrew/GM133_00605C60_M.cpp
// merge-vas: 00606B50
