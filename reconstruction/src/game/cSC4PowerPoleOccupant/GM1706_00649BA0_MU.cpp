// cSC4PowerPoleOccupant: the wires between two poles. These functions stand in one file: cl orders the copies
// of the anchors by the registers the bodies above leave alone.
#include <vector>
#include <list>
#include <math.h>
#include "cISTETerrain.h"
#pragma intrinsic(sqrt)

extern float DAT_00b46778_0064D510;                 // the coordinate a new vector starts with
extern float DAT_00b46760, DAT_00b4675c;   // cell size in x and z

struct cS3DVector3
{
	float x, y, z;
	cS3DVector3() : x(DAT_00b46778_0064D510), y(DAT_00b46778_0064D510), z(DAT_00b46778_0064D510) {}
	// memberwise: the original loads the components one by one from the arrays (0x0064E617)
	cS3DVector3(const cS3DVector3 &v) : x(v.x), y(v.y), z(v.z) {}
	cS3DVector3(float newX, float newY, float newZ) : x(newX), y(newY), z(newZ) {}
	cS3DVector3 &operator=(const cS3DVector3 &v) { x = v.x; y = v.y; z = v.z; return *this; }
	cS3DVector3 &operator+=(const cS3DVector3 &v) { x += v.x; y += v.y; z += v.z; return *this; }
	cS3DVector3 operator-(const cS3DVector3 &v) const { return cS3DVector3(x - v.x, y - v.y, z - v.z); }
	cS3DVector3 operator+(const cS3DVector3 &v) const { return cS3DVector3(x + v.x, y + v.y, z + v.z); }
	cS3DVector3 operator*(float s) const { return cS3DVector3(x * s, y * s, z * s); }
	float Length() const { return (float)sqrt(z * z + y * y + x * x); }
	float Normalize();
};
extern float DAT_00b0c0ac_0064D510;                 // 1
inline float cS3DVector3::Normalize()
{
	float length = Length();
	float scale = DAT_00b0c0ac_0064D510 / length;
	x *= scale; y *= scale; z *= scale;
	return length;
}
// wire shape: sag (percent of the squared length) and its limit, control point offset (percent) and its limit,
// length of a segment, least number of points
extern float DAT_00b46748, DAT_00b4674c, DAT_00b46750, DAT_00b46754, DAT_00b46744;
extern unsigned long DAT_00b46740_0064D510;
__forceinline const float &Min_0064D510(const float &a, const float &b) { return (b < a) ? b : a; }
__forceinline const float &Max(const float &a, const float &b) { return (a < b) ? b : a; }
typedef std::vector<cS3DVector3> tWirePoints_0064D510;
typedef std::vector<tWirePoints_0064D510> tWireList_0064D510;

#define VFN4(a) virtual void vfn_##a##0(); virtual void vfn_##a##4(); virtual void vfn_##a##8(); virtual void vfn_##a##c();
extern cISTETerrain *DAT_00b43cf4_0064D510;

class cISC4PowerPoleOccupant
{
public:
	virtual void QueryInterface();
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void GetCell(uint32_t *cellX, uint32_t *cellZ);      // +0x20
};
class cISC4Occupant
{
public:
	VFN4(0x00) VFN4(0x01) VFN4(0x02)
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void PostOccupantMessage(uint32_t change, int data);          // +0x3c
};

class cSC4PowerPoleOccupant;
class cISC4WireModel_0064D510
{
public:
	virtual void QueryInterface();
	virtual uint32_t AddRef();
};
struct tWireModelEntry_0064D510                                          // 0x10 bytes
{
	int field_0x00, field_0x04;
	cISC4WireModel_0064D510 *model;                                      // +0x08
	int field_0x0c;
};
typedef std::vector<tWireModelEntry_0064D510> tWireModelList_0064D510;

struct tPoleConnection_0064D510                                          // 0x2c bytes
{
	cSC4PowerPoleOccupant *pole;                                // +0x00, holds a reference
	std::list<cISC4WireModel_0064D510 *> models;                         // +0x04
	bool field_0x08;
	bool ownsWires;                                             // +0x09
	uint32_t cellX, cellZ;                                      // +0x0c
	tWireList_0064D510 wires;                                            // +0x14
	tWireList_0064D510 waterWires;                                       // +0x20
};

unsigned char __cdecl GetDirection_0064D510(uint32_t fromX, uint32_t fromZ, uint32_t toX, uint32_t toZ);   // 0x0061F4C0
void __cdecl EvaluateWire_0064D510(const cS3DVector3 &from, const cS3DVector3 &fromControl, const cS3DVector3 &toControl,
	const cS3DVector3 &to, cS3DVector3 *points, int count);   // 0x006493B0

