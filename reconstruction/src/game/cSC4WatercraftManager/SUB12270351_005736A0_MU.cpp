// cSC4WatercraftManager_005736A0::DoAnimationTick (vtable slot 63): drops unused boats of the ferry stations, resolves
// boats whose paths cross, brings the ferry trips of every station up to date and launches missing boats.
#include <hash_map>
#include <list>
#include <vector>
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	cRZAutoRefCount(const cRZAutoRefCount &other) : p(other.p) { if (p) p->AddRef(); }
	~cRZAutoRefCount() { if (p) p->Release(); }
	cRZAutoRefCount &operator=(const cRZAutoRefCount &other)
	{
		if (&other != this)
			*this = other.p;
		return *this;
	}
	cRZAutoRefCount &operator=(T *object)
	{
		if (object != p)
		{
			T *old = p;
			if (object)
				object->AddRef();
			p = object;
			if (old)
				old->Release();
		}
		return *this;
	}
	void Reset()
	{
		T *old = p;
		if (old)
		{
			p = 0;
			old->Release();
		}
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }

	T *p;
};

extern float DAT_00b22a80_005736A0;
struct cS3DVector3_005736A0
{
	float x, y, z;
	cS3DVector3_005736A0() : x(DAT_00b22a80_005736A0), y(DAT_00b22a80_005736A0), z(DAT_00b22a80_005736A0) {}
	cS3DVector3_005736A0(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_005736A0(const cS3DVector3_005736A0 &other) : x(other.x), y(other.y), z(other.z) {}
	cS3DVector3_005736A0 &operator=(const cS3DVector3_005736A0 &other) { x = other.x; y = other.y; z = other.z; return *this; }
	cS3DVector3_005736A0 &operator+=(const cS3DVector3_005736A0 &other) { x += other.x; y += other.y; z += other.z; return *this; }
};
inline cS3DVector3_005736A0 operator*(const cS3DVector3_005736A0 &v, float scale) { return cS3DVector3_005736A0(v.x * scale, v.y * scale, v.z * scale); }
inline cS3DVector3_005736A0 operator-(const cS3DVector3_005736A0 &a, const cS3DVector3_005736A0 &b) { return cS3DVector3_005736A0(a.x - b.x, a.y - b.y, a.z - b.z); }

class cISCPropertyHolder_005736A0
{
public:
	virtual void vfn_0x00_005736A0(); virtual void vfn_0x04_005736A0(); virtual void vfn_0x08_005736A0();
	virtual bool HasProperty(uint32_t id);   // +0x0C
};

class cISC4Occupant_005736A0
{
public:
	virtual bool QueryInterface(uint32_t id, void **object);
	virtual uint32_t AddRef();   // +0x04
	virtual uint32_t Release();   // +0x08
	virtual void vfn_0x0C_005736A0(); virtual void vfn_0x10_005736A0(); virtual void vfn_0x14_005736A0();
	virtual cISCPropertyHolder_005736A0 *AsPropertyHolder();   // +0x18
	virtual void vfn_0x1C_005736A0();
	virtual void GetPosition_005736A0(cS3DVector3_005736A0 *position);   // +0x20
	virtual void vfn_0x24_005736A0(); virtual void vfn_0x28_005736A0();
	virtual void vfn_0x2C_005736A0(); virtual void vfn_0x30_005736A0(); virtual void vfn_0x34_005736A0(); virtual void vfn_0x38_005736A0();
	virtual void vfn_0x3C_005736A0(); virtual void vfn_0x40_005736A0(); virtual void vfn_0x44_005736A0(); virtual void vfn_0x48_005736A0();
	virtual void vfn_0x4C_005736A0(); virtual void vfn_0x50_005736A0(); virtual void vfn_0x54_005736A0(); virtual void vfn_0x58_005736A0();
	virtual void vfn_0x5C_005736A0(); virtual void vfn_0x60_005736A0(); virtual void vfn_0x64_005736A0(); virtual void vfn_0x68_005736A0();
	virtual void vfn_0x6C_005736A0(); virtual void vfn_0x70_005736A0(); virtual void vfn_0x74_005736A0(); virtual void vfn_0x78_005736A0();
	virtual void vfn_0x7C_005736A0(); virtual void vfn_0x80_005736A0(); virtual void vfn_0x84_005736A0(); virtual void vfn_0x88_005736A0();
	virtual uint32_t vfn_0x8C();   // +0x8C
};

struct cRouteBytes_005736A0 : public std::vector<uint8_t>
{
	cRouteBytes_005736A0() {}
	// codegen-only: noinline, the binary calls this copy constructor (0x00459E80) everywhere in this function
	__declspec(noinline) cRouteBytes_005736A0(const cRouteBytes_005736A0 &other) : std::vector<uint8_t>(other) {}
};

// (one ferry route as the traffic simulator reports it: 0x34 bytes)
struct cFerryTrip_005736A0
{
	cFerryTrip_005736A0() {}
	cFerryTrip_005736A0(const cFerryTrip_005736A0 &other);              // 0x0056D770
	cFerryTrip_005736A0 &operator=(const cFerryTrip_005736A0 &other);   // 0x0056D7F0

