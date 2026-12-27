// cSC4WatercraftManager_0056FD60::CreateFerryCourses: fills in the way of a ferry over both routes of its trip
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

extern float DAT_00b22a80_0056FD60;
struct cS3DVector3_0056FD60
{
	float x, y, z;
	cS3DVector3_0056FD60() : x(DAT_00b22a80_0056FD60), y(DAT_00b22a80_0056FD60), z(DAT_00b22a80_0056FD60) {}
	cS3DVector3_0056FD60(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_0056FD60(const cS3DVector3_0056FD60 &other) : x(other.x), y(other.y), z(other.z) {}
	cS3DVector3_0056FD60 &operator=(const cS3DVector3_0056FD60 &other) { x = other.x; y = other.y; z = other.z; return *this; }
	cS3DVector3_0056FD60 &operator+=(const cS3DVector3_0056FD60 &other) { x += other.x; y += other.y; z += other.z; return *this; }
	float Length() const { return (float)sqrt(z * z + y * y + x * x); }
};
inline cS3DVector3_0056FD60 operator*(const cS3DVector3_0056FD60 &v, float scale) { return cS3DVector3_0056FD60(v.x * scale, v.y * scale, v.z * scale); }
inline cS3DVector3_0056FD60 operator-(const cS3DVector3_0056FD60 &a, const cS3DVector3_0056FD60 &b) { return cS3DVector3_0056FD60(a.x - b.x, a.y - b.y, a.z - b.z); }

class cISCPropertyHolder_0056FD60
{
public:
	virtual void vfn_0x00_0056FD60(); virtual void vfn_0x04_0056FD60(); virtual void vfn_0x08_0056FD60();
	virtual bool HasProperty_0056FD60(uint32_t id);   // +0x0C
};

class cISC4Occupant_0056FD60
{
public:
	virtual bool QueryInterface(uint32_t id, void **object);
	virtual uint32_t AddRef();   // +0x04
	virtual uint32_t Release();   // +0x08
	virtual void vfn_0x0C_0056FD60(); virtual void vfn_0x10_0056FD60(); virtual void vfn_0x14_0056FD60();
	virtual cISCPropertyHolder_0056FD60 *AsPropertyHolder_0056FD60();   // +0x18
	virtual void vfn_0x1C_0056FD60();
	virtual void GetPosition(cS3DVector3_0056FD60 *position);   // +0x20
	virtual void vfn_0x24_0056FD60();
	virtual void GetBoundingBox(cS3DVector3_0056FD60 *minimum, cS3DVector3_0056FD60 *maximum);   // +0x28
	virtual void vfn_0x2C_0056FD60(); virtual void vfn_0x30_0056FD60(); virtual void vfn_0x34_0056FD60(); virtual void vfn_0x38_0056FD60();
	virtual void vfn_0x3C_0056FD60(); virtual void vfn_0x40_0056FD60(); virtual void vfn_0x44_0056FD60(); virtual void vfn_0x48_0056FD60();
	virtual void vfn_0x4C_0056FD60(); virtual void vfn_0x50_0056FD60(); virtual void vfn_0x54_0056FD60(); virtual void vfn_0x58_0056FD60();
	virtual void vfn_0x5C_0056FD60(); virtual void vfn_0x60_0056FD60(); virtual void vfn_0x64_0056FD60(); virtual void vfn_0x68_0056FD60();
	virtual void vfn_0x6C_0056FD60(); virtual void vfn_0x70_0056FD60(); virtual void vfn_0x74_0056FD60(); virtual void vfn_0x78_0056FD60();
	virtual void vfn_0x7C_0056FD60(); virtual void vfn_0x80_0056FD60(); virtual void vfn_0x84_0056FD60(); virtual void vfn_0x88_0056FD60();
	virtual uint32_t vfn_0x8C_0056FD60();   // +0x8C
};


class cISC4PropOccupant_0056FD60
{
public:
	virtual void vfn_0x00_0056FD60();
	virtual uint32_t AddRef();   // +0x04
	virtual uint32_t Release();   // +0x08
	virtual cISC4Occupant_0056FD60 *AsOccupant();   // +0x0C
	virtual void vfn_0x10_0056FD60(); virtual void vfn_0x14_0056FD60(); virtual void vfn_0x18_0056FD60(); virtual void vfn_0x1C_0056FD60();
	virtual void vfn_0x20_0056FD60();
	virtual int GetOrientation();   // +0x24
};

struct cRouteBytes_0056FD60 : public std::vector<uint8_t>
{
};

// (one ferry route as the traffic simulator reports it: 0x34 bytes)
struct cFerryTrip_0056FD60
{
	cFerryTrip_0056FD60() {}
	cFerryTrip_0056FD60(const cFerryTrip_0056FD60 &other);              // 0x0056D770
	cFerryTrip_0056FD60 &operator=(const cFerryTrip_0056FD60 &other);   // 0x0056D7F0