class cSC4PowerPoleOccupant : public cISC4PowerPoleOccupant
{
public:
	void ConnectTo(cSC4PowerPoleOccupant *other, const tWireModelList_0064D510 *models);
	void ConnectWires(cSC4PowerPoleOccupant *other);
	bool GetWireAnchors(unsigned char direction, cS3DVector3 *anchors);  // 0x00649BA0
	void GetWireCurve(cS3DVector3 start, cS3DVector3 end, cS3DVector3 *startTangent, cS3DVector3 *endTangent, unsigned int *count);   // 0x0064A6C0
	void AddWireModels(tPoleConnection_0064D510 *connection, const tWireModelList_0064D510 *models);   // 0x0064B6E0
	cS3DVector3 GetPosition() const { return mPosition; }        // by value: one temporary per += in GetWireAnchors
	char pad_0x04[4];
	cISC4Occupant mOccupant;                                    // +0x08, TODO(layout): the occupant interface, a base in the original
	char pad_0x0c[0xa0 - 0x0c];
	cS3DVector3 mPosition;                                      // +0xa0
	std::vector<tPoleConnection_0064D510> mConnections;                  // +0xac
	char pad_0xb8[0xc8 - 0xb8];
	uint32_t mCellX, mCellZ;                                    // +0xc8
	bool mChanged;                                              // +0xd0
	char pad_0xd1[0xe4 - 0xd1];
	cS3DVector3 *mAnchors;                                      // +0xe4, four per direction
};

// Evaluates the cubic Bezier curve of a power line wire from one end to the other, shaped by two control points, at count evenly
// spaced parameters; the start point itself is not written. Names are inferred.
#pragma code_seg(".text$006493B0")
void EvaluateWire_0064D510(const cS3DVector3 &from, const cS3DVector3 &fromControl, const cS3DVector3 &toControl,
	const cS3DVector3 &to, cS3DVector3 *points, int count)
{
	const float step = (float)(1.0 / (float)count);
	double t = step;
	for (int i = 0; i < count; ++i)
	{
		double t2 = t * t;
		double t3 = t2 * t;
		// the weights of the four points
		double a = 1.0 - 3.0 * t + 3.0 * t2 - t3;
		double b = 3.0 * t - 6.0 * t2 + 3.0 * t3;
		double c = 3.0 * t2 - 3.0 * t3;
		double d = t3;
		points[i].x = (float)(from.x * a + fromControl.x * b + toControl.x * c + to.x * d);
		points[i].y = (float)(from.y * a + fromControl.y * b + toControl.y * c + to.y * d);
		points[i].z = (float)(from.z * a + fromControl.z * b + toControl.z * c + to.z * d);
		t += step;
	}
}
#pragma code_seg()
#pragma code_seg(".text$00649BA0")
bool cSC4PowerPoleOccupant::GetWireAnchors(unsigned char direction, cS3DVector3 *anchors)
{
	unsigned char side = direction % 4;
	int first = side * 4;
	anchors[0] = mAnchors[first + 0];
	anchors[0] += GetPosition();
	anchors[1] = mAnchors[first + 1];
	anchors[1] += GetPosition();
	anchors[2] = mAnchors[first + 2];
	anchors[2] += GetPosition();
	anchors[3] = mAnchors[first + 3];
	anchors[3] += GetPosition();
	return true;
}
#pragma code_seg()
#pragma code_seg(".text$0064A6C0")
void cSC4PowerPoleOccupant::GetWireCurve(cS3DVector3 p1, cS3DVector3 p2, cS3DVector3* o1, cS3DVector3* o2, unsigned int* o3)
{
    cS3DVector3 d = p2 - p1;
    float len = d.Length();
    d.Normalize();
    float off = Min_0064D510((DAT_00b46750 * 0.01f) * len, DAT_00b46754);
    float drop = Min_0064D510(((DAT_00b46748 * 0.01f) * len) * len, DAT_00b4674c);
    float half = len * 0.5f;
    *o1 = d * (half - off) + p1;
    float* p1y = &o1->y; *p1y -= drop;
    *o2 = d * (half + off) + p1;
    float* p2y = &o2->y; *p2y -= drop;
    float cnt = (float)DAT_00b46740_0064D510;
    float r = len / DAT_00b46744;
    *o3 = (unsigned int)Max(r, cnt);
}
#pragma code_seg()
// cl keeps the list head and the vector members of the connection in
// registers across the calls that follow.
#pragma code_seg(".text$0064B6E0")
void cSC4PowerPoleOccupant::AddWireModels(tPoleConnection_0064D510 *connection, const tWireModelList_0064D510 *models)
{
	if (models)
	{
		int count = models->size();
		for (int i = 0; i < count; ++i)
		{
			cISC4WireModel_0064D510 *model = (*models)[i].model;
			model->AddRef();
			connection->models.push_back(model);
		}
	}
}
#pragma code_seg()

