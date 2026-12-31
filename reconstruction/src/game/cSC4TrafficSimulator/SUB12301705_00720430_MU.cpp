// cSC4TrafficSimulator, 0x720430: rebuilds after loading a city what is not saved: transit switches, neighbour
// connections, subnetworks, counts and the position of the step under way. Class, member and method names are partly inferred.
#include "sc4_asm.h"
#include <list>
#include <vector>
#include <map>
#include <hash_map>
#include <new>
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cISC4NeighborConnection.h"

cIGZFramework *RZGetFramework();
struct AllocHold_00720430 { cIGZAllocatorService *p; ~AllocHold_00720430(); };   // 0x411870
extern cIGZAllocatorService *gConnectionListAllocService_00720430;   // 0xB207DC

template <class T> class ConnectionListAlloc_00720430
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef ConnectionListAlloc_00720430<U> other; };
	ConnectionListAlloc_00720430() {}
	ConnectionListAlloc_00720430(const ConnectionListAlloc_00720430 &) {}
	template <class U> ConnectionListAlloc_00720430(const ConnectionListAlloc_00720430<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService *Service()
	{
		if (gConnectionListAllocService_00720430 == 0)
		{
			AllocHold_00720430 hold;
			hold.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&hold.p);
			gConnectionListAllocService_00720430 = hold.p;
		}
		return gConnectionListAllocService_00720430;
	}
	T *allocate(size_type n, const void * = 0) { return (T *)Service()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const ConnectionListAlloc_00720430<T> &, const ConnectionListAlloc_00720430<U> &) { return true; }
template <class T, class U> inline bool operator!=(const ConnectionListAlloc_00720430<T> &, const ConnectionListAlloc_00720430<U> &) { return false; }

extern cIGZAllocatorService *gOccupantListAllocService_00720430;   // 0xB207E4

template <class T> class OccupantListAlloc_00720430
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef OccupantListAlloc_00720430<U> other; };
	OccupantListAlloc_00720430() {}
	OccupantListAlloc_00720430(const OccupantListAlloc_00720430 &) {}
	template <class U> OccupantListAlloc_00720430(const OccupantListAlloc_00720430<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService *Service()
	{
		if (gOccupantListAllocService_00720430 == 0)
		{
			AllocHold_00720430 hold;
			hold.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&hold.p);
			gOccupantListAllocService_00720430 = hold.p;
		}
		return gOccupantListAllocService_00720430;
	}
	T *allocate(size_type n, const void * = 0) { return (T *)Service()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const OccupantListAlloc_00720430<T> &, const OccupantListAlloc_00720430<U> &) { return true; }
template <class T, class U> inline bool operator!=(const OccupantListAlloc_00720430<T> &, const OccupantListAlloc_00720430<U> &) { return false; }

#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot_,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

// a point in time, in processor ticks
struct cDeadline_00720430
{
	explicit cDeadline_00720430(__int64 ticks_) : ticks(ticks_) {}
	__int64 ticks;
};
const __int64 kNoTimeLimit = 0x7fffffffffffffffi64;

struct cRZRect
{
	int left, top, right, bottom;
	bool Contains(int x, int z) const { return x >= left && z >= top && x <= right && z <= bottom; }
};

// walks the cells of an area row by row, see 0x0060FC30
class cScanningIterator_00720430
{
public:
	cScanningIterator_00720430(const cRZRect &cells) : step(1), area(cells)
	{
		if (area.right < area.left)
			area.right = area.left;
		if (area.bottom < area.top)
			area.bottom = area.top;
	}
	void MoveTo(int cellX, int cellZ)               // 0x0060C860
	{
		x = cellX;
		z = cellZ;
		state = 0;
		if (!area.Contains(x, z))
			state = 2;
	}
private:
	uint8_t state;                    // 0: not started, 1: running, 2: finished
	int x, z;                         // +0x04
	int step;                         // +0x0c
	cRZRect area;                     // +0x10
};