	cRZAutoRefCount<cISC4Occupant_0056FD60> from;   // +0x00
	cRZAutoRefCount<cISC4Occupant_0056FD60> to;     // +0x04
	int field_0x08;
	uint16_t field_0x0c, field_0x0e, field_0x10, field_0x12;
	bool leavesCity;                       // +0x14
	uint16_t edgeX, edgeZ;                 // +0x16
	cRouteBytes_0056FD60 route;                     // +0x1c
	cRouteBytes_0056FD60 returnRoute;               // +0x28
};

// 0x0056D770
inline cFerryTrip_0056FD60::cFerryTrip_0056FD60(const cFerryTrip_0056FD60 &other)
	: from(other.from), to(other.to), field_0x08(other.field_0x08), field_0x0c(other.field_0x0c), field_0x0e(other.field_0x0e),
	field_0x10(other.field_0x10), field_0x12(other.field_0x12), leavesCity(other.leavesCity), edgeX(other.edgeX), edgeZ(other.edgeZ),
	route(other.route), returnRoute(other.returnRoute)
{
}

// 0x0056D7F0
inline cFerryTrip_0056FD60 &cFerryTrip_0056FD60::operator=(const cFerryTrip_0056FD60 &other)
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
struct cFerryCourse_0056FD60
{
	cRZAutoRefCount<cISC4Occupant_0056FD60> station;
	cRouteBytes_0056FD60 route;            // +0x04
	cS3DVector3_0056FD60 position;         // +0x10
	cS3DVector3_0056FD60 direction;        // +0x1c
	bool field_0x28;
	int cellsTravelled;           // +0x2c
	bool field_0x30, active;
};

struct cPathStep_0056FD60 { int x, z, field_0x08, field_0x0c; };

class cSC4Watercraft_0056FD60
{
public:
	virtual void vfn_0x00_0056FD60();
	virtual uint32_t AddRef();   // +0x04
	virtual uint32_t Release();   // +0x08
	virtual void vfn_0x0C_0056FD60(); virtual void vfn_0x10_0056FD60(); virtual void vfn_0x14_0056FD60(); virtual void vfn_0x18_0056FD60();
	virtual void vfn_0x1C_0056FD60(); virtual void vfn_0x20_0056FD60(); virtual void vfn_0x24_0056FD60(); virtual void vfn_0x28_0056FD60();
	virtual void vfn_0x2C_0056FD60(); virtual void vfn_0x30_0056FD60(); virtual void vfn_0x34_0056FD60(); virtual void vfn_0x38_0056FD60();
	virtual void vfn_0x3C_0056FD60(); virtual void vfn_0x40_0056FD60();
	virtual float GetRadius();   // +0x44
	virtual void vfn_0x48_0056FD60();
	virtual void vfn_0x4C_0056FD60(); virtual void vfn_0x50_0056FD60(); virtual void vfn_0x54_0056FD60(); virtual void vfn_0x58_0056FD60();
	virtual void vfn_0x5C_0056FD60(); virtual void vfn_0x60_0056FD60(); virtual void vfn_0x64_0056FD60(); virtual void vfn_0x68_0056FD60();
	virtual void vfn_0x6C_0056FD60(); virtual void vfn_0x70_0056FD60(); virtual void vfn_0x74_0056FD60(); virtual void vfn_0x78_0056FD60();
	virtual void vfn_0x7C_0056FD60(); virtual void vfn_0x80_0056FD60(); virtual void vfn_0x84_0056FD60(); virtual void vfn_0x88_0056FD60();
	virtual void vfn_0x8C_0056FD60(); virtual void vfn_0x90_0056FD60(); virtual void vfn_0x94_0056FD60(); virtual void vfn_0x98_0056FD60();
	virtual void vfn_0x9C_0056FD60(); virtual void vfn_0xA0_0056FD60(); virtual void vfn_0xA4_0056FD60(); virtual void vfn_0xA8_0056FD60();
	virtual void vfn_0xAC_0056FD60(); virtual void vfn_0xB0_0056FD60(); virtual void vfn_0xB4_0056FD60(); virtual void vfn_0xB8_0056FD60();
	virtual void vfn_0xBC_0056FD60(); virtual void vfn_0xC0_0056FD60(); virtual void vfn_0xC4_0056FD60(); virtual void vfn_0xC8_0056FD60();
	virtual void vfn_0xCC_0056FD60();
	virtual void PushState_0056FD60(int state, int, float duration, int, int, int, int);   // +0xD0
	void SetCourses_0056FD60(cFerryCourse_0056FD60 outbound, cFerryCourse_0056FD60 inbound, bool start);   // 0x0056F670
	bool TruncatePath_0056FD60(int stepIndex);                                          // 0x0056D5F0
	uint8_t pad_0x004[0x2a4 - 4];
	std::vector<cPathStep_0056FD60> path;                                               // +0x2a4
};

struct cFerryTripInfo_0056FD60
{
	cRZAutoRefCount<cSC4Watercraft_0056FD60> boat;   // +0x00
	cFerryTrip_0056FD60 trip;                        // +0x04
	bool boatIsReturning;                   // +0x38
};

struct cFerryStation_0056FD60
{
	cRZAutoRefCount<cSC4Watercraft_0056FD60> boats[2];   // +0x00
	std::vector<cFerryTripInfo_0056FD60> trips;          // +0x08
	cISC4Occupant_0056FD60 *dock;                        // +0x14
};

struct cOccupantHash_0056FD60
{
	size_t operator()(const cRZAutoRefCount<cISC4Occupant_0056FD60> &occupant) const { return reinterpret_cast<size_t>(occupant.p); }
};
typedef std::hash_map<cRZAutoRefCount<cISC4Occupant_0056FD60>, cFerryStation_0056FD60, cOccupantHash_0056FD60> cFerryStationMap_0056FD60;
typedef std::hash_map<cRZAutoRefCount<cISC4Occupant_0056FD60>, cRZAutoRefCount<cSC4Watercraft_0056FD60>, cOccupantHash_0056FD60> cHarborMap_0056FD60;

class cISC4TrafficSimulator_0056FD60
{
public:
	virtual void vfn_0x00_0056FD60(); virtual void vfn_0x04_0056FD60(); virtual void vfn_0x08_0056FD60(); virtual void vfn_0x0C_0056FD60();
	virtual void vfn_0x10_0056FD60(); virtual void vfn_0x14_0056FD60(); virtual void vfn_0x18_0056FD60(); virtual void vfn_0x1C_0056FD60();
	virtual void vfn_0x20_0056FD60(); virtual void vfn_0x24_0056FD60(); virtual void vfn_0x28_0056FD60(); virtual void vfn_0x2C_0056FD60();
	virtual void vfn_0x30_0056FD60(); virtual void vfn_0x34_0056FD60(); virtual void vfn_0x38_0056FD60(); virtual void vfn_0x3C_0056FD60();
	virtual void vfn_0x40_0056FD60(); virtual void vfn_0x44_0056FD60(); virtual void vfn_0x48_0056FD60(); virtual void vfn_0x4C_0056FD60();
	virtual void vfn_0x50_0056FD60(); virtual void vfn_0x54_0056FD60(); virtual void vfn_0x58_0056FD60(); virtual void vfn_0x5C_0056FD60();
	virtual void vfn_0x60_0056FD60(); virtual void vfn_0x64_0056FD60(); virtual void vfn_0x68_0056FD60(); virtual void vfn_0x6C_0056FD60();
	virtual void vfn_0x70_0056FD60(); virtual void vfn_0x74_0056FD60(); virtual void vfn_0x78_0056FD60();
	virtual void GetFerryRoutesInUse_0056FD60(std::list<cFerryTrip_0056FD60> &trips);   // +0x7C
};

class cISC4City_0056FD60
{
public:
	virtual void vfn_0x00_0056FD60(); virtual void vfn_0x04_0056FD60(); virtual void vfn_0x08_0056FD60(); virtual void vfn_0x0C_0056FD60();
	virtual void vfn_0x10_0056FD60(); virtual void vfn_0x14_0056FD60(); virtual void vfn_0x18_0056FD60(); virtual void vfn_0x1C_0056FD60();
	virtual void vfn_0x20_0056FD60(); virtual void vfn_0x24_0056FD60(); virtual void vfn_0x28_0056FD60(); virtual void vfn_0x2C_0056FD60();
	virtual void vfn_0x30_0056FD60(); virtual void vfn_0x34_0056FD60(); virtual void vfn_0x38_0056FD60(); virtual void vfn_0x3C_0056FD60();
	virtual void vfn_0x40_0056FD60(); virtual void vfn_0x44_0056FD60(); virtual void vfn_0x48_0056FD60(); virtual void vfn_0x4C_0056FD60();
	virtual void vfn_0x50_0056FD60(); virtual void vfn_0x54_0056FD60(); virtual void vfn_0x58_0056FD60(); virtual void vfn_0x5C_0056FD60();
	virtual void vfn_0x60_0056FD60(); virtual void vfn_0x64_0056FD60(); virtual void vfn_0x68_0056FD60(); virtual void vfn_0x6C_0056FD60();
	virtual void vfn_0x70_0056FD60(); virtual void vfn_0x74_0056FD60(); virtual void vfn_0x78_0056FD60(); virtual void vfn_0x7C_0056FD60();
	virtual void vfn_0x80_0056FD60(); virtual void vfn_0x84_0056FD60(); virtual void vfn_0x88_0056FD60(); virtual void vfn_0x8C_0056FD60();
	virtual void vfn_0x90_0056FD60(); virtual void vfn_0x94_0056FD60(); virtual void vfn_0x98_0056FD60(); virtual void vfn_0x9C_0056FD60();
	virtual void vfn_0xA0_0056FD60(); virtual void vfn_0xA4_0056FD60(); virtual void vfn_0xA8_0056FD60(); virtual void vfn_0xAC_0056FD60();
	virtual void vfn_0xB0_0056FD60(); virtual void vfn_0xB4_0056FD60(); virtual void vfn_0xB8_0056FD60(); virtual void vfn_0xBC_0056FD60();
	virtual void vfn_0xC0_0056FD60(); virtual void vfn_0xC4_0056FD60(); virtual void vfn_0xC8_0056FD60(); virtual void vfn_0xCC_0056FD60();
	virtual void vfn_0xD0_0056FD60(); virtual void vfn_0xD4_0056FD60(); virtual void vfn_0xD8_0056FD60(); virtual void vfn_0xDC_0056FD60();
	virtual void vfn_0xE0_0056FD60(); virtual void vfn_0xE4_0056FD60(); virtual void vfn_0xE8_0056FD60(); virtual void vfn_0xEC_0056FD60();
	virtual void vfn_0xF0_0056FD60(); virtual void vfn_0xF4_0056FD60(); virtual void vfn_0xF8_0056FD60(); virtual void vfn_0xFC_0056FD60();
	virtual void vfn_0x100_0056FD60(); virtual void vfn_0x104_0056FD60(); virtual void vfn_0x108_0056FD60(); virtual void vfn_0x10C_0056FD60();
	virtual void vfn_0x110_0056FD60();
	virtual cISC4TrafficSimulator_0056FD60 *GetTrafficSimulator_0056FD60();   // +0x114
	virtual void vfn_0x118_0056FD60(); virtual void vfn_0x11C_0056FD60(); virtual void vfn_0x120_0056FD60(); virtual void vfn_0x124_0056FD60();
	virtual void vfn_0x128_0056FD60(); virtual void vfn_0x12C_0056FD60(); virtual void vfn_0x130_0056FD60(); virtual void vfn_0x134_0056FD60();
	virtual void vfn_0x138_0056FD60(); virtual void vfn_0x13C_0056FD60(); virtual void vfn_0x140_0056FD60(); virtual void vfn_0x144_0056FD60();
	virtual void vfn_0x148_0056FD60(); virtual void vfn_0x14C_0056FD60(); virtual void vfn_0x150_0056FD60(); virtual void vfn_0x154_0056FD60();
	virtual void vfn_0x158_0056FD60(); virtual void vfn_0x15C_0056FD60(); virtual void vfn_0x160_0056FD60(); virtual void vfn_0x164_0056FD60();
	virtual void vfn_0x168_0056FD60(); virtual void vfn_0x16C_0056FD60(); virtual void vfn_0x170_0056FD60(); virtual void vfn_0x174_0056FD60();
	virtual void vfn_0x178_0056FD60(); virtual void vfn_0x17C_0056FD60(); virtual void vfn_0x180_0056FD60();
	virtual void CellCenterToPosition(int cellX, int cellZ, float *x, float *z);   // +0x184
};
extern cISC4City_0056FD60 *DAT_00b43cec_0056FD60;

class cISTETerrain_0056FD60
{
public:
	virtual void vfn_0x00_0056FD60(); virtual void vfn_0x04_0056FD60(); virtual void vfn_0x08_0056FD60(); virtual void vfn_0x0C_0056FD60();
	virtual void vfn_0x10_0056FD60(); virtual void vfn_0x14_0056FD60(); virtual void vfn_0x18_0056FD60(); virtual void vfn_0x1C_0056FD60();
	virtual void vfn_0x20_0056FD60(); virtual void vfn_0x24_0056FD60(); virtual void vfn_0x28_0056FD60(); virtual void vfn_0x2C_0056FD60();
	virtual void vfn_0x30_0056FD60(); virtual void vfn_0x34_0056FD60(); virtual void vfn_0x38_0056FD60(); virtual void vfn_0x3C_0056FD60();
	virtual void vfn_0x40_0056FD60(); virtual void vfn_0x44_0056FD60(); virtual void vfn_0x48_0056FD60(); virtual void vfn_0x4C_0056FD60();
	virtual void vfn_0x50_0056FD60(); virtual void vfn_0x54_0056FD60(); virtual void vfn_0x58_0056FD60(); virtual void vfn_0x5C_0056FD60();
	virtual void vfn_0x60_0056FD60(); virtual void vfn_0x64_0056FD60(); virtual void vfn_0x68_0056FD60(); virtual void vfn_0x6C_0056FD60();
	virtual void vfn_0x70_0056FD60();
	virtual float GetSeaLevel();   // +0x74
};
extern cISTETerrain_0056FD60 *DAT_00b43cf4_0056FD60;

class cSC4AutomataManager_0056FD60
{
public:
	virtual void vfn_0x00_0056FD60(); virtual void vfn_0x04_0056FD60(); virtual void vfn_0x08_0056FD60(); virtual void vfn_0x0C_0056FD60();
	virtual void vfn_0x10_0056FD60(); virtual void vfn_0x14_0056FD60(); virtual void vfn_0x18_0056FD60(); virtual void vfn_0x1C_0056FD60();
	virtual void vfn_0x20_0056FD60(); virtual void vfn_0x24_0056FD60(); virtual void vfn_0x28_0056FD60(); virtual void vfn_0x2C_0056FD60();
	virtual void vfn_0x30_0056FD60();
	virtual bool IsDrivingMode_0056FD60();   // +0x34
	virtual void vfn_0x38_0056FD60(); virtual void vfn_0x3C_0056FD60(); virtual void vfn_0x40_0056FD60(); virtual void vfn_0x44_0056FD60();
	virtual void vfn_0x48_0056FD60(); virtual void vfn_0x4C_0056FD60(); virtual void vfn_0x50_0056FD60(); virtual void vfn_0x54_0056FD60();
	virtual void vfn_0x58_0056FD60(); virtual void vfn_0x5C_0056FD60(); virtual void vfn_0x60_0056FD60(); virtual void vfn_0x64_0056FD60();
	virtual void vfn_0x68_0056FD60(); virtual void vfn_0x6C_0056FD60(); virtual void vfn_0x70_0056FD60(); virtual void vfn_0x74_0056FD60();
	virtual void vfn_0x78_0056FD60(); virtual void vfn_0x7C_0056FD60(); virtual void vfn_0x80_0056FD60(); virtual void vfn_0x84_0056FD60();
	virtual void vfn_0x88_0056FD60(); virtual void vfn_0x8C_0056FD60(); virtual void vfn_0x90_0056FD60(); virtual void vfn_0x94_0056FD60();
	virtual void vfn_0x98_0056FD60(); virtual void vfn_0x9C_0056FD60(); virtual void vfn_0xA0_0056FD60(); virtual void vfn_0xA4_0056FD60();
	virtual void vfn_0xA8_0056FD60(); virtual void vfn_0xAC_0056FD60(); virtual void vfn_0xB0_0056FD60(); virtual void vfn_0xB4_0056FD60();
	virtual void vfn_0xB8_0056FD60(); virtual void vfn_0xBC_0056FD60(); virtual void vfn_0xC0_0056FD60(); virtual void vfn_0xC4_0056FD60();
	virtual void vfn_0xC8_0056FD60(); virtual void vfn_0xCC_0056FD60(); virtual void vfn_0xD0_0056FD60(); virtual void vfn_0xD4_0056FD60();
	virtual void vfn_0xD8_0056FD60(); virtual void vfn_0xDC_0056FD60(); virtual void vfn_0xE0_0056FD60(); virtual void vfn_0xE4_0056FD60();
	virtual void vfn_0xE8_0056FD60(); virtual void vfn_0xEC_0056FD60(); virtual void vfn_0xF0_0056FD60(); virtual void vfn_0xF4_0056FD60();
	virtual void vfn_0xF8_0056FD60();
	virtual void DoAnimationTick_0056FD60(uint32_t tick, float elapsed);   // +0xFC
	void UpdateSimSpeed_0056FD60();                  // 0x00507BF0
	
