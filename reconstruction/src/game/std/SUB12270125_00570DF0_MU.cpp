// cSC4WatercraftManager_00570DF0::LaunchFerry: creates the boat of a ferry trip, unless its dock lies too close to the edge
// of the city, puts it at the start of its way and gives it the courses for both directions
#include <hash_map>
#include <list>
#include <vector>
#include <math.h>
#pragma intrinsic(sqrt, fabs)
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

extern float DAT_00b22a80_00570DF0;
struct cS3DVector3_00570DF0
{
	float x, y, z;
	cS3DVector3_00570DF0() : x(DAT_00b22a80_00570DF0), y(DAT_00b22a80_00570DF0), z(DAT_00b22a80_00570DF0) {}
	cS3DVector3_00570DF0(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_00570DF0(const cS3DVector3_00570DF0 &other) : x(other.x), y(other.y), z(other.z) {}
	cS3DVector3_00570DF0 &operator=(const cS3DVector3_00570DF0 &other) { x = other.x; y = other.y; z = other.z; return *this; }
	cS3DVector3_00570DF0 &operator+=(const cS3DVector3_00570DF0 &other) { x += other.x; y += other.y; z += other.z; return *this; }
	float Length() const { return (float)sqrt(z * z + y * y + x * x); }
};
inline cS3DVector3_00570DF0 operator*(const cS3DVector3_00570DF0 &v, float scale) { return cS3DVector3_00570DF0(v.x * scale, v.y * scale, v.z * scale); }
inline cS3DVector3_00570DF0 operator-(const cS3DVector3_00570DF0 &a, const cS3DVector3_00570DF0 &b) { return cS3DVector3_00570DF0(a.x - b.x, a.y - b.y, a.z - b.z); }

class cISCPropertyHolder_00570DF0
{
public:
	virtual void vfn_0x00_00570DF0(); virtual void vfn_0x04_00570DF0(); virtual void vfn_0x08_00570DF0();
	virtual bool HasProperty_00570DF0(uint32_t id);   // +0x0C
};

class cISC4Occupant_00570DF0
{
public:
	virtual bool QueryInterface(uint32_t id, void **object);
	virtual uint32_t AddRef();   // +0x04
	virtual uint32_t Release();   // +0x08
	virtual void vfn_0x0C_00570DF0(); virtual void vfn_0x10_00570DF0(); virtual void vfn_0x14_00570DF0();
	virtual cISCPropertyHolder_00570DF0 *AsPropertyHolder_00570DF0();   // +0x18
	virtual void vfn_0x1C_00570DF0();
	virtual void GetPosition(cS3DVector3_00570DF0 *position);   // +0x20
	virtual void vfn_0x24_00570DF0(); virtual void vfn_0x28_00570DF0();
	virtual void vfn_0x2C_00570DF0(); virtual void vfn_0x30_00570DF0(); virtual void vfn_0x34_00570DF0(); virtual void vfn_0x38_00570DF0();
	virtual void vfn_0x3C_00570DF0(); virtual void vfn_0x40_00570DF0(); virtual void vfn_0x44_00570DF0(); virtual void vfn_0x48_00570DF0();
	virtual void vfn_0x4C_00570DF0(); virtual void vfn_0x50_00570DF0(); virtual void vfn_0x54_00570DF0(); virtual void vfn_0x58_00570DF0();
	virtual void vfn_0x5C_00570DF0(); virtual void vfn_0x60_00570DF0(); virtual void vfn_0x64_00570DF0(); virtual void vfn_0x68_00570DF0();
	virtual void vfn_0x6C_00570DF0(); virtual void vfn_0x70_00570DF0(); virtual void vfn_0x74_00570DF0(); virtual void vfn_0x78_00570DF0();
	virtual void vfn_0x7C_00570DF0(); virtual void vfn_0x80_00570DF0(); virtual void vfn_0x84_00570DF0(); virtual void vfn_0x88_00570DF0();
	virtual uint32_t vfn_0x8C_00570DF0();   // +0x8C
};

class cISC4Model_00570DF0
{
public:
	virtual void vfn_0x00_00570DF0(); virtual void vfn_0x04_00570DF0(); virtual void vfn_0x08_00570DF0(); virtual void vfn_0x0C_00570DF0();
	virtual void vfn_0x10_00570DF0(); virtual void vfn_0x14_00570DF0(); virtual void vfn_0x18_00570DF0(); virtual void vfn_0x1C_00570DF0();
	virtual void vfn_0x20_00570DF0(); virtual void vfn_0x24_00570DF0();
	virtual void GetBoundingBox_00570DF0(cS3DVector3_00570DF0 *minimum, cS3DVector3_00570DF0 *maximum);   // +0x28
};

class cISC4BuildingOccupant_00570DF0
{
public:
	virtual void vfn_0x00_00570DF0();
	virtual uint32_t AddRef();   // +0x04
	virtual uint32_t Release();   // +0x08
	virtual cISC4Model_00570DF0 *AsOccupant_00570DF0();   // +0x0C
	virtual void vfn_0x10_00570DF0(); virtual void vfn_0x14_00570DF0(); virtual void vfn_0x18_00570DF0(); virtual void vfn_0x1C_00570DF0();
	virtual void vfn_0x20_00570DF0();
	virtual int GetCompletionPercent_00570DF0();   // +0x24
};

struct cRouteBytes_00570DF0 : public std::vector<uint8_t> {};

// (one ferry route as the traffic simulator reports it: 0x34 bytes)
struct cFerryTrip_00570DF0
{
	cFerryTrip_00570DF0() {}
	cFerryTrip_00570DF0(const cFerryTrip_00570DF0 &other);              // 0x0056D770
	cFerryTrip_00570DF0 &operator=(const cFerryTrip_00570DF0 &other);   // 0x0056D7F0