// walks the border cells of an area, same class as in 0x006D8A90
struct cCell_00720430
{
	int x, z;
	cCell_00720430() {}
	cCell_00720430(int x_, int z_) : x(x_), z(z_) {}
};
class cBorderCellIterator_00720430
{
public:
	cBorderCellIterator_00720430() : visitAll(false), step(1) {}
	void SetArea(const cRZRect &cells)
	{
		area = cells;
		if (area.right < area.left)
			area.right = area.left;
		if (area.bottom < area.top)
			area.bottom = area.top;
		z = area.top;
		x = area.left;
		state = 0;
	}
	bool GetNext(int &cellX, int &cellZ);                       // 0x0060CEE0
private:
	uint8_t state;                    // 0: not started, 1: running, 2: finished
	bool visitAll;                    // +0x01
	int x, z;                         // +0x04
	int step;                         // +0x0c
	cRZRect area;                     // +0x10
};

struct cISCPropertyHolder_00720430;
bool GetPropertyValue_00720430(cISCPropertyHolder_00720430 *holder, uint32_t id, uint32_t &value);   // 0x5FD480
struct cISC4Occupant_00720430
{
	virtual bool QueryInterface(uint32_t riid, void **object); virtual uint32_t AddRef(); virtual uint32_t Release();
	virtual cISCPropertyHolder_00720430 *AsPropertyHolder();                // +0x0c
	V4 V1 V1 V1
	virtual bool GetBoundingCityCells(cRZRect &rect);                // +0x2c
	V1 V1 V1
	virtual void vfn_0x3c(); V4 V1
	virtual void GetCell(int &cellX, int &cellZ);                  // +0x54
};
struct cISC4NetworkOccupant_00720430                                        // 0xA821EF94
{
	V1 V1 virtual uint32_t Release(); V1
	V16 V1 V1
	virtual bool IsOfType(int network);                      // +0x58
};
typedef std::list<cISC4Occupant_00720430 *, OccupantListAlloc_00720430<cISC4Occupant_00720430 *> > OccupantList_00720430;

// a list that knows the iterators walking it
struct cLotIterator_00720430;
struct cLotList_00720430
{
	std::list<cISC4Occupant_00720430 *> lots;
	std::list<cLotIterator_00720430 *> iterators;
};
struct cLotIterator_00720430
{
	std::list<cISC4Occupant_00720430 *>::iterator current;
	cLotList_00720430 *owner;
	~cLotIterator_00720430() { if (owner) owner->iterators.remove(this); }
	void Reset() { if (owner) current = owner->lots.begin(); }
	bool GetNext(cISC4Occupant_00720430 *&lot)
	{
		if (!owner || current == owner->lots.end())
			return false;
		lot = *current++;
		return true;
	}
	static void operator delete(void *block);                      // 0x5E5620
};
struct cISC4LotManager_00720430
{
	V4 V1 V1
	virtual cISC4Occupant_00720430 *GetLot(int cellX, int cellZ, bool);     // +0x18
	V4 V4
	virtual cLotIterator_00720430 *CreateLotIterator();                     // +0x3c
	virtual uint32_t GetLotCount();                                // +0x40
};
extern cISC4LotManager_00720430 *gLotManager_00720430;                               // 0xB43D08

typedef std::list<cISC4NeighborConnection *, ConnectionListAlloc_00720430<cISC4NeighborConnection *> > NeighborConnectionList_00720430;
struct cISC4NetworkManager_00720430 { V16 virtual void GetAllConnections(NeighborConnectionList_00720430 &connections); };   // +0x40
extern cISC4NetworkManager_00720430 *gNetworkManager_00720430;                       // 0xB43D8C

struct cISC4OccupantManager_00720430
{
	V16 V16 V4 V4 V1
	virtual void GetOccupants(OccupantList_00720430 &occupants, const cCell_00720430 &first, const cCell_00720430 &last, uint32_t type, int filter);   // +0xa4
};
extern cISC4OccupantManager_00720430 *gOccupantManager_00720430;                     // 0xB43D0C

template <class T> class cRZAutoRefCount
{
public:
	~cRZAutoRefCount() { if (object) object->Release(); }
	void Clear() { if (object) { T *old = object; object = 0; old->Release(); } }
	T **AsPPObj() { Clear(); return &object; }
private:
	T *object;
};