#pragma code_seg(".text$0064D510")
// Builds the wires to a pole this one is connected to already.
void cSC4PowerPoleOccupant::ConnectWires(cSC4PowerPoleOccupant *other)
{
	if (!other)
		return;
	uint32_t cellX, cellZ;
	other->GetCell(&cellX, &cellZ);
	for (std::vector<tPoleConnection_0064D510>::iterator it = mConnections.begin(), last = mConnections.end(); it != last; ++it)
	{
		if (it->pole == other && it->ownsWires)
		{
			uint32_t ownX = (int)(mPosition.x / DAT_00b46760);
			uint32_t ownZ = (int)(mPosition.z / DAT_00b4675c);
			if (cellX == ownX && cellZ == ownZ)
				return;
			it->wires.clear();
			unsigned char direction = GetDirection_0064D510(ownX, ownZ, cellX, cellZ);
			cS3DVector3 otherAnchors[4];
			cS3DVector3 ownAnchors[4];
			GetWireAnchors(direction, ownAnchors);
			other->GetWireAnchors(direction, otherAnchors);
			for (int i = 0; i < 4; ++i)
			{
				cS3DVector3 startTangent;
				cS3DVector3 endTangent;
				unsigned int count;
				GetWireCurve(ownAnchors[i], otherAnchors[i], &startTangent, &endTangent, &count);
				tWirePoints_0064D510 points;
				points.resize(count);
				points[0] = ownAnchors[i];
				EvaluateWire_0064D510(ownAnchors[i], startTangent, endTangent, otherAnchors[i], &points[1], count - 1);
				it->wires.push_back(points);
				if (DAT_00b43cf4_0064D510->CellHasWater(mCellX, mCellZ) || DAT_00b43cf4_0064D510->CellHasWater(cellX, cellZ))
				{
					tWirePoints_0064D510 waterPoints;
					waterPoints.resize(3);
					EvaluateWire_0064D510(ownAnchors[i], startTangent, endTangent, otherAnchors[i], &waterPoints[0], 3);
					it->waterWires.push_back(waterPoints);
				}
			}
			mOccupant.PostOccupantMessage(0x99ef1145, 0);
			mChanged = true;
			return;
		}
	}
}
#pragma code_seg()

#pragma code_seg(".text$0064E3E0")
// Connects this pole to another one unless they are connected already. The pole of the lower cell
// (row by row) builds the wires.
void cSC4PowerPoleOccupant::ConnectTo(cSC4PowerPoleOccupant *other, const tWireModelList_0064D510 *models)
{
	if (!other)
		return;
	uint32_t cellX, cellZ;
	other->GetCell(&cellX, &cellZ);
	// end() is read once (0x0064E410)
	for (std::vector<tPoleConnection_0064D510>::iterator it = mConnections.begin(), last = mConnections.end(); it != last; ++it)
	{
		if (it->cellX == cellX && it->cellZ == cellZ)
			return;
	}
	uint32_t ownX = (int)(mPosition.x / DAT_00b46760);
	uint32_t ownZ = (int)(mPosition.z / DAT_00b4675c);
	if (cellX == ownX && cellZ == ownZ)
		return;

	unsigned char direction = GetDirection_0064D510(ownX, ownZ, cellX, cellZ);
	bool ownsWires = ownZ < cellZ || (ownZ == cellZ && ownX < cellX);

	tPoleConnection_0064D510 connection;
	connection.ownsWires = ownsWires;
	connection.field_0x08 = false;
	connection.pole = other;
	other->AddRef();
	connection.cellX = cellX;
	connection.cellZ = cellZ;
	bool overWater = DAT_00b43cf4_0064D510->CellHasWater(mCellX, mCellZ) || DAT_00b43cf4_0064D510->CellHasWater(cellX, cellZ);

	if (ownsWires)
	{
		cS3DVector3 otherAnchors[4];
		cS3DVector3 ownAnchors[4];
		GetWireAnchors(direction, ownAnchors);
		other->GetWireAnchors(direction, otherAnchors);
		for (int i = 0; i < 4; ++i)
		{
			cS3DVector3 startTangent;
			cS3DVector3 endTangent;
			unsigned int count;
			GetWireCurve(ownAnchors[i], otherAnchors[i], &startTangent, &endTangent, &count);
			tWirePoints_0064D510 points;
			points.resize(count);
			points[0] = ownAnchors[i];
			EvaluateWire_0064D510(ownAnchors[i], startTangent, endTangent, otherAnchors[i], &points[1], count - 1);
			connection.wires.push_back(points);
			if (overWater)
			{
				tWirePoints_0064D510 waterPoints;
				waterPoints.resize(3);
				EvaluateWire_0064D510(ownAnchors[i], startTangent, endTangent, otherAnchors[i], &waterPoints[0], 3);
				connection.waterWires.push_back(waterPoints);
			}
		}
		AddWireModels(&connection, models);
		mOccupant.PostOccupantMessage(0x99ef1145, 0);
	}
	mChanged = true;
	mConnections.push_back(connection);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// submitted: draft8-a; model claude-opus-5-5
// fixes-bug: old draft used z2 before computing it, double 0.01/0.5 literals and wrong store order; params are two JVec_0064A6C0 by value
// submitted: wave3-b; model claude-opus-5-5
// submitted: noratheexplora; model Claude Opus 5.6
