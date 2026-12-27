#include <vector>
#include <math.h>
#include "gzcom.h"
#pragma intrinsic(sqrt)
#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

extern const float DAT_00b0a18c_005710A0;   // 1.0f
extern float DAT_00b22a80_005710A0;         // fill value of an unset vector component
struct cS3DVector3_005710A0
{
	float x, y, z;
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }
	cS3DVector3_005710A0() : x(DAT_00b22a80_005710A0), y(DAT_00b22a80_005710A0), z(DAT_00b22a80_005710A0) {}
	cS3DVector3_005710A0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_005710A0(const cS3DVector3_005710A0 &o) : x(o[0]), y(o[1]), z(o[2]) {}
	cS3DVector3_005710A0 &operator=(const cS3DVector3_005710A0 &o) { x = o[0]; y = o[1]; z = o[2]; return *this; }
	cS3DVector3_005710A0 operator+(const cS3DVector3_005710A0 &o) const { return cS3DVector3_005710A0(x + o[0], y + o[1], z + o[2]); }
	cS3DVector3_005710A0 operator*(float factor) const { return cS3DVector3_005710A0(x * factor, y * factor, z * factor); }
	cS3DVector3_005710A0 &operator+=(const cS3DVector3_005710A0 &o) { x += o[0]; y += o[1]; z += o[2]; return *this; }
	// codegen-only: __forceinline because plain inline leaves two calls here; the original expands both
	__forceinline void Normalize() { float inverse = DAT_00b0a18c_005710A0 / (float)sqrt(x * x + y * y + z * z); x *= inverse; y *= inverse; z *= inverse; }
};
struct cGZPersistResourceKey
{
	uint32_t type, group, instance;
	cGZPersistResourceKey() : type(0), group(0), instance(0) {}
};

// assignment is a call in the original (0x005447B0)
template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount &operator=(T *q);
	T *operator->() const { return p; }
	operator T *() const { return p; }
	T *p;
};
typedef std::vector<uint8_t> cRoute_005710A0;   // one direction per step

class cISC4Occupant_005710A0 : public cIGZUnknown
{
};
class cSC4Watercraft_005710A0
{
public:
	bool IsNeighborConnectionAllowed();            // 0x00566DA0
	void SetRoute(cRoute_005710A0 route, cISC4Occupant_005710A0 *pier);   // 0x0056F510, keeps a reference to the pier
	void SetWaitTime(float time)
	{
		field_0x2b4 = time;
		field_0x2b8 = 0;
	}

	char pad_0x000[0x2b4];
	float field_0x2b4;
	int field_0x2b8;
	char pad_0x2bc[0x2e8 - 0x2bc];
	cS3DVector3_005710A0 field_0x2e8;
	cS3DVector3_005710A0 field_0x2f4;
	cS3DVector3_005710A0 field_0x300;
	cS3DVector3_005710A0 field_0x30c;
};
class cISC4Automaton_005710A0
{
public:
	V4 V4 V4 V4
	virtual void MoveTo(const cS3DVector3_005710A0 &position, const cS3DVector3_005710A0 &direction) = 0;   // +0x40
	virtual float GetRadius() = 0;                                                                        // +0x44
	V16 V16 V1 V1
	virtual void PushState(int state, int arg1, float duration, int arg3, int arg4, int arg5, int arg6) = 0;   // +0xd0
	V4 V1 V1
	virtual int GetBehavior() = 0;                                                                           // +0xec
};
class cISC4City_005710A0
{
public:
	V64 V16 V4 V4 V4 V1
	virtual int CellCountX() = 0;                                             // +0x174
	virtual int CellCountZ() = 0;                                             // +0x178
	virtual void PositionToCell(float x, float z, int *cellX, int *cellZ) = 0;   // +0x17c
};
class cISC4NeighborConnection_005710A0 : public cIGZUnknown
{
public:
	V1 V1 V1
	virtual void GetConnectionCell(int *cellX, int *cellZ) = 0;   // +0x18
};
// list of smart pointers, constructor and destructor are calls in the original
struct cNeighborConnectionList_005710A0
{
	struct cNode_005710A0
	{
		cNode_005710A0 *next, *prev;
		cRZAutoRefCount<cISC4NeighborConnection_005710A0> connection;
	};
	cNeighborConnectionList_005710A0();    // 0x004124F0
	~cNeighborConnectionList_005710A0();   // 0x00411F80
	cNode_005710A0 *head;
};
class cISC4NeighborsSimulator_005710A0
{
public:
	V16 V1
	virtual void GetConnectionsOfType(int network, cNeighborConnectionList_005710A0 *connections) = 0;   // +0x44
};
class cISC4TrafficSimulator_005710A0
{
public:
	V16 V16 V1
	virtual bool GetWaterRoute(int fromX, int fromZ, int toX, int toZ, cRoute_005710A0 *route) = 0;   // +0x84
};
class cRZRandomMT_005710A0
{
public:
	double Rand();   // 0x00913A29
};
class cIGZMessageTarget2_005710A0;

extern cISC4City_005710A0 *DAT_00b43cec_005710A0;
extern cISC4NeighborsSimulator_005710A0 *DAT_00b43d8c_005710A0;
extern cISC4TrafficSimulator_005710A0 *DAT_00b43da8_005710A0;
extern cRZRandomMT_005710A0 *DAT_00b22a78_005710A0;
extern int DAT_00b0a164_005710A0;   // cells next to the map's edge where no boat may start

