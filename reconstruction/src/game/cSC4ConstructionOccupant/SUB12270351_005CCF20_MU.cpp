// cSC4ConstructionOccupant_005CCF20: puts one construction prop at a random place inside `area`, on top of the terrain or of the
// building, and cuts the place it takes out of the free area.
#define SLOT_005CCF20(n) virtual void vfn_0x##n();   // slots without a known role are named after their vtable offset
#define SLOT4_005CCF20(n) SLOT_005CCF20(n##0) SLOT_005CCF20(n##4) SLOT_005CCF20(n##8) SLOT_005CCF20(n##c)

struct cS3DVector3_005CCF20
{
	float x, y, z;
	cS3DVector3_005CCF20() {}
	void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};
struct cS3DBox3_005CCF20
{
	cS3DVector3_005CCF20 min, max;
};
struct tFloatRect_005CCF20
{
	float left, top, right, bottom;
};
class cRZRandom_005CCF20
{
public:
	unsigned int RandomUint32Uniform(unsigned int limit);        // 0x9136B1
	double RandomDoubleUniform(double low, double high);         // 0x913761
};
struct tConstructionProp_005CCF20
{
	unsigned int id;
	float width;
	float depth;
};
extern tConstructionProp_005CCF20 *DAT_00b22fa0_005CCF20;                          // the prop table
extern cRZRandom_005CCF20 DAT_00b22fb0_005CCF20;
extern int DAT_00aa2088_005CCF20[4];                                      // orientations; the first two do not turn the prop's sides

class cISC4Occupant_005CCF20
{
public:
	SLOT4_005CCF20(0) SLOT4_005CCF20(1)
	virtual bool GetPosition(cS3DVector3_005CCF20 *position);             // +0x20
	virtual bool SetPosition(const cS3DVector3_005CCF20 *position);       // +0x24
	SLOT_005CCF20(28) SLOT_005CCF20(2c) SLOT4_005CCF20(3) SLOT4_005CCF20(4) SLOT4_005CCF20(5) SLOT4_005CCF20(6) SLOT_005CCF20(70)
	virtual void vfn_0x74(int flag);                             // +0x74
};
class cISC4PropOccupant_005CCF20
{
public:
	SLOT_005CCF20(0) SLOT_005CCF20(4) SLOT_005CCF20(8)
	virtual cISC4Occupant_005CCF20 *AsOccupant();                         // +0x0c
	SLOT4_005CCF20(1) SLOT_005CCF20(20) SLOT_005CCF20(24)
	virtual bool SetOrientation(int orientation);                // +0x28
};
class cISC4BuildingOccupant_005CCF20
{
public:
	SLOT_005CCF20(0) SLOT_005CCF20(4) SLOT_005CCF20(8)
	virtual cISC4Occupant_005CCF20 *AsOccupant();                         // +0x0c
};
class cISC4LotManager_005CCF20
{
public:
	SLOT4_005CCF20(0) SLOT4_005CCF20(1) SLOT4_005CCF20(2) SLOT4_005CCF20(3) SLOT4_005CCF20(4) SLOT4_005CCF20(5) SLOT4_005CCF20(6) SLOT4_005CCF20(7) SLOT4_005CCF20(8) SLOT4_005CCF20(9) SLOT4_005CCF20(a) SLOT4_005CCF20(b)
	SLOT_005CCF20(c0) SLOT_005CCF20(c4) SLOT_005CCF20(c8)
	virtual cISC4BuildingOccupant_005CCF20 *vfn_0xcc(unsigned int id);    // +0xcc
};
class cISC4BuildingDevelopmentSimulator_005CCF20
{
public:
	SLOT4_005CCF20(0) SLOT4_005CCF20(1) SLOT4_005CCF20(2) SLOT4_005CCF20(3) SLOT4_005CCF20(4) SLOT4_005CCF20(5) SLOT4_005CCF20(6) SLOT4_005CCF20(7) SLOT4_005CCF20(8)
	virtual cISC4LotManager_005CCF20 *vfn_0x90();                         // +0x90
};
class cISC4PropManager_005CCF20
{
public:
	SLOT4_005CCF20(0) SLOT4_005CCF20(1) SLOT4_005CCF20(2) SLOT_005CCF20(30) SLOT_005CCF20(34) SLOT_005CCF20(38)
	virtual bool CreateProp(unsigned int id, cISC4PropOccupant_005CCF20 **prop);        // +0x3c
	SLOT4_005CCF20(4) SLOT4_005CCF20(5) SLOT_005CCF20(60)
	virtual bool vfn_0x64(unsigned int id, cISC4Occupant_005CCF20 *occupant);           // +0x64
};
class cISTETerrain_005CCF20
{
public:
	SLOT4_005CCF20(0) SLOT4_005CCF20(1) SLOT4_005CCF20(2) SLOT_005CCF20(30)
	virtual float GetAltitude(float x, float z);                 // +0x34
};
extern cISC4BuildingDevelopmentSimulator_005CCF20 *DAT_00b43d68_005CCF20;
extern cISC4PropManager_005CCF20 *DAT_00b43d10_005CCF20;
extern cISTETerrain_005CCF20 *DAT_00b43cf4_005CCF20;