	protected:
	uint8_t pad_0x004[0x44 - 4];
	std::list<cSC4Watercraft_0056FD60 *> automata;   // +0x44
};

class cSC4WatercraftManager_0056FD60 : public cSC4AutomataManager_0056FD60
{
public:
protected:
	// 0x00568CE0, body visible ahead of its caller: cl then knows that only the position is passed on to other functions
	// (written after its assembly, not byte-verified here)
	bool GetDockPosition_0056FD60(cISC4Occupant_0056FD60 *dock, cS3DVector3_0056FD60 *position, cS3DVector3_0056FD60 *direction, bool alongSide)
	{
		if (!dock)
			return false;
		dock->GetPosition(position);
		position->y = DAT_00b43cf4_0056FD60->GetSeaLevel();
		cS3DVector3_0056FD60 directions[4] = { cS3DVector3_0056FD60(0.0f, 0.0f, 1.0f), cS3DVector3_0056FD60(-1.0f, 0.0f, 0.0f),
			cS3DVector3_0056FD60(0.0f, 0.0f, -1.0f), cS3DVector3_0056FD60(1.0f, 0.0f, 0.0f) };
		cRZAutoRefCount<cISC4PropOccupant_0056FD60> building;
		if (!dock->QueryInterface(0xe9793a65, reinterpret_cast<void **>(&building.p)) || !building.p)
			return false;
		int orientation = building->GetOrientation();
		cS3DVector3_0056FD60 minimum, maximum;
		building->AsOccupant()->GetBoundingBox(&minimum, &maximum);
		cS3DVector3_0056FD60 front = directions[orientation];
		*direction = front;
		float length;
		if ((float)fabs(direction->x) > (float)fabs(direction->z))
			length = maximum.x - minimum.x;
		else
			length = maximum.z - minimum.z;
		front = front * (1.0f / front.Length());
		*direction = front;
		cS3DVector3_0056FD60 offset;
		if (alongSide)
		{
			cS3DVector3_0056FD60 side(direction->z, 0.0f, -direction->x);
			side = side * (1.0f / side.Length());
			offset = side * (length * 0.333333f);
		}
		else
			offset = front * (length * 0.5f);
		*position += offset;
		return true;
	}
	bool ClearToLaunchBoat_0056FD60(int x, int z, int radius);                                                 // 0x00568FD0
	void CreateFerryCourses(cFerryStationMap_0056FD60::iterator station, cFerryTripInfo_0056FD60 *trip, cFerryCourse_0056FD60 *outbound, cFerryCourse_0056FD60 *inbound);   // 0x0056FD60