struct cDispatchRequest_005710A0
{
	int field_0x00;
	cRZAutoRefCount<cISC4Occupant_005710A0> pier;          // 0x04
	cRZAutoRefCount<cSC4Watercraft_005710A0> watercraft;   // 0x08
};

class cSC4WatercraftManager_005710A0
{
public:
	V4 V4 V4 V1 V1 V1
	virtual cISC4Automaton_005710A0 *CreateAutomaton_005710A0(uint32_t group, const cS3DVector3_005710A0 &position, uint32_t flags,
		const cGZPersistResourceKey &key, cIGZMessageTarget2_005710A0 *target, uint8_t arg5, const cS3DVector3_005710A0 *direction);   // +0x3c

	bool GetStart_005710A0(cISC4Occupant_005710A0 *pier, cS3DVector3_005710A0 *position, cS3DVector3_005710A0 *direction, int arg3);   // 0x00568CE0
	bool Launch(cDispatchRequest_005710A0 *request, int arg1, uint32_t group);
};
#pragma code_seg(".text$005710A0")
// creates a boat in front of its pier and sends it to a neighbour connection when there is a route
bool cSC4WatercraftManager_005710A0::Launch(cDispatchRequest_005710A0 *request, int arg1, uint32_t group)
{
	cS3DVector3_005710A0 position;
	cS3DVector3_005710A0 direction;
	if (!GetStart_005710A0(request->pier, &position, &direction, 0))
		return false;
	int cellX, cellZ;
	DAT_00b43cec_005710A0->PositionToCell(position[0], position[2], &cellX, &cellZ);
	if (cellX < DAT_00b0a164_005710A0 || cellX > DAT_00b43cec_005710A0->CellCountX() - DAT_00b0a164_005710A0 ||
	    cellZ < DAT_00b0a164_005710A0 || cellZ > DAT_00b43cec_005710A0->CellCountZ() - DAT_00b0a164_005710A0)
		return false;

	position += direction * 0.5f;
	cS3DVector3_005710A0 start = position;
	if (group != 0x4416)
	{
		cS3DVector3_005710A0 side(-(-direction[2]), 0.0f, -direction[0]);
		side.Normalize();
		start += side * 32.0f;
	}
	cISC4Automaton_005710A0 *automaton = CreateAutomaton_005710A0(group, start, 0x10002, cGZPersistResourceKey(), 0, 0, 0);
	if (!automaton)
		return false;
	if (group == 0x4416)
	{
		position = position + direction * automaton->GetRadius() * 1.5f;
	}
	else
	{
		cS3DVector3_005710A0 side(-(-direction[2]), 0.0f, -direction[0]);
		side.Normalize();
		position += side * automaton->GetRadius();
	}
	automaton->MoveTo(position, direction);

	request->watercraft = reinterpret_cast<cSC4Watercraft_005710A0 *>(automaton);
	bool hasRoute = false;
	if (request->watercraft && request->watercraft->IsNeighborConnectionAllowed())
	{
		if (automaton->GetBehavior() != 0)
			automaton->PushState(0, 0, -1.0f, 0, 0, 0, 0);
		automaton->PushState(0x4e, 0, -1.0f, 0, 0, 0, 0);
		float duration = 30000.0f;
		if (DAT_00b22a78_005710A0)
			duration = ((float)DAT_00b22a78_005710A0->Rand() + 1.0f) * 30000.0f;
		automaton->PushState(0x4c, 0, duration, 0, 0, 0, 0);

		int startX, startZ;
		DAT_00b43cec_005710A0->PositionToCell(position[0], position[2], &startX, &startZ);
		cNeighborConnectionList_005710A0 connections;
		DAT_00b43d8c_005710A0->GetConnectionsOfType(9, &connections);
		for (cNeighborConnectionList_005710A0::cNode_005710A0 *node = connections.head->next; node != connections.head; node = node->next)
		{
			if (node->connection)
			{
				cRoute_005710A0 route;
				int edgeX, edgeZ;
				node->connection->GetConnectionCell(&edgeX, &edgeZ);
				if (edgeX < 0)
					edgeX++;
				if (edgeX == DAT_00b43cec_005710A0->CellCountX())
					edgeX--;
				if (edgeZ < 0)
					edgeZ++;
				if (edgeZ == DAT_00b43cec_005710A0->CellCountZ())
					edgeZ--;
				if (request->watercraft && DAT_00b43da8_005710A0->GetWaterRoute(startX, startZ, edgeX, edgeZ, &route))
				{
					request->watercraft->SetRoute(route, request->pier);
					hasRoute = true;
					break;
				}
			}
		}
	}
	if (!hasRoute && automaton->GetBehavior() != 0x4c)
	{
		automaton->PushState(0x4c, 0, -1.0f, 0, 0, 0, 0);
		if (request->watercraft)
		{
			request->watercraft->SetWaitTime(60000.0f);
			request->watercraft->field_0x2e8 = request->watercraft->field_0x2f4;
			request->watercraft->field_0x300 = request->watercraft->field_0x30c;
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