	cRZAutoRefCount<cISC4Occupant_00570DF0> from;   // +0x00
	cRZAutoRefCount<cISC4Occupant_00570DF0> to;     // +0x04
	int field_0x08;
	uint16_t field_0x0c, field_0x0e, field_0x10, field_0x12;
	bool leavesCity;                       // +0x14
	uint16_t edgeX, edgeZ;                 // +0x16
	cRouteBytes_00570DF0 route;                     // +0x1c
	cRouteBytes_00570DF0 returnRoute;               // +0x28
};

// 0x0056D770
inline cFerryTrip_00570DF0::cFerryTrip_00570DF0(const cFerryTrip_00570DF0 &other)
	: from(other.from), to(other.to), field_0x08(other.field_0x08), field_0x0c(other.field_0x0c), field_0x0e(other.field_0x0e),
	field_0x10(other.field_0x10), field_0x12(other.field_0x12), leavesCity(other.leavesCity), edgeX(other.edgeX), edgeZ(other.edgeZ),
	route(other.route), returnRoute(other.returnRoute)
{
}

// 0x0056D7F0
inline cFerryTrip_00570DF0 &cFerryTrip_00570DF0::operator=(const cFerryTrip_00570DF0 &other)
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
struct cFerryCourse_00570DF0
{
	cRZAutoRefCount<cISC4Occupant_00570DF0> station;
	cRouteBytes_00570DF0 route;            // +0x04
	cS3DVector3_00570DF0 position;         // +0x10
	cS3DVector3_00570DF0 direction;        // +0x1c
	bool field_0x28;
	int cellsTravelled;           // +0x2c
	bool field_0x30, active;
};

struct cPathStep_00570DF0 { int x, z, field_0x08, field_0x0c; };

class cSC4Watercraft_00570DF0
{
public:
	virtual void vfn_0x00_00570DF0();
	virtual uint32_t AddRef();   // +0x04
	virtual uint32_t Release();   // +0x08
	virtual void vfn_0x0C_00570DF0(); virtual void vfn_0x10_00570DF0(); virtual void vfn_0x14_00570DF0(); virtual void vfn_0x18_00570DF0();
	virtual void vfn_0x1C_00570DF0(); virtual void vfn_0x20_00570DF0(); virtual void vfn_0x24_00570DF0(); virtual void vfn_0x28_00570DF0();
	virtual void vfn_0x2C_00570DF0(); virtual void vfn_0x30_00570DF0(); virtual void vfn_0x34_00570DF0(); virtual void vfn_0x38_00570DF0();
	virtual void vfn_0x3C_00570DF0();
	virtual void MoveTo(cS3DVector3_00570DF0 *position, cS3DVector3_00570DF0 *direction);   // +0x40
	virtual float GetRadius_00570DF0();   // +0x44
	virtual void vfn_0x48_00570DF0();
	virtual void vfn_0x4C_00570DF0(); virtual void vfn_0x50_00570DF0(); virtual void vfn_0x54_00570DF0(); virtual void vfn_0x58_00570DF0();
	virtual void vfn_0x5C_00570DF0(); virtual void vfn_0x60_00570DF0(); virtual void vfn_0x64_00570DF0(); virtual void vfn_0x68_00570DF0();
	virtual void vfn_0x6C_00570DF0(); virtual void vfn_0x70_00570DF0(); virtual void vfn_0x74_00570DF0(); virtual void vfn_0x78_00570DF0();
	virtual void vfn_0x7C_00570DF0(); virtual void vfn_0x80_00570DF0(); virtual void vfn_0x84_00570DF0(); virtual void vfn_0x88_00570DF0();
	virtual void vfn_0x8C_00570DF0(); virtual void vfn_0x90_00570DF0(); virtual void vfn_0x94_00570DF0(); virtual void vfn_0x98_00570DF0();
	virtual void vfn_0x9C_00570DF0(); virtual void vfn_0xA0_00570DF0(); virtual void vfn_0xA4_00570DF0(); virtual void vfn_0xA8_00570DF0();
	virtual void vfn_0xAC_00570DF0(); virtual void vfn_0xB0_00570DF0(); virtual void vfn_0xB4_00570DF0(); virtual void vfn_0xB8_00570DF0();
	virtual void vfn_0xBC_00570DF0(); virtual void vfn_0xC0_00570DF0(); virtual void vfn_0xC4_00570DF0(); virtual void vfn_0xC8_00570DF0();
	virtual void vfn_0xCC_00570DF0();
	virtual void PushState(int state, int, float duration, int, int, int, int);   // +0xD0
	virtual void vfn_0xD4_00570DF0(); virtual void vfn_0xD8_00570DF0(); virtual void vfn_0xDC_00570DF0(); virtual void vfn_0xE0_00570DF0();
	virtual void vfn_0xE4_00570DF0(); virtual void vfn_0xE8_00570DF0();
	virtual int vfn_0xEC();   // +0xEC
	void SetCourses(cFerryCourse_00570DF0 outbound, cFerryCourse_00570DF0 inbound, bool start);   // 0x0056F670
	bool TruncatePath_00570DF0(int stepIndex);                                          // 0x0056D5F0
	uint8_t pad_0x004[0x2a4 - 4];
	std::vector<cPathStep_00570DF0> path;                                               // +0x2a4
};

struct cFerryTripInfo_00570DF0
{
	cRZAutoRefCount<cSC4Watercraft_00570DF0> boat;   // +0x00
	cFerryTrip_00570DF0 trip;                        // +0x04
	bool boatIsReturning;                   // +0x38
};

struct cFerryStation_00570DF0
{
	cRZAutoRefCount<cSC4Watercraft_00570DF0> boats[2];   // +0x00
	std::vector<cFerryTripInfo_00570DF0> trips;          // +0x08
	cISC4Occupant_00570DF0 *dock;                        // +0x14
};

struct cOccupantHash_00570DF0
{
	size_t operator()(const cRZAutoRefCount<cISC4Occupant_00570DF0> &occupant) const { return reinterpret_cast<size_t>(occupant.p); }
};
typedef std::hash_map<cRZAutoRefCount<cISC4Occupant_00570DF0>, cFerryStation_00570DF0, cOccupantHash_00570DF0> cFerryStationMap_00570DF0;
typedef std::hash_map<cRZAutoRefCount<cISC4Occupant_00570DF0>, cRZAutoRefCount<cSC4Watercraft_00570DF0>, cOccupantHash_00570DF0> cHarborMap_00570DF0;

class cISC4TrafficSimulator_00570DF0
{
public:
	virtual void vfn_0x00_00570DF0(); virtual void vfn_0x04_00570DF0(); virtual void vfn_0x08_00570DF0(); virtual void vfn_0x0C_00570DF0();
	virtual void vfn_0x10_00570DF0(); virtual void vfn_0x14_00570DF0(); virtual void vfn_0x18_00570DF0(); virtual void vfn_0x1C_00570DF0();
	virtual void vfn_0x20_00570DF0(); virtual void vfn_0x24_00570DF0(); virtual void vfn_0x28_00570DF0(); virtual void vfn_0x2C_00570DF0();
	virtual void vfn_0x30_00570DF0(); virtual void vfn_0x34_00570DF0(); virtual void vfn_0x38_00570DF0(); virtual void vfn_0x3C_00570DF0();
	virtual void vfn_0x40_00570DF0(); virtual void vfn_0x44_00570DF0(); virtual void vfn_0x48_00570DF0(); virtual void vfn_0x4C_00570DF0();
	virtual void vfn_0x50_00570DF0(); virtual void vfn_0x54_00570DF0(); virtual void vfn_0x58_00570DF0(); virtual void vfn_0x5C_00570DF0();
	virtual void vfn_0x60_00570DF0(); virtual void vfn_0x64_00570DF0(); virtual void vfn_0x68_00570DF0(); virtual void vfn_0x6C_00570DF0();
	virtual void vfn_0x70_00570DF0(); virtual void vfn_0x74_00570DF0(); virtual void vfn_0x78_00570DF0();
	virtual void GetFerryRoutesInUse_00570DF0(std::list<cFerryTrip_00570DF0> &trips);   // +0x7C
};

class cISC4City_00570DF0
{
public:
	virtual void vfn_0x00_00570DF0(); virtual void vfn_0x04_00570DF0(); virtual void vfn_0x08_00570DF0(); virtual void vfn_0x0C_00570DF0();
	virtual void vfn_0x10_00570DF0(); virtual void vfn_0x14_00570DF0(); virtual void vfn_0x18_00570DF0(); virtual void vfn_0x1C_00570DF0();
	virtual void vfn_0x20_00570DF0(); virtual void vfn_0x24_00570DF0(); virtual void vfn_0x28_00570DF0(); virtual void vfn_0x2C_00570DF0();
	virtual void vfn_0x30_00570DF0(); virtual void vfn_0x34_00570DF0(); virtual void vfn_0x38_00570DF0(); virtual void vfn_0x3C_00570DF0();
	virtual void vfn_0x40_00570DF0(); virtual void vfn_0x44_00570DF0(); virtual void vfn_0x48_00570DF0(); virtual void vfn_0x4C_00570DF0();
	virtual void vfn_0x50_00570DF0(); virtual void vfn_0x54_00570DF0(); virtual void vfn_0x58_00570DF0(); virtual void vfn_0x5C_00570DF0();
	virtual void vfn_0x60_00570DF0(); virtual void vfn_0x64_00570DF0(); virtual void vfn_0x68_00570DF0(); virtual void vfn_0x6C_00570DF0();
	virtual void vfn_0x70_00570DF0(); virtual void vfn_0x74_00570DF0(); virtual void vfn_0x78_00570DF0(); virtual void vfn_0x7C_00570DF0();
	virtual void vfn_0x80_00570DF0(); virtual void vfn_0x84_00570DF0(); virtual void vfn_0x88_00570DF0(); virtual void vfn_0x8C_00570DF0();
	virtual void vfn_0x90_00570DF0(); virtual void vfn_0x94_00570DF0(); virtual void vfn_0x98_00570DF0(); virtual void vfn_0x9C_00570DF0();
	virtual void vfn_0xA0_00570DF0(); virtual void vfn_0xA4_00570DF0(); virtual void vfn_0xA8_00570DF0(); virtual void vfn_0xAC_00570DF0();
	virtual void vfn_0xB0_00570DF0(); virtual void vfn_0xB4_00570DF0(); virtual void vfn_0xB8_00570DF0(); virtual void vfn_0xBC_00570DF0();
	virtual void vfn_0xC0_00570DF0(); virtual void vfn_0xC4_00570DF0(); virtual void vfn_0xC8_00570DF0(); virtual void vfn_0xCC_00570DF0();
	virtual void vfn_0xD0_00570DF0(); virtual void vfn_0xD4_00570DF0(); virtual void vfn_0xD8_00570DF0(); virtual void vfn_0xDC_00570DF0();
	virtual void vfn_0xE0_00570DF0(); virtual void vfn_0xE4_00570DF0(); virtual void vfn_0xE8_00570DF0(); virtual void vfn_0xEC();
	virtual void vfn_0xF0_00570DF0(); virtual void vfn_0xF4_00570DF0(); virtual void vfn_0xF8_00570DF0(); virtual void vfn_0xFC_00570DF0();
	virtual void vfn_0x100_00570DF0(); virtual void vfn_0x104_00570DF0(); virtual void vfn_0x108_00570DF0(); virtual void vfn_0x10C_00570DF0();
	virtual void vfn_0x110_00570DF0();
	virtual cISC4TrafficSimulator_00570DF0 *GetTrafficSimulator_00570DF0();   // +0x114
	virtual void vfn_0x118_00570DF0(); virtual void vfn_0x11C_00570DF0(); virtual void vfn_0x120_00570DF0(); virtual void vfn_0x124_00570DF0();
	virtual void vfn_0x128_00570DF0(); virtual void vfn_0x12C_00570DF0(); virtual void vfn_0x130_00570DF0(); virtual void vfn_0x134_00570DF0();
	virtual void vfn_0x138_00570DF0(); virtual void vfn_0x13C_00570DF0(); virtual void vfn_0x140_00570DF0(); virtual void vfn_0x144_00570DF0();
	virtual void vfn_0x148_00570DF0(); virtual void vfn_0x14C_00570DF0(); virtual void vfn_0x150_00570DF0(); virtual void vfn_0x154_00570DF0();
	virtual void vfn_0x158_00570DF0(); virtual void vfn_0x15C_00570DF0(); virtual void vfn_0x160_00570DF0(); virtual void vfn_0x164_00570DF0();
	virtual void vfn_0x168_00570DF0(); virtual void vfn_0x16C_00570DF0(); virtual void vfn_0x170_00570DF0();
	virtual int CellCountX();   // +0x174
	virtual int CellCountZ();   // +0x178
	virtual void PositionToCell(float x, float z, int *cellX, int *cellZ);   // +0x17C
	virtual void vfn_0x180_00570DF0();
	virtual void CellCenterToPosition_00570DF0(int cellX, int cellZ, float *x, float *z);   // +0x184
};
extern cISC4City_00570DF0 *DAT_00b43cec_00570DF0;

struct cResourceKey_00570DF0
{
	cResourceKey_00570DF0() : type(0), group(0), instance(0) {}
	uint32_t type, group, instance;
};

class cSC4AutomataManager_00570DF0
{
public:
	virtual void vfn_0x00_00570DF0(); virtual void vfn_0x04_00570DF0(); virtual void vfn_0x08_00570DF0(); virtual void vfn_0x0C_00570DF0();
	virtual void vfn_0x10_00570DF0(); virtual void vfn_0x14_00570DF0(); virtual void vfn_0x18_00570DF0(); virtual void vfn_0x1C_00570DF0();
	virtual void vfn_0x20_00570DF0(); virtual void vfn_0x24_00570DF0(); virtual void vfn_0x28_00570DF0(); virtual void vfn_0x2C_00570DF0();
	virtual void vfn_0x30_00570DF0();
	virtual bool IsDrivingMode_00570DF0();   // +0x34
	virtual void vfn_0x38_00570DF0();
	virtual cSC4Watercraft_00570DF0 *CreateAutomaton_00570DF0(uint32_t type, const cS3DVector3_00570DF0 &position, uint32_t flags, const cResourceKey_00570DF0 &key,
		void *target, uint8_t, const cS3DVector3_00570DF0 *direction);   // +0x3C
	virtual void vfn_0x40_00570DF0(); virtual void vfn_0x44_00570DF0();
	virtual void vfn_0x48_00570DF0(); virtual void vfn_0x4C_00570DF0(); virtual void vfn_0x50_00570DF0(); virtual void vfn_0x54_00570DF0();
	virtual void vfn_0x58_00570DF0(); virtual void vfn_0x5C_00570DF0(); virtual void vfn_0x60_00570DF0(); virtual void vfn_0x64_00570DF0();
	virtual void vfn_0x68_00570DF0(); virtual void vfn_0x6C_00570DF0(); virtual void vfn_0x70_00570DF0(); virtual void vfn_0x74_00570DF0();
	virtual void vfn_0x78_00570DF0(); virtual void vfn_0x7C_00570DF0(); virtual void vfn_0x80_00570DF0(); virtual void vfn_0x84_00570DF0();
	virtual void vfn_0x88_00570DF0(); virtual void vfn_0x8C_00570DF0(); virtual void vfn_0x90_00570DF0(); virtual void vfn_0x94_00570DF0();
	virtual void vfn_0x98_00570DF0(); virtual void vfn_0x9C_00570DF0(); virtual void vfn_0xA0_00570DF0(); virtual void vfn_0xA4_00570DF0();
	virtual void vfn_0xA8_00570DF0(); virtual void vfn_0xAC_00570DF0(); virtual void vfn_0xB0_00570DF0(); virtual void vfn_0xB4_00570DF0();
	virtual void vfn_0xB8_00570DF0(); virtual void vfn_0xBC_00570DF0(); virtual void vfn_0xC0_00570DF0(); virtual void vfn_0xC4_00570DF0();
	virtual void vfn_0xC8_00570DF0(); virtual void vfn_0xCC_00570DF0(); virtual void vfn_0xD0_00570DF0(); virtual void vfn_0xD4_00570DF0();
	virtual void vfn_0xD8_00570DF0(); virtual void vfn_0xDC_00570DF0(); virtual void vfn_0xE0_00570DF0(); virtual void vfn_0xE4_00570DF0();
	virtual void vfn_0xE8_00570DF0(); virtual void vfn_0xEC(); virtual void vfn_0xF0_00570DF0(); virtual void vfn_0xF4_00570DF0();
	virtual void vfn_0xF8_00570DF0();
	virtual void DoAnimationTick_00570DF0(uint32_t tick, float elapsed);   // +0xFC
	void UpdateSimSpeed_00570DF0();                  // 0x00507BF0

protected:
	uint8_t pad_0x004[0x44 - 4];
	std::list<cSC4Watercraft_00570DF0 *> automata;   // +0x44
};

class cSC4WatercraftManager_00570DF0 : public cSC4AutomataManager_00570DF0
{
public:
	virtual void DoAnimationTick_00570DF0(uint32_t tick, float elapsed);

protected:
	bool GetDockPosition_00570DF0(cISC4Occupant_00570DF0 *dock, cS3DVector3_00570DF0 *position, cS3DVector3_00570DF0 *direction, bool alongSide);   // 0x00568CE0
	bool ClearToLaunchBoat_00570DF0(int x, int z, int radius);                                                 // 0x00568FD0
	int GetPathPriority_00570DF0(cSC4Watercraft_00570DF0 *boat);             // 0x00566E60
	void UpdateBoats_00570DF0(float elapsed);                       // 0x005723D0
	void CreateFerryCourses_00570DF0(cFerryStationMap_00570DF0::iterator station, cFerryTripInfo_00570DF0 *trip, cFerryCourse_00570DF0 *outbound, cFerryCourse_00570DF0 *inbound);   // 0x0056FD60
	bool LaunchFerry(cFerryStationMap_00570DF0::iterator from, cFerryStationMap_00570DF0::iterator to, cFerryTripInfo_00570DF0 *trip);   // 0x00570DF0
	bool LaunchHarborBoat_00570DF0(cHarborMap_00570DF0::iterator harbor, uint32_t boatType);                                   // 0x005710A0