	cRZAutoRefCount<cISC4Occupant_005736A0> from;   // +0x00
	cRZAutoRefCount<cISC4Occupant_005736A0> to;     // +0x04
	int field_0x08;
	uint16_t field_0x0c, field_0x0e, field_0x10, field_0x12;
	bool leavesCity;                       // +0x14
	uint16_t edgeX, edgeZ;                 // +0x16
	cRouteBytes_005736A0 route;                     // +0x1c
	cRouteBytes_005736A0 returnRoute;               // +0x28
};

// 0x0056D770
inline cFerryTrip_005736A0::cFerryTrip_005736A0(const cFerryTrip_005736A0 &other)
	: from(other.from), to(other.to), field_0x08(other.field_0x08), field_0x0c(other.field_0x0c), field_0x0e(other.field_0x0e),
	field_0x10(other.field_0x10), field_0x12(other.field_0x12), leavesCity(other.leavesCity), edgeX(other.edgeX), edgeZ(other.edgeZ),
	route(other.route), returnRoute(other.returnRoute)
{
}

// 0x0056D7F0
inline cFerryTrip_005736A0 &cFerryTrip_005736A0::operator=(const cFerryTrip_005736A0 &other)
{
	from = other.from;
	to = other.to;
	field_0x08 = other.field_0x08;
	field_0x0c = other.field_0x0c;
	field_0x0e = other.field_0x0e;
	field_0x10 = other.field_0x10;
	field_0x12 = other.field_0x12;
	leavesCity = other.leavesCity;
	edgeX = other.edgeX;
	edgeZ = other.edgeZ;
	route = other.route;
	returnRoute = other.returnRoute;
	return *this;
}

// (a boat's way over a route: 0x34 bytes)
struct cFerryCourse_005736A0
{
	cRZAutoRefCount<cISC4Occupant_005736A0> station;
	cRouteBytes_005736A0 route;            // +0x04
	cS3DVector3_005736A0 position;         // +0x10
	cS3DVector3_005736A0 direction;        // +0x1c
	bool field_0x28;
	int cellsTravelled;           // +0x2c
	bool field_0x30, active;
};

struct cPathStep_005736A0 { int x, z, field_0x08, field_0x0c; };

class cSC4Watercraft_005736A0
{
public:
	virtual void vfn_0x00_005736A0();
	virtual uint32_t AddRef();   // +0x04
	virtual uint32_t Release();   // +0x08
	virtual void vfn_0x0C_005736A0(); virtual void vfn_0x10_005736A0(); virtual void vfn_0x14_005736A0(); virtual void vfn_0x18_005736A0();
	virtual void vfn_0x1C_005736A0(); virtual void vfn_0x20_005736A0(); virtual void vfn_0x24_005736A0(); virtual void vfn_0x28_005736A0();
	virtual void vfn_0x2C_005736A0(); virtual void vfn_0x30_005736A0(); virtual void vfn_0x34_005736A0(); virtual void vfn_0x38_005736A0();
	virtual void vfn_0x3C_005736A0(); virtual void vfn_0x40_005736A0();
	virtual float GetRadius();   // +0x44
	virtual void vfn_0x48_005736A0();
	virtual void vfn_0x4C_005736A0(); virtual void vfn_0x50_005736A0(); virtual void vfn_0x54_005736A0(); virtual void vfn_0x58_005736A0();
	virtual void vfn_0x5C_005736A0(); virtual void vfn_0x60_005736A0(); virtual void vfn_0x64_005736A0(); virtual void vfn_0x68_005736A0();
	virtual void vfn_0x6C_005736A0(); virtual void vfn_0x70_005736A0(); virtual void vfn_0x74_005736A0(); virtual void vfn_0x78_005736A0();
	virtual void vfn_0x7C_005736A0(); virtual void vfn_0x80_005736A0(); virtual void vfn_0x84_005736A0(); virtual void vfn_0x88_005736A0();
	virtual void vfn_0x8C(); virtual void vfn_0x90_005736A0(); virtual void vfn_0x94_005736A0(); virtual void vfn_0x98_005736A0();
	virtual void vfn_0x9C_005736A0(); virtual void vfn_0xA0_005736A0(); virtual void vfn_0xA4_005736A0(); virtual void vfn_0xA8_005736A0();
	virtual void vfn_0xAC_005736A0(); virtual void vfn_0xB0_005736A0(); virtual void vfn_0xB4_005736A0(); virtual void vfn_0xB8_005736A0();
	virtual void vfn_0xBC_005736A0(); virtual void vfn_0xC0_005736A0(); virtual void vfn_0xC4_005736A0(); virtual void vfn_0xC8_005736A0();
	virtual void vfn_0xCC_005736A0();
	virtual void PushState(int state, int, float duration, int, int, int, int);   // +0xD0
	void SetCourses(cFerryCourse_005736A0 outbound, cFerryCourse_005736A0 inbound, bool start);   // 0x0056F670
	bool TruncatePath(int stepIndex);                                          // 0x0056D5F0
	uint8_t pad_0x004[0x2a4 - 4];
	std::vector<cPathStep_005736A0> path;                                               // +0x2a4
};

struct cFerryTripInfo_005736A0
{
	cRZAutoRefCount<cSC4Watercraft_005736A0> boat;   // +0x00
	cFerryTrip_005736A0 trip;                        // +0x04
	bool boatIsReturning;                   // +0x38
};

struct cFerryStation_005736A0
{
	cRZAutoRefCount<cSC4Watercraft_005736A0> boats[2];   // +0x00
	std::vector<cFerryTripInfo_005736A0> trips;          // +0x08
	cISC4Occupant_005736A0 *dock;                        // +0x14
};

struct cOccupantHash_005736A0
{
	size_t operator()(const cRZAutoRefCount<cISC4Occupant_005736A0> &occupant) const { return reinterpret_cast<size_t>(occupant.p); }
};
typedef std::hash_map<cRZAutoRefCount<cISC4Occupant_005736A0>, cFerryStation_005736A0, cOccupantHash_005736A0> cFerryStationMap_005736A0;
typedef std::hash_map<cRZAutoRefCount<cISC4Occupant_005736A0>, cRZAutoRefCount<cSC4Watercraft_005736A0>, cOccupantHash_005736A0> cHarborMap_005736A0;

class cISC4TrafficSimulator_005736A0
{
public:
	virtual void vfn_0x00_005736A0(); virtual void vfn_0x04_005736A0(); virtual void vfn_0x08_005736A0(); virtual void vfn_0x0C_005736A0();
	virtual void vfn_0x10_005736A0(); virtual void vfn_0x14_005736A0(); virtual void vfn_0x18_005736A0(); virtual void vfn_0x1C_005736A0();
	virtual void vfn_0x20_005736A0(); virtual void vfn_0x24_005736A0(); virtual void vfn_0x28_005736A0(); virtual void vfn_0x2C_005736A0();
	virtual void vfn_0x30_005736A0(); virtual void vfn_0x34_005736A0(); virtual void vfn_0x38_005736A0(); virtual void vfn_0x3C_005736A0();
	virtual void vfn_0x40_005736A0(); virtual void vfn_0x44_005736A0(); virtual void vfn_0x48_005736A0(); virtual void vfn_0x4C_005736A0();
	virtual void vfn_0x50_005736A0(); virtual void vfn_0x54_005736A0(); virtual void vfn_0x58_005736A0(); virtual void vfn_0x5C_005736A0();
	virtual void vfn_0x60_005736A0(); virtual void vfn_0x64_005736A0(); virtual void vfn_0x68_005736A0(); virtual void vfn_0x6C_005736A0();
	virtual void vfn_0x70_005736A0(); virtual void vfn_0x74_005736A0(); virtual void vfn_0x78_005736A0();
	virtual void GetFerryRoutesInUse(std::list<cFerryTrip_005736A0> &trips);   // +0x7C
};

class cISC4City_005736A0
{
public:
	virtual void vfn_0x00_005736A0(); virtual void vfn_0x04_005736A0(); virtual void vfn_0x08_005736A0(); virtual void vfn_0x0C_005736A0();
	virtual void vfn_0x10_005736A0(); virtual void vfn_0x14_005736A0(); virtual void vfn_0x18_005736A0(); virtual void vfn_0x1C_005736A0();
	virtual void vfn_0x20_005736A0(); virtual void vfn_0x24_005736A0(); virtual void vfn_0x28_005736A0(); virtual void vfn_0x2C_005736A0();
	virtual void vfn_0x30_005736A0(); virtual void vfn_0x34_005736A0(); virtual void vfn_0x38_005736A0(); virtual void vfn_0x3C_005736A0();
	virtual void vfn_0x40_005736A0(); virtual void vfn_0x44_005736A0(); virtual void vfn_0x48_005736A0(); virtual void vfn_0x4C_005736A0();
	virtual void vfn_0x50_005736A0(); virtual void vfn_0x54_005736A0(); virtual void vfn_0x58_005736A0(); virtual void vfn_0x5C_005736A0();
	virtual void vfn_0x60_005736A0(); virtual void vfn_0x64_005736A0(); virtual void vfn_0x68_005736A0(); virtual void vfn_0x6C_005736A0();
	virtual void vfn_0x70_005736A0(); virtual void vfn_0x74_005736A0(); virtual void vfn_0x78_005736A0(); virtual void vfn_0x7C_005736A0();
	virtual void vfn_0x80_005736A0(); virtual void vfn_0x84_005736A0(); virtual void vfn_0x88_005736A0(); virtual void vfn_0x8C();
	virtual void vfn_0x90_005736A0(); virtual void vfn_0x94_005736A0(); virtual void vfn_0x98_005736A0(); virtual void vfn_0x9C_005736A0();
	virtual void vfn_0xA0_005736A0(); virtual void vfn_0xA4_005736A0(); virtual void vfn_0xA8_005736A0(); virtual void vfn_0xAC_005736A0();
	virtual void vfn_0xB0_005736A0(); virtual void vfn_0xB4_005736A0(); virtual void vfn_0xB8_005736A0(); virtual void vfn_0xBC_005736A0();
	virtual void vfn_0xC0_005736A0(); virtual void vfn_0xC4_005736A0(); virtual void vfn_0xC8_005736A0(); virtual void vfn_0xCC_005736A0();
	virtual void vfn_0xD0_005736A0(); virtual void vfn_0xD4_005736A0(); virtual void vfn_0xD8_005736A0(); virtual void vfn_0xDC_005736A0();
	virtual void vfn_0xE0_005736A0(); virtual void vfn_0xE4_005736A0(); virtual void vfn_0xE8_005736A0(); virtual void vfn_0xEC_005736A0();
	virtual void vfn_0xF0_005736A0(); virtual void vfn_0xF4_005736A0(); virtual void vfn_0xF8_005736A0(); virtual void vfn_0xFC_005736A0();
	virtual void vfn_0x100_005736A0(); virtual void vfn_0x104_005736A0(); virtual void vfn_0x108_005736A0(); virtual void vfn_0x10C_005736A0();
	virtual void vfn_0x110_005736A0();
	virtual cISC4TrafficSimulator_005736A0 *GetTrafficSimulator();   // +0x114
	virtual void vfn_0x118_005736A0(); virtual void vfn_0x11C_005736A0(); virtual void vfn_0x120_005736A0(); virtual void vfn_0x124_005736A0();
	virtual void vfn_0x128_005736A0(); virtual void vfn_0x12C_005736A0(); virtual void vfn_0x130_005736A0(); virtual void vfn_0x134_005736A0();
	virtual void vfn_0x138_005736A0(); virtual void vfn_0x13C_005736A0(); virtual void vfn_0x140_005736A0(); virtual void vfn_0x144_005736A0();
	virtual void vfn_0x148_005736A0(); virtual void vfn_0x14C_005736A0(); virtual void vfn_0x150_005736A0(); virtual void vfn_0x154_005736A0();
	virtual void vfn_0x158_005736A0(); virtual void vfn_0x15C_005736A0(); virtual void vfn_0x160_005736A0(); virtual void vfn_0x164_005736A0();
	virtual void vfn_0x168_005736A0(); virtual void vfn_0x16C_005736A0(); virtual void vfn_0x170_005736A0(); virtual void vfn_0x174_005736A0();
	virtual void vfn_0x178_005736A0(); virtual void vfn_0x17C_005736A0(); virtual void vfn_0x180_005736A0();
	virtual void CellCenterToPosition(int cellX, int cellZ, float *x, float *z);   // +0x184
};
extern cISC4City_005736A0 *DAT_00b43cec_005736A0;

class cISTETerrain_005736A0
{
public:
	virtual void vfn_0x00_005736A0(); virtual void vfn_0x04_005736A0(); virtual void vfn_0x08_005736A0(); virtual void vfn_0x0C_005736A0();
	virtual void vfn_0x10_005736A0(); virtual void vfn_0x14_005736A0(); virtual void vfn_0x18_005736A0(); virtual void vfn_0x1C_005736A0();
	virtual void vfn_0x20_005736A0(); virtual void vfn_0x24_005736A0(); virtual void vfn_0x28_005736A0(); virtual void vfn_0x2C_005736A0();
	virtual void vfn_0x30_005736A0(); virtual void vfn_0x34_005736A0(); virtual void vfn_0x38_005736A0(); virtual void vfn_0x3C_005736A0();
	virtual void vfn_0x40_005736A0(); virtual void vfn_0x44_005736A0(); virtual void vfn_0x48_005736A0(); virtual void vfn_0x4C_005736A0();
	virtual void vfn_0x50_005736A0(); virtual void vfn_0x54_005736A0(); virtual void vfn_0x58_005736A0(); virtual void vfn_0x5C_005736A0();
	virtual void vfn_0x60_005736A0(); virtual void vfn_0x64_005736A0(); virtual void vfn_0x68_005736A0(); virtual void vfn_0x6C_005736A0();
	virtual void vfn_0x70_005736A0();
	virtual float GetSeaLevel();   // +0x74
};
extern cISTETerrain_005736A0 *DAT_00b43cf4_005736A0;

class cSC4AutomataManager_005736A0
{
public:
	virtual void vfn_0x00_005736A0(); virtual void vfn_0x04_005736A0(); virtual void vfn_0x08_005736A0(); virtual void vfn_0x0C_005736A0();
	virtual void vfn_0x10_005736A0(); virtual void vfn_0x14_005736A0(); virtual void vfn_0x18_005736A0(); virtual void vfn_0x1C_005736A0();
	virtual void vfn_0x20_005736A0(); virtual void vfn_0x24_005736A0(); virtual void vfn_0x28_005736A0(); virtual void vfn_0x2C_005736A0();
	virtual void vfn_0x30_005736A0();
	virtual bool IsDrivingMode_005736A0();   // +0x34
	virtual void vfn_0x38_005736A0(); virtual void vfn_0x3C_005736A0(); virtual void vfn_0x40_005736A0(); virtual void vfn_0x44_005736A0();
	virtual void vfn_0x48_005736A0(); virtual void vfn_0x4C_005736A0(); virtual void vfn_0x50_005736A0(); virtual void vfn_0x54_005736A0();
	virtual void vfn_0x58_005736A0(); virtual void vfn_0x5C_005736A0(); virtual void vfn_0x60_005736A0(); virtual void vfn_0x64_005736A0();
	virtual void vfn_0x68_005736A0(); virtual void vfn_0x6C_005736A0(); virtual void vfn_0x70_005736A0(); virtual void vfn_0x74_005736A0();
	virtual void vfn_0x78_005736A0(); virtual void vfn_0x7C_005736A0(); virtual void vfn_0x80_005736A0(); virtual void vfn_0x84_005736A0();
	virtual void vfn_0x88_005736A0(); virtual void vfn_0x8C(); virtual void vfn_0x90_005736A0(); virtual void vfn_0x94_005736A0();
	virtual void vfn_0x98_005736A0(); virtual void vfn_0x9C_005736A0(); virtual void vfn_0xA0_005736A0(); virtual void vfn_0xA4_005736A0();
	virtual void vfn_0xA8_005736A0(); virtual void vfn_0xAC_005736A0(); virtual void vfn_0xB0_005736A0(); virtual void vfn_0xB4_005736A0();
	virtual void vfn_0xB8_005736A0(); virtual void vfn_0xBC_005736A0(); virtual void vfn_0xC0_005736A0(); virtual void vfn_0xC4_005736A0();
	virtual void vfn_0xC8_005736A0(); virtual void vfn_0xCC_005736A0(); virtual void vfn_0xD0_005736A0(); virtual void vfn_0xD4_005736A0();
	virtual void vfn_0xD8_005736A0(); virtual void vfn_0xDC_005736A0(); virtual void vfn_0xE0_005736A0(); virtual void vfn_0xE4_005736A0();
	virtual void vfn_0xE8_005736A0(); virtual void vfn_0xEC_005736A0(); virtual void vfn_0xF0_005736A0(); virtual void vfn_0xF4_005736A0();
	virtual void vfn_0xF8_005736A0();
	virtual void DoAnimationTick(uint32_t tick, float elapsed);   // +0xFC
	void UpdateSimSpeed_005736A0();                  // 0x00507BF0
	