	uint8_t pad_0x048[0xa88 - 0x48];
	bool ferryTripsChanged;        // +0xa88
	cFerryStationMap_0056FD60 stations;     // +0xa8c
	uint8_t pad_0xaa0[0xab4 - 0xaa0];
	cHarborMap_0056FD60 harbors;            // +0xab4
};


struct sRouteCell_0056FD60
{
	short x, z;
	uint8_t inFlags, outFlags, isStep, entryEdge, exitEdge, field_0x09;
};

class cSC4CompressedRouteReader_0056FD60
{
public:
	void Open(const cRouteBytes_0056FD60 *route);   // 0x006D64B0
	bool GetNext(sRouteCell_0056FD60 *cell);        // 0x006D6510

	const cRouteBytes_0056FD60 *bytes;
	const uint8_t *next;
	uint8_t stepsLeft, stepIndex, stepBits;
	bool done;
	sRouteCell_0056FD60 cell;   // +0x0c
};

#pragma code_seg(".text$0056FD60")
void cSC4WatercraftManager_0056FD60::CreateFerryCourses(cFerryStationMap_0056FD60::iterator station, cFerryTripInfo_0056FD60 *trip, cFerryCourse_0056FD60 *outbound, cFerryCourse_0056FD60 *inbound)
{
	float speed;
	if (!trip->boat)
		speed = 1.0f;
	else
		speed = trip->boat->GetRadius();
	cS3DVector3_0056FD60 direction, position;
	GetDockPosition_0056FD60((*station).second.dock, &position, &direction, false);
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
		cFerryStationMap_0056FD60::iterator destination = stations.find(trip->trip.to);
		if (destination != stations.end())
		{
			cS3DVector3_0056FD60 direction, position;
			GetDockPosition_0056FD60((*destination).second.dock, &position, &direction, false);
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
		cSC4CompressedRouteReader_0056FD60 reader;
		sRouteCell_0056FD60 cell;
		int cells = 0;
		reader.Open(&trip->trip.returnRoute);
		while (reader.GetNext(&cell))
		{
			++cells;
			if (ClearToLaunchBoat_0056FD60(cell.x, cell.z, 2))
			{
				sRouteCell_0056FD60 nextCell;
				if (reader.GetNext(&nextCell))
				{
					++cells;
					cS3DVector3_0056FD60 position, nextPosition;
					DAT_00b43cec_0056FD60->CellCenterToPosition(cell.x, cell.z, &position.x, &position.z);
					DAT_00b43cec_0056FD60->CellCenterToPosition(nextCell.x, nextCell.z, &nextPosition.x, &nextPosition.z);
					cS3DVector3_0056FD60 direction = nextPosition - position;
					position.y = DAT_00b43cf4_0056FD60->GetSeaLevel();
					nextPosition.y = DAT_00b43cf4_0056FD60->GetSeaLevel();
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
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
