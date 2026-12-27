//@@block 00556460
// cSC4TrailerVehicle_00556460::TickFollowingCars: moves the cars behind the engine. Each car's front end is put on the path at the
// rear end of the vehicle before it, going back through the path and the tiles already passed.
#include <math.h>
#include <deque>
#include <vector>
#pragma intrinsic(sqrt)

extern const float DAT_00b0a088_00556460;    // 1.0f
extern float DAT_00b22954_00556460;          // fill value of an unset vector component

struct cS3DVector3_00556460
{
	float x, y, z;
	cS3DVector3_00556460() : x(DAT_00b22954_00556460), y(DAT_00b22954_00556460), z(DAT_00b22954_00556460) {}
	cS3DVector3_00556460(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_00556460(const cS3DVector3_00556460 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_00556460 &operator=(const cS3DVector3_00556460 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_00556460 operator+(const cS3DVector3_00556460 &o) const { return cS3DVector3_00556460(x + o.x, y + o.y, z + o.z); }
	cS3DVector3_00556460 operator-(const cS3DVector3_00556460 &o) const { return cS3DVector3_00556460(x - o.x, y - o.y, z - o.z); }
	cS3DVector3_00556460 operator*(float f) const { return cS3DVector3_00556460(x * f, y * f, z * f); }
	cS3DVector3_00556460 &operator*=(float f) { x *= f; y *= f; z *= f; return *this; }
	float LengthSquared_00556460() const { return x * x + y * y + z * z; }
	float Length() const { return (float)sqrt(LengthSquared_00556460()); }
	void Normalize() { *this *= DAT_00b0a088_00556460 / Length(); }
};
typedef std::vector<cS3DVector3_00556460> cPathPoints_00556460;

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

class cISC4PathInfo_00556460
{
public:
	V1 V1 V1
	virtual cPathPoints_00556460 *GetPath(int pathId, int);                              // +0x0c
};
class cISC4NetworkOccupant_00556460
{
public:
	V16 V16 V16 V1
	virtual cISC4PathInfo_00556460 *GetPathInfo();                          // +0xc4
};
class cISC4TrafficNetwork_00556460;
class cISC4City_00556460
{
public:
	V16 V16 V4 V4
	virtual cISC4TrafficNetwork_00556460 *GetTrafficNetwork();                         // +0xa0
};
extern cISC4City_00556460 *DAT_00b43cec_00556460;

struct tPassedTile_00556460                                   // sixteen in each node of the deque
{
	cISC4NetworkOccupant_00556460 *occupant;
	int pathId;
};
typedef std::deque<tPassedTile_00556460> cPassedTiles_00556460;

class cSC4TrailerVehicle_00556460
{
public:
	V4 V1 V1 V1
	virtual void GetPosition(cS3DVector3_00556460 &position);                            // +0x1c
	V4 V1 V1 V1
	virtual void GetOrientation(cS3DVector3_00556460 &direction);                        // +0x3c
	virtual void MoveTo(const cS3DVector3_00556460 &position, const cS3DVector3_00556460 &direction);   // +0x40
	virtual float GetRadius();                                                  // +0x44
	V4 V4 V4 V1
	virtual bool CheckAutomataFlag_00556460(int flag);                                             // +0x7c
	virtual float GetOpacity_00556460();                                                 // +0x80
	virtual void SetOpacity(float opacity, float step);                         // +0x84
	V16 V16 V16 V1
	virtual void vfn_0x14c(float elapsed);
	V16 V16 V16
	virtual void SetPath(cISC4NetworkOccupant_00556460 *occupant, int pathId, cPathPoints_00556460 *path, bool);   // +0x210
	V16 V16 V4 V4 V4 V1
	virtual void SetPathPos(const cS3DVector3_00556460 &position);                 // +0x2c8
	virtual const cS3DVector3_00556460 &GetPrevOrient();                             // +0x2cc
	virtual void SetPrevOrient(const cS3DVector3_00556460 &direction);               // +0x2d0
	V16 V1
	// where the path between two of its points is at the distance of the coupling from a vehicle's rear end
	virtual bool FindPointOnPathSegment_00556460(const cS3DVector3_00556460 &rearEnd, const cS3DVector3_00556460 &point, const cS3DVector3_00556460 &nextPoint,
		cS3DVector3_00556460 &couplingPoint);                                        // +0x318

	void TickFollowingCars(float elapsed);

	char pad_0x004[0x7c - 4];
	float length;                       // +0x7c
	char pad_0x080[0x1ec - 0x80];
	cISC4NetworkOccupant_00556460 *occupant;            // +0x1ec
	int field_0x1f0;
	int pathId;                         // +0x1f4
	cPathPoints_00556460 *path;                  // +0x1f8
	unsigned int segment;               // +0x1fc
	char pad_0x200[0x264 - 0x200];
	cS3DVector3_00556460 front;                  // +0x264
	char pad_0x270[0x27c - 0x270];
	cPassedTiles_00556460 tiles;                 // +0x27c
	char pad_0x2a4[0x2c4 - 0x27c - sizeof(cPassedTiles_00556460)];
	std::vector<cSC4TrailerVehicle_00556460 *> cars;   // +0x2c4
};

#pragma code_seg(".text$00556460")
void cSC4TrailerVehicle_00556460::TickFollowingCars(float elapsed)
{
	DAT_00b43cec_00556460->GetTrafficNetwork();
	cS3DVector3_00556460 point;
	cS3DVector3_00556460 nextPoint;
	cS3DVector3_00556460 couplingPoint;
	cPathPoints_00556460 *carPath = path;
	bool onPath = false;
	cPassedTiles_00556460::reverse_iterator tile = tiles.rend();
	float opacity = GetOpacity_00556460();
	cISC4NetworkOccupant_00556460 *carOccupant = occupant;
	int carPathId = pathId;
	unsigned int carSegment;
	if (carPath)
	{
		nextPoint = front;
		carSegment = segment;
		onPath = true;
	}
	cSC4TrailerVehicle_00556460 *previous = this;
	for (std::vector<cSC4TrailerVehicle_00556460 *>::iterator it = cars.begin(); it != cars.end(); ++it)
	{
		cSC4TrailerVehicle_00556460 *car = *it;
		if (opacity < 1.0f && CheckAutomataFlag_00556460(1))
		{
			car->SetOpacity(opacity, 0.01f);
			car->vfn_0x14c(elapsed);
		}
		cS3DVector3_00556460 rearEnd;
		cS3DVector3_00556460 previousDirection;
		previous->GetPosition(rearEnd);
		previous->GetOrientation(previousDirection);
		rearEnd = rearEnd - previousDirection * previous->GetRadius();
		for (;;)
		{
			if (!onPath)
				return;
			if (carPath && carSegment < carPath->size())
			{
				point = (*carPath)[carSegment];
				if (FindPointOnPathSegment_00556460(rearEnd, point, nextPoint, couplingPoint))
					break;
			}
			if (carSegment > 0)
				--carSegment;
			else
			{
				onPath = false;
				if (tile == tiles.rend())
					tile = tiles.rbegin();
				else
					++tile;
				if (tile == tiles.rend())
					continue;
				tPassedTile_00556460 &passed = *(tile.base() - 1);   // the binary adds -1 with the full index arithmetic (0x005567BD)
				cISC4NetworkOccupant_00556460 *passedOccupant = passed.occupant;
				if (!passedOccupant)
					continue;
				cISC4PathInfo_00556460 *pathInfo = passedOccupant->GetPathInfo();
				if (!pathInfo)
					continue;
				carPath = pathInfo->GetPath(passed.pathId, 0);
				if (!carPath)
					continue;
				carSegment = carPath->size() - 2;
				onPath = true;
				carOccupant = passedOccupant;
				carPathId = passed.pathId;
			}
			nextPoint = point;
		}
		car->SetPathPos(couplingPoint);
		car->SetPath(carOccupant, carPathId, carPath, true);
		cS3DVector3_00556460 direction = nextPoint - point;
		direction.Normalize();
		direction = (direction + car->GetPrevOrient()) * 0.5f;
		cS3DVector3_00556460 center = couplingPoint - direction * (length * 0.5f);   // stored completely before the first push (0x005569D6)
		car->MoveTo(center, direction);
		car->SetPrevOrient(direction);
		previous = car;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
