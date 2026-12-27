// cSC4TrailerVehicle_00556A30::AddCarAtEnd: once the last car is two radii away from the entry point, creates the next car there.
#include <math.h>
#include <vector>
#pragma intrinsic(sqrt)
extern float DAT_00b22954_00556A30;
struct cS3DVector3_00556A30
{
	float x, y, z;
	cS3DVector3_00556A30() : x(DAT_00b22954_00556A30), y(DAT_00b22954_00556A30), z(DAT_00b22954_00556A30) {}
	cS3DVector3_00556A30(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_00556A30(const cS3DVector3_00556A30 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_00556A30 &operator=(const cS3DVector3_00556A30 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_00556A30 operator-(const cS3DVector3_00556A30 &o) const { return cS3DVector3_00556A30(x - o.x, y - o.y, z - o.z); }
	float LengthSquared_00556A30() const { return x * x + y * y + z * z; }
	float Length() const { return (float)sqrt(LengthSquared_00556A30()); }
};
struct cGZPersistResourceKey
{
	cGZPersistResourceKey() : type(0), group(0), instance(0) {}
	unsigned long type;
	unsigned long group;
	unsigned long instance;
};
#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
class cSC4TrailerVehicle_00556A30;
class cIGZMessageTarget2_00556A30;
class cSC4AutomataManager_00556A30
{
public:
	V4 V4 V4 V1 V1 V1
	virtual cSC4TrailerVehicle_00556A30 *CreateAutomaton(unsigned long group, const cS3DVector3_00556A30 &position, unsigned long flags, const cGZPersistResourceKey &modelKey,
		cIGZMessageTarget2_00556A30 *target, unsigned char arg5, const cS3DVector3_00556A30 *direction);
};
class cISC4Occupant_00556A30;
class cSC4TrailerVehicle_00556A30
{
public:
	V1
	virtual void AddRef();
	V4 V1
	virtual void GetPosition_00556A30(cS3DVector3_00556A30 &position);                            // +0x1c
	V4 V1 V1 V1
	virtual void GetOrientation(cS3DVector3_00556A30 &direction);                        // +0x3c
	virtual void MoveTo(const cS3DVector3_00556A30 &position, const cS3DVector3_00556A30 &direction);   // +0x40
	virtual float GetRadius();                                                  // +0x44
	V4 V4 V4
	virtual void SetAutomataFlag(int flag, bool on);                                    // +0x78
	virtual bool CheckAutomataFlag_00556A30(int flag);
	V16 V1
	virtual void SetLeader(cSC4TrailerVehicle_00556A30 *leader);                         // +0xc4
	V16 V16 V16 V16 V16 V1 V1
	virtual void SetPath(cISC4Occupant_00556A30 *occupant, int pathId, void *path, bool);  // +0x210
	V4 V1 V1 V1
	virtual const cS3DVector3_00556A30 &GetPathPos();                              // +0x230
	V16 V16 V1
	virtual cSC4AutomataManager_00556A30 *GetTrafficAutomataManager_00556A30();                            // +0x2b8
	bool AddCarAtEnd();
	char pad_0x004[0x84 - 4];
	unsigned long automataFlags;
	char pad_0x088[8];
	unsigned char field_0x90;
	char pad_0x091[0x2b8 - 0x91];
	std::vector<unsigned long> carTypes;
	std::vector<cSC4TrailerVehicle_00556A30 *> cars;
	cS3DVector3_00556A30 entryPosition;
	cISC4Occupant_00556A30 *entryOccupant;
	int entryPathId;
};
#pragma code_seg(".text$00556A30")
bool cSC4TrailerVehicle_00556A30::AddCarAtEnd()
{
	cSC4TrailerVehicle_00556A30 *car = 0;
	cSC4TrailerVehicle_00556A30 *last = cars.empty() ? this : cars.back();
	float radius = last->GetRadius();
	cS3DVector3_00556A30 position = last->GetPathPos();
	if (position.x < 0.0f || position.y < 0.0f || position.z < 0.0f)
		return false;
	if ((position - entryPosition).Length() >= radius + radius)
	{
		cSC4AutomataManager_00556A30 *manager = GetTrafficAutomataManager_00556A30();
		if (manager && !carTypes.empty())
		{
			unsigned long carType = carTypes[cars.size()];
			cSC4TrailerVehicle_00556A30 *created = manager->CreateAutomaton(carType, entryPosition, automataFlags, cGZPersistResourceKey(), 0, field_0x90, 0);
			if (created)
			{
				car = created;
				car->SetAutomataFlag(2, false);
				car->SetLeader(last);
				cS3DVector3_00556A30 direction;
				last->GetOrientation(direction);
				car->MoveTo(entryPosition, direction);
				car->SetPath(entryOccupant, entryPathId, 0, true);
				cars.push_back(car);
				car->AddRef();
			}
		}
	}
	return car != 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
