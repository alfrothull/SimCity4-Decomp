// cSC4RegionalCity::ApplyConnectionChanges (name inferred): draws or removes the network connections to the neighbour
// cities that are queued in mChanges, then empties the queue and posts message 0x6AC284F3.
#include <algorithm>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

class cIGZFramework : public cIGZUnknown
{
public:
	virtual void vfn_0x0C(); virtual void vfn_0x10();
	virtual bool GetSystemService(uint32_t srvid, uint32_t riid, void **service);   // +0x14
};
cIGZFramework *RZGetFramework();   // 0x008793EC

class cIGZAllocatorService : public cIGZUnknown
{
public:
	virtual void *Allocate(uint32_t size);   // +0x0C
	virtual void Deallocate(void *block);    // +0x10
};
struct cAllocatorServiceHolder
{
	cIGZAllocatorService *service;
	cAllocatorServiceHolder() : service(0) {}
	~cAllocatorServiceHolder();   // 0x00411870
};
extern cIGZAllocatorService *gListAllocator;   // 0x00B207E4

// Node allocator of the game's lists.
template <class T> class cListAllocator
{
public:
	typedef T value_type;
	typedef size_t size_type;
	template <class U> struct rebind { typedef cListAllocator<U> other; };
	cListAllocator() {}
	template <class U> cListAllocator(const cListAllocator<U> &) {}
	static cIGZAllocatorService *Service()
	{
		if (gListAllocator == 0)
		{
			cAllocatorServiceHolder holder;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&holder.service);
			gListAllocator = holder.service;
		}
		return gListAllocator;
	}
	T *allocate(size_type n) { return (T *)Service()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service()->Deallocate(p); }
};

struct tCell
{
	int x, z;
};
struct tCellRect
{
	int left, top, right, bottom;
	int Width() const { return right - left + 1; }
	int Height() const { return bottom - top + 1; }
};

// One bit per cell, a column of 32-bit words for each x.
class cRZCellMapBool
{
public:
	cRZCellMapBool(uint32_t width, uint32_t height, const bool &fill);   // 0x004422A0
	virtual ~cRZCellMapBool()
	{
		if (mColumns)
		{
			for (uint32_t i = 0; i < mWidth; i++)
				delete[] mColumns[i];
			delete[] mColumns;
		}
	}
	void SetValue(uint32_t x, uint32_t z, bool value)
	{
		uint32_t mask = 1 << (z & 31);
		if (value)
			mColumns[x][z >> 5] |= mask;
		else
			mColumns[x][z >> 5] &= ~mask;
	}
	uint32_t mWidth, mHeight, mWordCount;
	uint32_t **mColumns;
};
class cSC4CellRegion
{
public:
	cSC4CellRegion(const tCellRect &bounds, bool fill) : mBounds(bounds), mCells(bounds.Width(), bounds.Height(), fill) {}
	void SetCell(int x, int z, bool value)
	{
		uint32_t column = x - mBounds.left, row = z - mBounds.top;
		mCells.SetValue(column, row, value);
	}

	tCellRect mBounds;
	cRZCellMapBool mCells;
};