// all places trips can start from: first the lots, then the connections to neighbour cities
class cTripSourceIterator_00720430
{
public:
	void Reset()
	{
		if (!lots)
			lots = gLotManager_00720430->CreateLotIterator();
		gNetworkManager_00720430->GetAllConnections(connections);
		lots->Reset();
		connection = connections.begin();
		state = 0;
	}
	bool GetNext(cISC4Occupant_00720430 **source, short *cellX, short *cellZ);   // 0x7107F0
private:
	cLotIterator_00720430 *lots;
	NeighborConnectionList_00720430 connections;
	NeighborConnectionList_00720430::iterator connection;
	int state;
};

struct tTransitSwitch_00720430
{
	cISC4Occupant_00720430 *occupant;
	char pad_0x04[0xc];
	bool hasCar : 1, hasBus : 1, hasRail : 1;          // +0x10
	bool counted;                                                  // +0x11
	uint8_t cellX, cellZ;                                          // +0x12
	char pad_0x14[0x20];                                           // 0x34 bytes in all, as in 0x00723AF0
};
typedef std::hash_map<uint32_t, tTransitSwitch_00720430> TransitSwitchMap_00720430;
struct tSubnetwork_00720430
{
	std::map<uint32_t, long> trips;       // the value type is a guess: any type of 4 bytes gives the same code
	int totals[4];
	tSubnetwork_00720430()
	{
		totals[0] = 0;
		totals[1] = 0;
		totals[2] = 0;
		totals[3] = 0;
	}
};
// the game's vector: resize takes the fill value by reference
class cSubnetworkVector_00720430 : public std::vector<tSubnetwork_00720430>
{
public:
	void resize(uint32_t count, const tSubnetwork_00720430 &fill)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), fill);
	}
};
struct tTransitStation_00720430 { char pad_0x00[0x1e]; bool changed; char pad_0x1f; };
struct tCellXZ_00720430
{
	uint8_t x, z;
	tCellXZ_00720430(uint8_t x_, uint8_t z_) : x(x_), z(z_) {}
	tCellXZ_00720430(const tCellXZ_00720430 &other) : x(other.x), z(other.z) {}
};
struct cSC4ResponseCurve_00720430 { float GetValue(float x); };             // 0x5F4250
struct cISC4Budget_00720430 { V4 V4 V1 V1 virtual const float &GetEffectiveness(); };   // +0x28
void RZFillDwords(void *block, uint32_t value, uint32_t count);    // 0x910003

class cSC4TrafficSimulator_00720430
{
public:
	void PrepareAfterLoad();
private:
	void ReadTransitSwitchRules(tTransitSwitch_00720430 *transitSwitch);    // 0x715CB0
	void DoConnectionsChanged(int left, int top, int right, int bottom);   // 0x71A860
	void AddNeighborConnection(int network, int cellX, int cellZ); // 0x7153C0
	void F_007138B0();
	bool HasMapExit(int cellX, int cellZ);                         // 0x70FA40
	void ClearClosedEdgeCell(cCell_00720430 cell)
	{
		if (!HasMapExit(cell.x, cell.z))
			cellFlags[cell.x + 1][cell.z + 1] = 0;
	}
	void F_0070FCE0();
	static void ConnectSubnetworks();                              // 0x7183B0
	bool AssignLots(const cDeadline_00720430 &deadline, cScanningIterator_00720430 *cells);   // 0x716180
	bool ClearTripDestinations(const cDeadline_00720430 &deadline);         // 0x70E4F0
	bool UpdateTripSources(const cDeadline_00720430 &deadline);             // 0x70F6E0
	// the same steps without a time limit
	bool AssignLots(cScanningIterator_00720430 *cells)
	{
		__int64 now;
		QueryTimeStampCounter(&now);
		return AssignLots(cDeadline_00720430(now + kNoTimeLimit), cells);
	}
	bool ClearTripDestinations()
	{
		__int64 now;
		QueryTimeStampCounter(&now);
		return ClearTripDestinations(cDeadline_00720430(now + kNoTimeLimit));
	}
	bool UpdateTripSources()
	{
		__int64 now;
		QueryTimeStampCounter(&now);
		return UpdateTripSources(cDeadline_00720430(now + kNoTimeLimit));
	}
	void UpdateMassTransitBudget();                                // 0x70DA40
	void UpdateRoadsBudget();                                      // 0x70D8A0