class cSC4ConstructionOccupant_005CCF20
{
public:
	bool PlaceProp(cS3DBox3_005CCF20 *area, int type, cISC4PropOccupant_005CCF20 **prop, bool visible);

private:
	void SubtractBox_005CCF20(cS3DBox3_005CCF20 *box, const cS3DBox3_005CCF20 *hole);       // 0x5CCD70

	unsigned char pad_0x000[0x68];
	unsigned int mID;                                            // +0x68
};

#pragma code_seg(".text$005CCF20")
bool cSC4ConstructionOccupant_005CCF20::PlaceProp(cS3DBox3_005CCF20 *area, int type, cISC4PropOccupant_005CCF20 **prop, bool visible)
{
	if (DAT_00b43d10_005CCF20->CreateProp(DAT_00b22fa0_005CCF20[type].id, prop))
	{
		float areaWidth = area->max.x - area->min.x;
		float areaDepth = area->max.z - area->min.z;
		int orientation;
		if (areaWidth > DAT_00b22fa0_005CCF20[type].depth && areaDepth > DAT_00b22fa0_005CCF20[type].width)
			orientation = DAT_00aa2088_005CCF20[DAT_00b22fb0_005CCF20.RandomUint32Uniform(4)];
		else
			orientation = DAT_00aa2088_005CCF20[DAT_00b22fb0_005CCF20.RandomUint32Uniform(2)];

		float depth, width;
		if (orientation == 0 || orientation == 2)
		{
			width = DAT_00b22fa0_005CCF20[type].width;
			depth = DAT_00b22fa0_005CCF20[type].depth;
		}
		else
		{
			width = DAT_00b22fa0_005CCF20[type].depth;
			depth = DAT_00b22fa0_005CCF20[type].width;
		}
		float halfWidth = width * 0.5;
		float halfDepth = depth * 0.5;
		cS3DVector3_005CCF20 position;
		position.x = DAT_00b22fb0_005CCF20.RandomDoubleUniform(0.0, areaWidth - width) + area->min.x + halfWidth;
		position.z = DAT_00b22fb0_005CCF20.RandomDoubleUniform(0.0, areaDepth - depth) + area->min.z + halfDepth;

		cISC4BuildingOccupant_005CCF20 *building = DAT_00b43d68_005CCF20->vfn_0x90()->vfn_0xcc(mID);
		if (building)
		{
			cS3DVector3_005CCF20 buildingPosition;
			building->AsOccupant()->GetPosition(&buildingPosition);
			position.y = buildingPosition.y;
		}
		else
		{
			cISTETerrain_005CCF20 *terrain = DAT_00b43cf4_005CCF20;
			tFloatRect_005CCF20 ground;
			ground.left = position.x - halfWidth;
			ground.top = position.z - halfDepth;
			ground.right = position.x + halfWidth;
			ground.bottom = position.z + halfDepth;
			position.y = terrain->GetAltitude(ground.left, ground.top);
			float altitude = terrain->GetAltitude(ground.right, ground.top);
			if (altitude > position.y)
				position.y = altitude;
			altitude = terrain->GetAltitude(ground.right, ground.bottom);
			if (altitude > position.y)
				position.y = altitude;
			altitude = terrain->GetAltitude(ground.left, ground.bottom);
			if (altitude > position.y)
				position.y = altitude;
		}
		(*prop)->AsOccupant()->SetPosition(&position);
		(*prop)->SetOrientation(orientation);
		if (!visible)
			(*prop)->AsOccupant()->vfn_0x74(0x10);
		cISC4PropManager_005CCF20 *manager = DAT_00b43d10_005CCF20;
		unsigned int id = mID;
		manager->vfn_0x64(id, (*prop)->AsOccupant());
		{
			cS3DBox3_005CCF20 box;
			box.min.Set(position.x - halfWidth, 0.0f, position.z - halfDepth);
			box.max.Set(position.x + halfWidth, 1.0f, position.z + halfDepth);
			SubtractBox_005CCF20(area, &box);
		}
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