	uint8_t pad_0x048[0xa88 - 0x48];
	bool ferryTripsChanged;        // +0xa88
	cFerryStationMap_00570DF0 stations;     // +0xa8c
	uint8_t pad_0xaa0[0xab4 - 0xaa0];
	cHarborMap_00570DF0 harbors;            // +0xab4
};

extern int DAT_00b0a160_00570DF0;   // (cells a boat keeps from the edge of the city)
#pragma code_seg(".text$00570DF0")
bool cSC4WatercraftManager_00570DF0::LaunchFerry(cFerryStationMap_00570DF0::iterator from, cFerryStationMap_00570DF0::iterator to, cFerryTripInfo_00570DF0 *trip)
{
	uint32_t type = 0x4402;
	if (trip->trip.field_0x08 == 1)
		type = 0x4400;
	cS3DVector3_00570DF0 dockPosition;
	if ((*from).second.dock)
	{
		(*from).second.dock->GetPosition(&dockPosition);
		int cellX, cellZ;
		DAT_00b43cec_00570DF0->PositionToCell(dockPosition.x, dockPosition.z, &cellX, &cellZ);
		if (cellX < DAT_00b0a160_00570DF0 || cellX > DAT_00b43cec_00570DF0->CellCountX() - DAT_00b0a160_00570DF0
			|| cellZ < DAT_00b0a160_00570DF0 || cellZ > DAT_00b43cec_00570DF0->CellCountZ() - DAT_00b0a160_00570DF0)
			return false;
	}
	cSC4Watercraft_00570DF0 *boat = CreateAutomaton_00570DF0(type, cS3DVector3_00570DF0(1.0f, 1.0f, 1.0f), 0x10002, cResourceKey_00570DF0(), 0, 0, 0);
	if (boat)
	{
		if (boat->vfn_0xEC())
			boat->PushState(0, 0, -1.0f, 0, 0, 0, 0);
		trip->boat = boat;
		cFerryCourse_00570DF0 outbound, inbound;
		CreateFerryCourses_00570DF0(from, trip, &outbound, &inbound);
		if (trip->boat)
		{
			if (trip->boatIsReturning)
			{
				trip->boat->MoveTo(&outbound.position, &outbound.direction);
				trip->boat->SetCourses(outbound, inbound, true);
				(*from).second.boats[0] = boat;
			}
			else
			{
				trip->boat->MoveTo(&inbound.position, &inbound.direction);
				trip->boat->SetCourses(inbound, outbound, true);
				if (to != stations.end())
					(*to).second.boats[0] = boat;
			}
		}
		trip->boatIsReturning = !trip->boatIsReturning;
		return true;
	}
	return false;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