	protected:
	uint8_t pad_0x004[0x44 - 4];
	std::list<cSC4Watercraft_005736A0 *> automata;   // +0x44
};

struct sRouteCell_005736A0
{
	short x, z;
	uint8_t inFlags, outFlags, isStep, entryEdge, exitEdge, field_0x09;
};

class cSC4CompressedRouteReader_005736A0
{
public:
	void Open(const cRouteBytes_005736A0 *route);   // 0x006D64B0
	bool GetNext(sRouteCell_005736A0 *cell);        // 0x006D6510

	const cRouteBytes_005736A0 *bytes;
	const uint8_t *next;
	uint8_t stepsLeft, stepIndex, stepBits;
	bool done;
	sRouteCell_005736A0 cell;   // +0x0c
};

class cSC4WatercraftManager_005736A0 : public cSC4AutomataManager_005736A0
{
public:
	virtual void DoAnimationTick(uint32_t tick, float elapsed);

protected:
	bool GetDockPosition_005736A0(cISC4Occupant_005736A0 *dock, cS3DVector3_005736A0 *position, cS3DVector3_005736A0 *direction, bool alongSide);   // 0x00568CE0
	bool ClearToLaunchBoat_005736A0(int x, int z, int radius);                                                 // 0x00568FD0
	int GetPathPriority_005736A0(cSC4Watercraft_005736A0 *boat);             // 0x00566E60
	void UpdateBoats_005736A0(float elapsed);                       // 0x005723D0
	// body visible, as matched in 0056FD60.cpp
	void CreateFerryCourses_005736A0(cFerryStationMap_005736A0::iterator station, cFerryTripInfo_005736A0 *trip, cFerryCourse_005736A0 *outbound, cFerryCourse_005736A0 *inbound)   // 0x0056FD60
	{
		float speed;
		if (!trip->boat)
			speed = 1.0f;
		else
			speed = trip->boat->GetRadius();
		cS3DVector3_005736A0 direction, position;
		GetDockPosition_005736A0((*station).second.dock, &position, &direction, false);
		outbound->active = true;
		position += direction * speed;
		outbound->station = trip->trip.from;
		outbound->route = trip->trip.route;
		outbound->direction = direction;
		outbound->position = position;
		outbound->field_0x28 = false;
		outbound->field_0x30 = false;
		outbound->cellsTravelled = 0;
		inbound->active = false;
		if (!trip->trip.leavesCity)
		{
			cFerryStationMap_005736A0::iterator destination = stations.find(trip->trip.to);
			if (destination != stations.end())
			{
				cS3DVector3_005736A0 direction, position;
				GetDockPosition_005736A0((*destination).second.dock, &position, &direction, false);
				inbound->active = true;
				position += direction * speed;
				inbound->station = trip->trip.to;
				inbound->route = trip->trip.returnRoute;
				inbound->direction = direction;
				inbound->position = position;
				inbound->field_0x28 = false;
				inbound->field_0x30 = false;
				inbound->cellsTravelled = 0;
			}
			else
				*inbound = *outbound;
		}
		else
		{
			cSC4CompressedRouteReader_005736A0 reader;
			sRouteCell_005736A0 cell;
			int cells = 0;
			reader.Open(&trip->trip.returnRoute);
			while (reader.GetNext(&cell))
			{
				++cells;
				if (ClearToLaunchBoat_005736A0(cell.x, cell.z, 2))
				{
					sRouteCell_005736A0 nextCell;
					if (reader.GetNext(&nextCell))
					{
						++cells;
						cS3DVector3_005736A0 position, nextPosition;
						DAT_00b43cec_005736A0->CellCenterToPosition(cell.x, cell.z, &position.x, &position.z);
						DAT_00b43cec_005736A0->CellCenterToPosition(nextCell.x, nextCell.z, &nextPosition.x, &nextPosition.z);
						cS3DVector3_005736A0 direction = nextPosition - position;
						position.y = DAT_00b43cf4_005736A0->GetSeaLevel();
						nextPosition.y = DAT_00b43cf4_005736A0->GetSeaLevel();
						inbound->active = true;
						inbound->station.Reset();
						inbound->route = trip->trip.returnRoute;
						inbound->direction = direction;
						inbound->position = position;
						inbound->cellsTravelled = cells;
						inbound->field_0x28 = false;
						inbound->field_0x30 = false;
					}
					break;
				}
			}
		}
	}
	bool LaunchFerry_005736A0(cFerryStationMap_005736A0::iterator from, cFerryStationMap_005736A0::iterator to, cFerryTripInfo_005736A0 *trip);   // 0x00570DF0
	bool LaunchHarborBoat_005736A0(cHarborMap_005736A0::iterator harbor, uint32_t boatType);                                   // 0x005710A0

