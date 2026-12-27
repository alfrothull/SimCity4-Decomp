// cSC4TrafficAutomaton_00554AB0::BeginRoute: puts the automaton at the start of the first tile of its route, on a path that leaves
// towards the second tile.
#include <math.h>
#include <deque>
#include <vector>
#pragma intrinsic(sqrt)

extern const float DAT_00b0a07c_00554AB0;    // 1.0f
extern float DAT_00b2293c_00554AB0;          // fill value of an unset vector component

struct cS3DVector3_00554AB0
{
	float x, y, z;
	cS3DVector3_00554AB0() : x(DAT_00b2293c_00554AB0), y(DAT_00b2293c_00554AB0), z(DAT_00b2293c_00554AB0) {}
	cS3DVector3_00554AB0(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_00554AB0(const cS3DVector3_00554AB0 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_00554AB0 &operator=(const cS3DVector3_00554AB0 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_00554AB0 operator-(const cS3DVector3_00554AB0 &o) const { return cS3DVector3_00554AB0(x - o.x, y - o.y, z - o.z); }
	float LengthSquared_00554AB0() const { return x * x + y * y + z * z; }
	float Length() const { return (float)sqrt(LengthSquared_00554AB0()); }
};
typedef std::vector<cS3DVector3_00554AB0> cPathPoints_00554AB0;

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

class cRZRandomMT_00554AB0;
extern cRZRandomMT_00554AB0 DAT_00b21d78_00554AB0;    // default random generator

class cSC4TrafficAutomaton_00554AB0;
class cISC4PathInfo_00554AB0
{
public:
	V4 V4 V1
	virtual const cPathPoints_00554AB0 *GetRandomPathWildcard(int travelType, int fromEdge, unsigned char toEdge, cRZRandomMT_00554AB0 &random,
		unsigned int &pathKey, int arg);                                        // +0x24
	V4 V4 V4
	virtual void GetPathMidpoint(const cPathPoints_00554AB0 *path, cS3DVector3_00554AB0 &position);   // +0x58
};
class cISC4NetworkOccupant_00554AB0
{
public:
	V16 V16 V16 V1
	virtual cISC4PathInfo_00554AB0 *GetPathInfo();                                       // +0xc4
};
struct cTrafficCell_00554AB0
{
	cISC4NetworkOccupant_00554AB0 *occupant;
	char pad_0x04[0x54 - 0x04];
	cTrafficCell_00554AB0 *next;                                                         // +0x54
};
class cISC4TrafficNetwork_00554AB0
{
public:
	V4 V4 V4 V1 V1
	virtual cTrafficCell_00554AB0 *SafeGetTileInfoAtCell(int cellX, int cellZ);                 // +0x38
};
class cISC4City_00554AB0
{
public:
	V16 V16 V4 V4
	virtual cISC4TrafficNetwork_00554AB0 *GetTrafficNetwork();                         // +0xa0
};
extern cISC4City_00554AB0 *DAT_00b43cec_00554AB0;
class cISC4TrafficManager_00554AB0
{
public:
	V64 V4
	virtual int GetTravelType(cSC4TrafficAutomaton_00554AB0 *automaton);                 // +0x110
};
struct tRouteStep_00554AB0
{
	unsigned char x;
	unsigned char z;
	unsigned char network;
};
typedef std::deque<tRouteStep_00554AB0> cRoute_00554AB0;

class cSC4TrafficAutomaton_00554AB0
{
public:
	V16
	virtual void MoveTo(const cS3DVector3_00554AB0 &position, const cS3DVector3_00554AB0 &direction);   // +0x40
	V4 V4 V4 V1
	virtual void SetAutomataFlag_00554AB0(int flag, bool on);                                    // +0x78
	V1 V16 V16 V16 V4 V4 V1 V1
	virtual void vfn_0x168_00554AB0(int);
	V16 V16 V4 V4 V1
	virtual void SetPath(cISC4NetworkOccupant_00554AB0 *occupant, unsigned int pathKey, const cPathPoints_00554AB0 *path, bool keepPosition);   // +0x210
	V16 V16 V4 V4 V1
	virtual cISC4TrafficManager_00554AB0 *GetTrafficAutomataManager_00554AB0();                           // +0x2b8

	void ClearLookahead_00554AB0();                                                      // 0x00554640
	bool BeginRoute(bool resume);

	char pad_0x004[0x22c - 4];
	cRoute_00554AB0 route;                       // +0x22c
};

#pragma code_seg(".text$00554AB0")
inline unsigned char GetEdge_00554AB0(int cellX, int cellZ, const tRouteStep_00554AB0 &step)
{
	unsigned char edge;
	int stepZ = step.z - cellZ;
	if (stepZ < 0)
		edge = 1;
	else if (stepZ > 0)
		edge = 3;
	else
		edge = step.x - cellX < 0 ? 0 : 2;
	return edge;
}
bool cSC4TrafficAutomaton_00554AB0::BeginRoute(bool resume)
{
	cISC4TrafficNetwork_00554AB0 *automataManager = DAT_00b43cec_00554AB0->GetTrafficNetwork();
	cISC4TrafficManager_00554AB0 *trafficManager = GetTrafficAutomataManager_00554AB0();
	if (!trafficManager)
		return false;
	ClearLookahead_00554AB0();
	vfn_0x168_00554AB0(1);
	SetAutomataFlag_00554AB0(0x2000, false);
	if (resume)
		return true;
	unsigned int pathKey;
	cS3DVector3_00554AB0 position;
	cS3DVector3_00554AB0 direction;
	unsigned char exitEdge = 0xff;
	tRouteStep_00554AB0 step = route.front();
	int cellX = step.x;
	int cellZ = step.z;
	route.pop_front();
	if (!route.empty())
	{
		step = route.front();
		exitEdge = GetEdge_00554AB0(cellX, cellZ, step);
	}
	cTrafficCell_00554AB0 *cell = automataManager->SafeGetTileInfoAtCell(cellX, cellZ);
	for (;;)
	{
		if (!cell)
			return false;
		cISC4NetworkOccupant_00554AB0 *occupant = cell->occupant;
		if (occupant)
		{
			cISC4PathInfo_00554AB0 *pathInfo = occupant->GetPathInfo();
			if (pathInfo)
			{
				const cPathPoints_00554AB0 *path = pathInfo->GetRandomPathWildcard(trafficManager->GetTravelType(this), 0xff, exitEdge, DAT_00b21d78_00554AB0, pathKey, 0);
				if (path)
				{
					SetPath(occupant, pathKey, path, true);
					cS3DVector3_00554AB0 delta = path->back() - path->front();
					float length = delta.Length();
					if (length > 1e-05f)
					{
						float scale = DAT_00b0a07c_00554AB0 / length;
						direction.x = delta.x * scale;
						direction.y = delta.y * scale;
						direction.z = delta.z * scale;
					}
					else
						direction = cS3DVector3_00554AB0(0.0f, 0.0f, 1.0f);
					if (route.empty())
					{
						pathInfo->GetPathMidpoint(path, position);
						SetAutomataFlag_00554AB0(4, true);
					}
					else
						position = path->front();
					MoveTo(position, direction);
					return true;
				}
			}
		}
		cell = cell->next;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