class cISC4NetworkOccupant : public cIGZUnknown
{
public:
	virtual void vfn_0x0C(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1C(); virtual void vfn_0x20();
	virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2C(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3C(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4C(); virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual bool IsOfType(int network);   // +0x58
	virtual void vfn_0x5C(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6C(); virtual void vfn_0x70();
	virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7C(); virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88();
	virtual void vfn_0x8C(); virtual void vfn_0x90();
	virtual void SetEdgeTypesFlag(int network, uint32_t flags);   // +0x94
	virtual uint32_t GetEdgeTypesFlag(int network);   // +0x98
};
typedef cIGZUnknown cISC4Occupant;
typedef std::list<cISC4Occupant *, cListAllocator<cISC4Occupant *> > OccupantList;
class cISC4OccupantManager : public cIGZUnknown
{
public:
	virtual void vfn_0x0C(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1C(); virtual void vfn_0x20();
	virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2C(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3C(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4C(); virtual void vfn_0x50();
	virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5C(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
	virtual void vfn_0x6C(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7C(); virtual void vfn_0x80();
	virtual bool GetFirstOccupantByStandardCityCell(cISC4Occupant **occupant, int cellX, int cellZ, uint32_t type);   // +0x84
	virtual void vfn_0x88(); virtual void vfn_0x8C(); virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9C();
	virtual void vfn_0xA0();
	virtual uint32_t GetOccupants(OccupantList &occupants, const tCell &first, const tCell &last, uint32_t type, int flags);   // +0xA4
	virtual void vfn_0xA8(); virtual void vfn_0xAC(); virtual void vfn_0xB0(); virtual void vfn_0xB4(); virtual void vfn_0xB8(); virtual void vfn_0xBC();
	virtual void ReleaseOccupantList(OccupantList &occupants);   // +0xC0
};
class cISC4TrafficNetwork : public cIGZUnknown
{
public:
	virtual void vfn_0x0C(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1C(); virtual void vfn_0x20();
	virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual uint32_t GetNetworkKey(int cellX, int cellZ);   // +0x2C, 0 for a cell without a network
};
class cISC4City : public cIGZUnknown
{
public:
	virtual void vfn_0x0C(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1C(); virtual void vfn_0x20();
	virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2C(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3C(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4C(); virtual void vfn_0x50();
	virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5C(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
	virtual void vfn_0x6C(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7C(); virtual void vfn_0x80();
	virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8C(); virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98();
	virtual void vfn_0x9C();
	virtual cISC4TrafficNetwork *GetTrafficNetwork();   // +0xA0
	virtual void vfn_0xA4(); virtual void vfn_0xA8(); virtual void vfn_0xAC(); virtual void vfn_0xB0(); virtual void vfn_0xB4(); virtual void vfn_0xB8();
	virtual void vfn_0xBC(); virtual void vfn_0xC0(); virtual void vfn_0xC4(); virtual void vfn_0xC8(); virtual void vfn_0xCC(); virtual void vfn_0xD0();
	virtual void vfn_0xD4(); virtual void vfn_0xD8(); virtual void vfn_0xDC(); virtual void vfn_0xE0(); virtual void vfn_0xE4(); virtual void vfn_0xE8();
	virtual void vfn_0xEC(); virtual void vfn_0xF0(); virtual void vfn_0xF4(); virtual void vfn_0xF8(); virtual void vfn_0xFC(); virtual void vfn_0x100();
	virtual void vfn_0x104(); virtual void vfn_0x108(); virtual void vfn_0x10C(); virtual void vfn_0x110(); virtual void vfn_0x114(); virtual void vfn_0x118();
	virtual void vfn_0x11C(); virtual void vfn_0x120(); virtual void vfn_0x124(); virtual void vfn_0x128(); virtual void vfn_0x12C(); virtual void vfn_0x130();
	virtual void vfn_0x134(); virtual void vfn_0x138(); virtual void vfn_0x13C(); virtual void vfn_0x140(); virtual void vfn_0x144(); virtual void vfn_0x148();
	virtual void vfn_0x14C(); virtual void vfn_0x150(); virtual void vfn_0x154(); virtual void vfn_0x158(); virtual void vfn_0x15C(); virtual void vfn_0x160();
	virtual void vfn_0x164(); virtual void vfn_0x168(); virtual void vfn_0x16C(); virtual void vfn_0x170();
	virtual int CellCountX();   // +0x174
	virtual int CellCountZ();   // +0x178
};
class cISC4NeighborConnection;
class cISC4NeighborsSimulator : public cIGZUnknown
{
public:
	virtual void vfn_0x0C(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual bool CreateConnection(int network, int x, int z, bool isIncoming);   // +0x18
	virtual bool DeleteConnection(int network, int x, int z);   // +0x1C
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual cISC4NeighborConnection *FindConnection(int network, int x, int z);   // +0x2C
};
class cISC4NetworkTool : public cIGZUnknown
{
public:
	virtual void Init();   // +0x0C
	virtual void Shutdown();   // +0x10
	virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual bool PlaceNetworkOccupants(int startX, int startZ, int endX, int endZ, uint32_t networkFlags, cISC4NetworkTool *otherTool, bool a, int b);   // +0x1C
};
class cISC4NetworkManager : public cIGZUnknown
{
public:
	virtual void vfn_0x0C(); virtual void vfn_0x10();
	virtual cISC4NetworkTool *GetNetworkTool(int networkType, bool unique);   // +0x14
};
class cISC4OccupantFilter : public cIGZUnknown
{
public:
	virtual bool IsOccupantIncluded(cISC4Occupant *occupant);   // +0x0C
};
class cIGZSerializable : public cIGZUnknown
{
public:
	virtual bool Write(void *stream);   // +0x0C
	virtual bool Read(void *stream);    // +0x10
	virtual uint32_t GetGZCLSID();      // +0x14
};
class cISC4Demolition : public cIGZUnknown
{
public:
	virtual void vfn_0x0C(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual bool DemolishRegion(bool apply, const cSC4CellRegion &region, int mode, uint32_t flags, bool forceCells,
		cISC4OccupantFilter *extraFilter, __int64 *cost, void *occupants, void *focus, int, int);   // +0x18
};
class cISC4ZoneManager : public cIGZUnknown
{
public:
	virtual void vfn_0x0C(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1C(); virtual void vfn_0x20();
	virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual bool PlaceZone(const cSC4CellRegion &region, int zoneType, bool a, bool free, bool b, bool c, int d, int e, int f, int g);   // +0x2C
};
class cSC4OccupantFilter : public cISC4OccupantFilter, public cIGZSerializable
{
public:
	cSC4OccupantFilter();   // 0x005EA080
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
private:
	uint32_t mRefCount;
};
// Accepts the occupants of one view level (vtables 0x00A8FAD4 and 0x00A8FABC).
class cSC4ViewLevelOccupantFilter : public cSC4OccupantFilter
{
public:
	cSC4ViewLevelOccupantFilter(int viewLevel) { mViewLevel = viewLevel; }
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual bool IsOccupantIncluded(cISC4Occupant *occupant);   // 0x005E9E40
	virtual bool Write(void *stream);
	virtual bool Read(void *stream);
	virtual uint32_t GetGZCLSID();
private:
	int mViewLevel;
};
class cRZMessage2Standard : public cIGZUnknown
{
public:
	cRZMessage2Standard();                         // 0x009134D6
	static void *operator new(unsigned int size);  // 0x009133DA
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0C(); virtual void vfn_0x10();
	virtual void SetType(uint32_t type);           // +0x14
private:
	char pad_0x04[0x2C - 4];
};
class cIGZMessageServer2 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C();
	virtual void MessagePost(cRZMessage2Standard *message, int flags);   // +0x10
};
cISC4NetworkManager *GetNetworkManager();           // 0x00602680
extern bool gDriveOnLeft;                           // 0x00B21CC1, name inferred
extern cIGZMessageServer2 *gMessageServer;          // 0x00B43CCC
extern cISC4City *gCity;                            // 0x00B43CEC
extern cISC4Demolition *gDemolition;                // 0x00B43D00
extern cISC4OccupantManager *gOccupantManager;      // 0x00B43D0C
extern cISC4ZoneManager *gZoneManager;              // 0x00B43D14
extern cISC4NeighborsSimulator *gNeighborsSimulator;    // 0x00B43D8C

// One change of a connection to a neighbour city.
struct sConnectionChange
{
	int network;
	int x, z;        // the cell outside the city
	bool isAdding;
	bool IsDivided() const { return network == 3 || network == 12 || network == 8; }
	bool operator==(const sConnectionChange &other) const
	{
		return network == other.network && x == other.x && z == other.z;
	}
};
sConnectionChange *CopyConnectionChanges(sConnectionChange *first, sConnectionChange *last, sConnectionChange *result, const std::random_access_iterator_tag &, int *);   // 0x007257C0

// Removes one change and moves the later ones down; returns the place of the next one.
// codegen-only: vector::erase written out; the original calls the library's range copy here, which cl expands in erase.
__forceinline sConnectionChange *EraseChange(std::vector<sConnectionChange> &changes, sConnectionChange *position)
{
	if (position + 1 != changes.end())
		CopyConnectionChanges(position + 1, changes.end(), position, std::random_access_iterator_tag(), 0);
	changes.pop_back();
	return position;
}
// Keeps a network tool in use: shuts it down and releases it at the end.
class cNetworkToolUser
{
public:
	cNetworkToolUser(cISC4NetworkTool *networkTool) : tool(networkTool) { tool->AddRef(); }
	~cNetworkToolUser() { tool->Shutdown(); tool->Release(); }
private:
	cISC4NetworkTool *tool;
};
bool CompareConnectionChanges(const sConnectionChange &left, const sConnectionChange &right);   // 0x004A78E0

class cSC4RegionalCity
{
public:
	void ApplyConnectionChanges();
private:
	char pad_0x00[0x94];
	std::vector<sConnectionChange> mChanges;   // +0x94
};

// The network tool for a kind of connection (also the type its occupants answer to in IsOfType) and the view level of
// the network: 1 above the ground, 2 subway, 3 water pipes. False for a kind without a tool.
__forceinline bool GetToolKind(int network, int &toolKind, int &viewLevel)
{
	viewLevel = 1;
	switch (network)
	{
	case 1:
		toolKind = 1;
		return true;
	case 10:
		toolKind = 11;
		return true;
	case 2:
		toolKind = 0;
		return true;
	case 8:
		toolKind = 6;
		return true;
	case 12:
		toolKind = 12;
		return true;
	case 3:
		toolKind = 2;
		return true;
	case 7:
		toolKind = 8;
		return true;
	case 11:
		toolKind = 9;
		return true;
	case 4:
		toolKind = 5;
		return true;
	case 5:
		toolKind = 4;
		viewLevel = 3;
		return true;
	case 6:
		toolKind = 7;
		viewLevel = 2;
		return true;
	default:
		return false;
	}
}

// Draws a connection that does not exist yet; false if there is one.
// codegen-only: the parameter occupantManager beside the global gOccupantManager; known only from the bytes.
__forceinline bool DrawConnection(const sConnectionChange &change, int index, int startX, int startZ, int endX, int endZ,
	uint32_t edgeMask, uint32_t edgeFlags, int toolKind, int viewLevel, cISC4NetworkTool *tool, std::vector<bool> &drawsNetwork,
	std::vector<bool> &isIncoming, cISC4OccupantManager *occupantManager, cISC4NeighborsSimulator *neighborsSimulator)
{
	if (neighborsSimulator->FindConnection(change.network, change.x, change.z) == 0)
	{
		if (drawsNetwork[index])
		{
			cISC4TrafficNetwork *trafficNetwork = gCity->GetTrafficNetwork();
			tCellRect area;
			area.left = startX;
			area.top = startZ;
			area.right = endX;
			area.bottom = endZ;
			if (startX > endX)
			{
				area.left = endX;
				area.right = startX;
			}
			if (startZ > endZ)
			{
				area.top = endZ;
				area.bottom = startZ;
			}
			cSC4CellRegion cells(area, true);
			for (int cellX = area.left; cellX <= area.right; cellX++)
			{
				for (int cellZ = area.top; cellZ <= area.bottom; cellZ++)
				{
					if (change.network == 4)
					{
						cISC4Occupant *powerPole = 0;
						occupantManager->GetFirstOccupantByStandardCityCell(&powerPole, cellX, cellZ, 0x2890d4de);
						if (powerPole)
						{
							cells.SetCell(cellX, cellZ, false);
							powerPole->Release();
						}
						else
						{
							cISC4Occupant *powerLine = 0;
							occupantManager->GetFirstOccupantByStandardCityCell(&powerLine, cellX, cellZ, 0x0990b2ea);
							if (powerLine)
							{
								cells.SetCell(cellX, cellZ, false);
								powerLine->Release();
							}
						}
					}
					else if (trafficNetwork->GetNetworkKey(cellX, cellZ))
						cells.SetCell(cellX, cellZ, false);
				}
			}
			cRZAutoRefCount<cSC4ViewLevelOccupantFilter> filter(new cSC4ViewLevelOccupantFilter(viewLevel));
			gDemolition->DemolishRegion(true, cells, 0, 1, false, filter, 0, 0, 0, 0, 0);
			tool->Init();
			if (change.network == 4)
				gZoneManager->PlaceZone(cells, 0, true, true, false, true, 0, 0, 0, 0);
		}
		neighborsSimulator->CreateConnection(change.network, change.x, change.z, isIncoming[index]);
		if (drawsNetwork[index])
		{
			tool->PlaceNetworkOccupants(startX, startZ, endX, endZ, 0, 0, true, -1);

			bool found = false;
			OccupantList occupants;
			tCell cell;
			cell.x = startX;
			cell.z = startZ;
			occupantManager->GetOccupants(occupants, cell, cell, change.network == 4 ? 0x2890d4de : 0xc772bf98, -1);
			for (OccupantList::iterator entry = occupants.begin(); entry != occupants.end(); ++entry)
			{
				if (change.network == 4)
				{
					found = true;
					break;
				}
				cRZAutoRefCount<cISC4NetworkOccupant> networkOccupant;
				if ((*entry)->QueryInterface(0xa821ef94, networkOccupant.AsPPVoid()) && networkOccupant->IsOfType(toolKind))
				{
					found = true;
					break;
				}
			}
			occupantManager->ReleaseOccupantList(occupants);
			if (!found)
				neighborsSimulator->DeleteConnection(change.network, change.x, change.z);

			uint32_t edges = 0;
			OccupantList edgeOccupants;
			gOccupantManager->GetOccupants(edgeOccupants, cell, cell, 0xc772bf98, -1);
			for (OccupantList::iterator entry = edgeOccupants.begin(); entry != edgeOccupants.end(); ++entry)
			{
				cRZAutoRefCount<cISC4NetworkOccupant> networkOccupant;
				if ((*entry)->QueryInterface(0xa821ef94, networkOccupant.AsPPVoid()) && networkOccupant->IsOfType(toolKind))
				{
					uint32_t flags = networkOccupant->GetEdgeTypesFlag(toolKind);
					edges = flags & 0x04040404;
					flags &= ~edgeMask;
					flags |= edgeFlags;
					networkOccupant->SetEdgeTypesFlag(toolKind, flags);
				}
			}
			gOccupantManager->ReleaseOccupantList(edgeOccupants);
			if (edges)
			{
				if (edges & 0x00000004)
					--cell.x;
				else if (edges & 0x00000400)
					--cell.z;
				else if (edges & 0x00040000)
					++cell.x;
				else if (edges & 0x04000000)
					++cell.z;
				gOccupantManager->GetOccupants(edgeOccupants, cell, cell, 0xc772bf98, -1);
				for (OccupantList::iterator entry = edgeOccupants.begin(); entry != edgeOccupants.end(); ++entry)
				{
					cRZAutoRefCount<cISC4NetworkOccupant> networkOccupant;
					if ((*entry)->QueryInterface(0xa821ef94, networkOccupant.AsPPVoid()) && networkOccupant->IsOfType(toolKind))
					{
						uint32_t flags = networkOccupant->GetEdgeTypesFlag(toolKind);
						flags &= ~edgeMask;
						flags |= edgeFlags;
						networkOccupant->SetEdgeTypesFlag(toolKind, flags);
					}
				}
				gOccupantManager->ReleaseOccupantList(edgeOccupants);
			}
			tool->PlaceNetworkOccupants(startX, startZ, endX, endZ, 0, 0, true, -1);
		}
		return true;
	}
	return false;
}

// Removes an existing connection; false if there is none.
__forceinline bool RemoveConnection(const sConnectionChange &change, int startX, int startZ, uint32_t edgeMask,
	int toolKind, cISC4NetworkTool *tool, cISC4NeighborsSimulator *neighborsSimulator)
{
	if (neighborsSimulator->FindConnection(change.network, change.x, change.z) != 0)
	{
		neighborsSimulator->DeleteConnection(change.network, change.x, change.z);

		uint32_t edges = 0;
		OccupantList edgeOccupants;
		tCell cell;
		cell.x = startX;
		cell.z = startZ;
		gOccupantManager->GetOccupants(edgeOccupants, cell, cell, 0xc772bf98, -1);
		for (OccupantList::iterator entry = edgeOccupants.begin(); entry != edgeOccupants.end(); ++entry)
		{
			cRZAutoRefCount<cISC4NetworkOccupant> networkOccupant;
			if ((*entry)->QueryInterface(0xa821ef94, networkOccupant.AsPPVoid()) && networkOccupant->IsOfType(toolKind))
			{
				uint32_t flags = networkOccupant->GetEdgeTypesFlag(toolKind);
				edges = flags & 0x04040404;
				flags &= ~edgeMask;
				networkOccupant->SetEdgeTypesFlag(toolKind, flags);
			}
		}
		gOccupantManager->ReleaseOccupantList(edgeOccupants);
		if (edges)
		{
			if (edges & 0x00000004)
				--cell.x;
			else if (edges & 0x00000400)
				--cell.z;
			else if (edges & 0x00040000)
				++cell.x;
			else if (edges & 0x04000000)
				++cell.z;
			gOccupantManager->GetOccupants(edgeOccupants, cell, cell, 0xc772bf98, -1);
			for (OccupantList::iterator entry = edgeOccupants.begin(); entry != edgeOccupants.end(); ++entry)
			{
				cRZAutoRefCount<cISC4NetworkOccupant> networkOccupant;
				if ((*entry)->QueryInterface(0xa821ef94, networkOccupant.AsPPVoid()) && networkOccupant->IsOfType(toolKind))
				{
					uint32_t flags = networkOccupant->GetEdgeTypesFlag(toolKind);
					flags &= ~edgeMask;
					networkOccupant->SetEdgeTypesFlag(toolKind, flags);
				}
			}
			gOccupantManager->ReleaseOccupantList(edgeOccupants);
		}
		tool->Init();
		tool->PlaceNetworkOccupants(startX, startZ, startX, startZ, 0, 0, true, -1);
		return true;
	}
	return false;
}

// Draws or removes a connection with its tool; false if nothing changed.
__forceinline bool DrawOrRemoveConnection(const sConnectionChange &change, int index, int startX, int startZ, int endX, int endZ,
	uint32_t edgeMask, uint32_t edgeFlags, int toolKind, int viewLevel, cISC4NetworkTool *tool, std::vector<bool> &drawsNetwork,
	std::vector<bool> &isIncoming, cISC4OccupantManager *occupantManager, cISC4NeighborsSimulator *neighborsSimulator)
{
	if (change.isAdding)
		return DrawConnection(change, index, startX, startZ, endX, endZ, edgeMask, edgeFlags, toolKind, viewLevel, tool,
			drawsNetwork, isIncoming, occupantManager, neighborsSimulator);
	return RemoveConnection(change, startX, startZ, edgeMask, toolKind, tool, neighborsSimulator);
}

// Applies one change of a connection; false if nothing changed. The caller does not need the result.
// codegen-only: the bool results of this function, DrawConnection, RemoveConnection and DrawOrRemoveConnection; known only
// from the order of the blocks in the original.
__forceinline bool ApplyConnectionChange(const sConnectionChange &change, int index, int lastX, int lastZ,
	std::vector<bool> &drawsNetwork, std::vector<bool> &isIncoming, cISC4OccupantManager *occupantManager, cISC4NeighborsSimulator *neighborsSimulator)
{
	int side;
	int startX, startZ, endX, endZ;
	if (change.x < 0)
	{
		side = 0;
		startX = 0;
		endX = 2;
		startZ = change.z;
		endZ = startZ;
	}
	else if (change.z < 0)
	{
		side = 1;
		startZ = 0;
		endZ = 2;
		startX = change.x;
		endX = startX;
	}
	else if (change.x > lastX)
	{
		side = 2;
		startX = lastX;
		endX = lastX - 2;
		startZ = change.z;
		endZ = startZ;
	}
	else
	{
		side = 3;
		startZ = lastZ;
		endZ = lastZ - 2;
		startX = change.x;
		endX = startX;
	}
	uint32_t edgeMask = 0xff << (side * 8);
	uint32_t edgeFlags = 2 << (side * 8);
	int toolKind, viewLevel;
	if (!GetToolKind(change.network, toolKind, viewLevel))
	{
		neighborsSimulator->CreateConnection(change.network, change.x, change.z, isIncoming[index]);
		return true;
	}
	cISC4NetworkTool *tool = GetNetworkManager()->GetNetworkTool(toolKind, false);
	if (!tool)
		return false;
	cNetworkToolUser user(tool);
	return DrawOrRemoveConnection(change, index, startX, startZ, endX, endZ, edgeMask, edgeFlags, toolKind, viewLevel, tool,
		drawsNetwork, isIncoming, occupantManager, neighborsSimulator);
}

#pragma code_seg(".text$004AA6D0")
void cSC4RegionalCity::ApplyConnectionChanges()
{
	typedef std::vector<sConnectionChange>::iterator ChangeIterator;
	cISC4City *city = gCity;
	cISC4NeighborsSimulator *neighborsSimulator = gNeighborsSimulator;
	cISC4OccupantManager *occupantManager = gOccupantManager;
	int lastX = city->CellCountX() - 1;
	int lastZ = city->CellCountZ() - 1;

	// a later change of the same connection replaces the earlier one
	for (ChangeIterator it = mChanges.begin(); it != mChanges.end(); )
	{
		ChangeIterator next = it + 1;
		for (ChangeIterator other = next; other != mChanges.end(); ++other)
		{
			if (*other == *it)
			{
				next = EraseChange(mChanges, it);
				break;
			}
		}
		it = next;
	}
	std::sort(mChanges.begin(), mChanges.end(), CompareConnectionChanges);

	// the two halves of a divided network point in opposite directions; the second one draws the network for both
	int changeCount = mChanges.size();
	std::vector<bool> drawsNetwork;
	drawsNetwork.resize(changeCount, true);
	std::vector<bool> isIncoming;
	isIncoming.resize(changeCount, false);
	int halfCount = 0;
	int index = 0;
	ChangeIterator it;
	for (it = mChanges.begin(); it != mChanges.end(); ++it, ++index)
	{
		if (it->isAdding && it->IsDivided())
		{
			bool half = ++halfCount % 2 == 0;
			drawsNetwork[index] = half;
			if (it->x >= 0 && it->z <= lastZ)
				half = !half;
			if (!gDriveOnLeft)
				half = !half;
			isIncoming[index] = half;
		}
	}

	// codegen-only: ++index before ++it, the other way round than above; known only from the bytes
	index = 0;
	for (it = mChanges.begin(); it != mChanges.end(); ++index, ++it)
	{
		ApplyConnectionChange(*it, index, lastX, lastZ, drawsNetwork, isIncoming, occupantManager, neighborsSimulator);
	}
	mChanges.clear();

	cRZAutoRefCount<cRZMessage2Standard> message(new cRZMessage2Standard);
	message->SetType(0x6ac284f3);
	gMessageServer->MessagePost(message, 0);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