	char pad_0x00[0x20];
	int edgeX, edgeZ;                                              // +0x20: just outside the city
	int lastX, lastZ;                                              // +0x28
	char pad_0x30[0x1c];
	std::vector<std::vector<uint8_t> > cellFlags;                  // +0x4c, one cell of border on each side
	char pad_0x58[8];
	uint16_t nextSubnetworkId;                                     // +0x60
	cSubnetworkVector_00720430 workingSubnetworks;                          // +0x64
	cSubnetworkVector_00720430 subnetworks;                                 // +0x70
	char pad_0x7c[0x88];
	std::list<tTransitStation_00720430> transitStations;                    // +0x104
	char pad_0x108[4];
	std::list<tTransitStation_00720430>::iterator stationIterator;          // +0x10c
	char pad_0x110[0x14];
	int field_0x124;
	char pad_0x128[0x74];
	bool needsNetworkCount;                                        // +0x19c
	std::multimap<uint32_t, tCellXZ_00720430> lotCells;                     // +0x1a0
	char pad_0x1ac[4];
	int lotCounts[4];                                              // +0x1b0, by purpose
	char pad_0x1c0[0x70c - 0x1c0];
	TransitSwitchMap_00720430 transitSwitches;                              // +0x70c
	float roadEffect;                                              // +0x720
	char pad_0x724[4];
	cISC4Budget_00720430 *budget;                                           // +0x728
	char pad_0x72c[0x14];
	int networkCounts[13];                                         // +0x740
	char pad_0x774[0xa0];
	int state;                                                     // +0x814
	cScanningIterator_00720430 *cellIterator;                               // +0x818
	char pad_0x81c[0x30];
	cRZAutoRefCount<cISC4Occupant_00720430> tripSource;                     // +0x84c
	char pad_0x850[0x34];
	int field_0x884;
	char pad_0x888[0x7c];
	cLotIterator_00720430 *lotIterator;                                     // +0x904
	cTripSourceIterator_00720430 *tripSourceIterator;                       // +0x908
	short currentX, currentZ;                                      // +0x90c
	char pad_0x910[0x1c];
	uint32_t lotsPerMonthPart;                                     // +0x92c
	char pad_0x930[0xd10 - 0x930];
	cSC4ResponseCurve_00720430 roadCurve;                                   // +0xd10
};