	uint8_t pad_0x048[0xa88 - 0x48];
	bool ferryTripsChanged;        // +0xa88
	cFerryStationMap_005736A0 stations;     // +0xa8c
	uint8_t pad_0xaa0[0xab4 - 0xaa0];
	cHarborMap_005736A0 harbors;            // +0xab4
};

extern bool DAT_00b21b9c_005736A0;
static float DAT_00b22ad0 = 0.0f, DAT_00b22ad4 = 0.0f;   // (time since the last launch and the last clean-up)
extern float DAT_00b0a184, DAT_00b0a188_005736A0;   // (their intervals)


#pragma code_seg(".text$005736A0")
void cSC4WatercraftManager_005736A0::DoAnimationTick(uint32_t tick, float elapsed)
{
	UpdateSimSpeed_005736A0();
	if (DAT_00b21b9c_005736A0)
	{
		cSC4AutomataManager_005736A0::DoAnimationTick(tick, elapsed);
		return;
	}

	// release the waiting boats that no trip uses any more
	if (DAT_00b22ad4 < DAT_00b0a188_005736A0)
		DAT_00b22ad4 += elapsed;
	else
	{
		DAT_00b22ad4 = 0.0f;
		for (cFerryStationMap_005736A0::iterator station = stations.begin(); station != stations.end(); ++station)
		{
			if ((*station).second.boats[0] || (*station).second.boats[1])
			{
				bool firstUsed = false;
				bool secondUsed = false;
				for (cFerryStationMap_005736A0::iterator other = stations.begin(); other != stations.end(); ++other)
				{
					for (std::vector<cFerryTripInfo_005736A0>::iterator trip = (*other).second.trips.begin(); trip != (*other).second.trips.end(); ++trip)
					{
						if ((*station).second.boats[0] == trip->boat)
							firstUsed = true;
						if ((*station).second.boats[1] == trip->boat)
							secondUsed = true;
					}
				}
				if (!firstUsed && (*station).second.boats[0])
					(*station).second.boats[0].Reset();
				if (!secondUsed && (*station).second.boats[1])
					(*station).second.boats[1].Reset();
			}
		}
	}

	// where the paths of two boats meet, the one with the lower priority stops
	if (!IsDrivingMode_005736A0())
	{
		for (std::list<cSC4Watercraft_005736A0 *>::iterator i = automata.begin(); i != automata.end(); ++i)
		{
			cSC4Watercraft_005736A0 *boat = *i;
			if (boat && boat->path.size())
			{
				int priority = GetPathPriority_005736A0(boat);
				for (std::list<cSC4Watercraft_005736A0 *>::iterator j = automata.begin(); j != automata.end(); ++j)
				{
					cSC4Watercraft_005736A0 *other = *j;
					if (other && boat != other && other->path.size())
					{
						int stepCount = boat->path.size();
						int otherStepCount = other->path.size();
						int otherPriority = GetPathPriority_005736A0(other);
						for (int step = 0; step < stepCount - 1; ++step)
						{
							for (int otherStep = 0; otherStep < otherStepCount - 1; ++otherStep)
							{
								if (boat->path[step].x == other->path[otherStep].x && boat->path[step].z == other->path[otherStep].z)
								{
									bool noPriority = priority == 0 && otherPriority == 0;
									if (noPriority)
										boat->PushState(0x49, 0, -1.0f, 0, 0, 0, 0);
									else
									{
										if (priority <= otherPriority)
											other->TruncatePath(otherStep);
										else
											boat->TruncatePath(step);
										goto nextBoat;
									}
								}
							}
						}
					}
				nextBoat:;
				}
			}
		}
	}

	UpdateBoats_005736A0(elapsed);

	if (ferryTripsChanged)
	{
		ferryTripsChanged = false;
		std::list<cFerryTrip_005736A0> currentTrips;
		DAT_00b43cec_005736A0->GetTrafficSimulator()->GetFerryRoutesInUse(currentTrips);

		// update known trips, add new ones
		for (std::list<cFerryTrip_005736A0>::iterator current = currentTrips.begin(); current != currentTrips.end(); ++current)
		{
			cFerryStationMap_005736A0::iterator station = stations.find(current->from);
			if (station != stations.end())
			{
				std::vector<cFerryTripInfo_005736A0>::iterator known;
				for (known = (*station).second.trips.begin(); known != (*station).second.trips.end(); ++known)
				{
					if ((!current->leavesCity && known->trip.from == current->from && known->trip.to == current->to)
						|| (current->leavesCity && known->trip.from == current->from && known->trip.edgeX == current->edgeX && known->trip.edgeZ == current->edgeZ))
						break;
				}
				if (known != (*station).second.trips.end())
				{
					known->trip = *current;
					if (known->boat)
					{
						cFerryCourse_005736A0 outbound, inbound;
						CreateFerryCourses_005736A0(station, known, &outbound, &inbound);
						known->boat->SetCourses(outbound, inbound, false);
					}
				}
				else
				{
					cFerryTripInfo_005736A0 added;
					added.trip = *current;
					added.boatIsReturning = false;
					(*station).second.trips.push_back(added);
				}
			}
		}

		// remove the trips that no longer exist
		for (cFerryStationMap_005736A0::iterator station = stations.begin(); station != stations.end(); ++station)
		{
			for (std::vector<cFerryTripInfo_005736A0>::iterator known = (*station).second.trips.begin(); known != (*station).second.trips.end(); ++known)
			{
				bool exists = false;
				for (std::list<cFerryTrip_005736A0>::iterator current = currentTrips.begin(); current != currentTrips.end(); ++current)
				{
					if ((!current->leavesCity && known->trip.from == current->from && known->trip.to == current->to)
						|| (current->leavesCity && known->trip.from == current->from && known->trip.edgeX == current->edgeX && known->trip.edgeZ == current->edgeZ))
					{
						exists = true;
						break;
					}
				}
				if (!exists)
				{
					if (known->boat)
						known->boat->PushState(0x49, 0, -1.0f, 0, 0, 0, 0);
					known = (*station).second.trips.erase(known);
					if (known == (*station).second.trips.end())
						break;
					--known;
				}
			}
		}
	}

	if (DAT_00b22ad0 < DAT_00b0a184)
		DAT_00b22ad0 += elapsed;
	else
	{
		DAT_00b22ad0 = 0.0f;
		if (!IsDrivingMode_005736A0())
		{
			for (cFerryStationMap_005736A0::iterator station = stations.begin(); station != stations.end(); ++station)
			{
				if (!(*station).second.boats[0] && (*station).first && !(*station).first->vfn_0x8C())
				{
					for (std::vector<cFerryTripInfo_005736A0>::iterator trip = (*station).second.trips.begin(); trip != (*station).second.trips.end(); ++trip)
					{
						if (!trip->boat)
						{
							cFerryStationMap_005736A0::iterator destination = stations.find(trip->trip.to);
							if (destination == stations.end() || !(*destination).first->vfn_0x8C())
								LaunchFerry_005736A0(station, destination, trip);
						}
					}
				}
			}
		}
	}

	cHarborMap_005736A0::iterator harbor;
	for (harbor = harbors.begin(); harbor != harbors.end(); ++harbor)
	{
		if ((*harbor).first && !(*harbor).second)
		{
			if ((*harbor).first->AsPropertyHolder()->HasProperty(0x6c36283c))
				LaunchHarborBoat_005736A0(harbor, 0x4411);
			else if ((*harbor).first->AsPropertyHolder()->HasProperty(0xcc3a1723))
				LaunchHarborBoat_005736A0(harbor, 0x4419);
			else
				LaunchHarborBoat_005736A0(harbor, 0x4416);
		}
	}

	cSC4AutomataManager_005736A0::DoAnimationTick(tick, elapsed);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