#pragma code_seg(".text$00720430")
void cSC4TrafficSimulator_00720430::PrepareAfterLoad()
{
	for (TransitSwitchMap_00720430::iterator i = transitSwitches.begin(); i != transitSwitches.end(); ++i)
		ReadTransitSwitchRules(&i->second);
	for (TransitSwitchMap_00720430::iterator j = transitSwitches.begin(); j != transitSwitches.end(); ++j)
	{
		tTransitSwitch_00720430 &transitSwitch = j->second;
		// The binary shifts the bit out and stores it as a bool (0x007204E4 to 0x007204EC) that nothing reads: the temporary a
		// reference to a bit field is bound to. Without the reference cl only tests the bit. The reference is inferred from this store.
		const bool &isRailSwitch = transitSwitch.hasRail;
		if (isRailSwitch)
		{
			if (!transitSwitch.counted)
			{
				transitSwitch.counted = true;
				cRZRect rect;
				transitSwitch.occupant->GetBoundingCityCells(rect);
				transitSwitch.cellX = rect.left;
				transitSwitch.cellZ = rect.top;
			}
		}
		else
			transitSwitch.counted = false;
	}
	DoConnectionsChanged(0, 0, lastX, lastZ);

	NeighborConnectionList_00720430 connections;
	gNetworkManager_00720430->GetAllConnections(connections);
	NeighborConnectionList_00720430::iterator last = connections.end();
	for (NeighborConnectionList_00720430::iterator c = connections.begin(); c != last; ++c)
	{
		cISC4NeighborConnection *connection = *c;
		int cellX, cellZ;
		connection->GetConnectionCell(cellX, cellZ);
		AddNeighborConnection(connection->GetType(), cellX, cellZ);
	}
	F_007138B0();

	{
		cRZRect border = { -1, -1, edgeX, edgeZ };
		cBorderCellIterator_00720430 borderCells;
		borderCells.SetArea(border);
		int cellX, cellZ;
		while (borderCells.GetNext(cellX, cellZ))
			ClearClosedEdgeCell(cCell_00720430(cellX, cellZ));
	}
	F_0070FCE0();
	ConnectSubnetworks();

	workingSubnetworks.clear();
	tSubnetwork_00720430 empty;
	workingSubnetworks.resize(nextSubnetworkId, empty);
	{
		cRZRect city = { 0, 0, lastX, lastZ };
		cScanningIterator_00720430 cells(city);
		cells.MoveTo(0, 0);
		while (!AssignLots(&cells))
			;
	}
	subnetworks = workingSubnetworks;
	if (state == 12 || state == 13)
		state = 8;
	roadEffect = roadCurve.GetValue(budget->GetEffectiveness() * 100.0f);

	if (needsNetworkCount)
	{
		OccupantList_00720430 occupants;
		cCell_00720430 first(0, 0);
		cCell_00720430 last(lastX, lastZ);
		gOccupantManager_00720430->GetOccupants(occupants, first, last, 0xc772bf98, -1);
		OccupantList_00720430::iterator lastOccupant = occupants.end();
		for (OccupantList_00720430::iterator o = occupants.begin(); o != lastOccupant; ++o)
		{
			cISC4Occupant_00720430 *occupant = *o;
			cISC4NetworkOccupant_00720430 *networkOccupant;
			if (occupant->QueryInterface(0xa821ef94, reinterpret_cast<void **>(&networkOccupant)))
			{
				for (int network = 0; network < 13; ++network)
				{
					if (networkOccupant->IsOfType(network))
						++networkCounts[network];
				}
				networkOccupant->Release();
			}
			occupant->Release();
		}
		needsNetworkCount = false;
	}

	// bring the step that was under way when the city was saved back to where it was
	switch (state)
	{
		case 1:
		case 14:
			RZFillDwords(lotCounts, 0, 4);
			cellIterator->MoveTo(0, 0);
			while (!ClearTripDestinations())
				;
			cellIterator->MoveTo(0, 0);
			while (!UpdateTripSources())
				;
			state = 0;
			break;
		case 15:
		{
			lotIterator->Reset();
			cISC4Occupant_00720430 *lot = gLotManager_00720430->GetLot(currentX, currentZ, false);
			if (lot)
			{
				cISC4Occupant_00720430 *next = 0;
				while (lotIterator->GetNext(next) && next != lot)
					;
				if (next != lot)
					lotIterator->Reset();
			}
			break;
		}
		case 16:
		case 17:
		case 18:
		{
			field_0x884 = 0;
			tripSourceIterator->Reset();
			for (;;)
			{
				short cellX, cellZ;
				if (!tripSourceIterator->GetNext(tripSource.AsPPObj(), &cellX, &cellZ))
				{
					tripSourceIterator->Reset();
					tripSource.Clear();
					break;
				}
				if (cellX == currentX && cellZ == currentZ)
					break;
			}
			break;
		}
		case 19:
		{
			std::list<tTransitStation_00720430>::iterator lastStation = transitStations.end();
			for (std::list<tTransitStation_00720430>::iterator s = transitStations.begin(); s != lastStation; ++s)
				s->changed = true;
			stationIterator = transitStations.begin();
			field_0x124 = 0;
			break;
		}
	}

	lotCells.clear();
	cLotIterator_00720430 *lots = gLotManager_00720430->CreateLotIterator();
	cISC4Occupant_00720430 *lot;
	while (lots->GetNext(lot))
	{
		uint32_t id;
		if (GetPropertyValue_00720430(lot->AsPropertyHolder(), 0x691c863c, id))
		{
			int cellX, cellZ;
			lot->GetCell(cellX, cellZ);
			lotCells.insert(std::make_pair(id, tCellXZ_00720430(cellX, cellZ)));
		}
	}
	delete lots;
	lotsPerMonthPart = gLotManager_00720430->GetLotCount() / 18;
	UpdateMassTransitBudget();
	UpdateRoadsBudget();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
