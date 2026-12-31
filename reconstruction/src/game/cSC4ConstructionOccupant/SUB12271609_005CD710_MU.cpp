// cSC4ConstructionOccupant_005CD710: places a crane on one of the four strips between the building and the lot edge.
#include <math.h>
#include "cS3DVector3.h"
#include "cRZRandom.h"

typedef unsigned int uint32_t;

// default fill value of an unset vector component
extern float g_unsetComponent_00B22F98_005CD710;

struct cS3DBox3_005CD710
{
	cS3DVector3 min, max;
	cS3DBox3_005CD710() : min(g_unsetComponent_00B22F98_005CD710), max(g_unsetComponent_00B22F98_005CD710) { min.Set(1.0f, 1.0f, 1.0f); max.Set(0.0f, 0.0f, 0.0f); }
	cS3DBox3_005CD710(const cS3DVector3 &low, const cS3DVector3 &high) : min(low), max(high) {}
};
// The original selects the address of the smaller value and loads through it.
template <class T> inline const T &Min_005CD710(const T &a, const T &b) { return a < b ? a : b; }

extern cRZRandom gRandom_005CD710;                 // 0x00B22FB0
extern float kCraneMinHeight_005CD710[3];          // 0x00B22F64, 0 = crane type not available
extern float kCraneReach_005CD710[3];              // 0x00B22F70
extern float kCraneClearance_005CD710[3];          // 0x00B22F7C
extern float kCraneBaseSize_005CD710;              // 0x00B0A7E0, 1.5
extern float kCraneMargin_005CD710;                // 0x00B0A7E4, 0.5

class cSC4ConstructionOccupant_005CD710
{
public:
	int AttemptAddOuterCrane(cS3DBox3_005CD710 *strips);
	void CreateCrane_005CD710(float x, float z, int type);                            // 0x005CC820
	void SubtractBox_005CD710(cS3DBox3_005CD710 *box, const cS3DBox3_005CD710 *hole);                   // 0x005CCD70

	char pad_0x000[0xc0];
	cS3DBox3_005CD710 buildingBox;                     // +0xc0
	char pad_0x0d8[0x124 - 0xd8];
	char craneType;                           // +0x124
	char pad_0x125[0x178 - 0x125];
	float craneMinAngle;                      // +0x178
	float craneMaxAngle;                      // +0x17c
};

// strips: 0..3 = the free strips at the four sides, 4..7 = the corners.
#pragma code_seg(".text$005CD710")
int cSC4ConstructionOccupant_005CD710::AttemptAddOuterCrane(cS3DBox3_005CD710 *strips)
{
	float width = strips[1].min.x - strips[3].max.x;
	float depth = strips[2].min.z - strips[0].max.z;
	bool usable[4];
	int sideCount = 4;
	usable[0] = true;
	usable[1] = true;
	usable[2] = true;
	usable[3] = true;
	bool found = false;
	int type;
	float clearance;
	for (type = 0; type < 3 && !found; ++type)
	{
		if (kCraneMinHeight_005CD710[type] != 0.0f)
		{
			sideCount = 4;
			usable[3] = true;
			usable[2] = true;
			usable[1] = true;
			usable[0] = true;
			// a local like the products in 0x005CE110 of this class, which also needs them as float locals
			float minWidth = kCraneReach_005CD710[type] * 0.8f;
			if (width < minWidth && depth < 12.0f)
				continue;
			if (buildingBox.max.y - buildingBox.min.y < 12.0f)
				continue;
			{
				if (width + strips[1].max.x - strips[1].min.x < kCraneReach_005CD710[type])
				{
					usable[3] = false;
					--sideCount;
				}
				if (width + strips[3].max.x - strips[3].min.x < kCraneReach_005CD710[type])
				{
					usable[1] = false;
					--sideCount;
				}
				if (depth + strips[0].max.z - strips[0].min.z < kCraneReach_005CD710[type])
				{
					usable[2] = false;
					--sideCount;
				}
				if (depth + strips[2].max.z - strips[2].min.z < kCraneReach_005CD710[type])
				{
					usable[0] = false;
					--sideCount;
				}
				if (sideCount)
				{
					clearance = kCraneBaseSize_005CD710 + kCraneClearance_005CD710[type] + kCraneMargin_005CD710;
					for (int i = 0; i < 4; ++i)
					{
						if (usable[i])
						{
							switch (i)
							{
								case 0:
								case 2:
									if (strips[i].max.z - strips[i].min.z > clearance)
										continue;
									break;
								case 1:
								case 3:
									if (strips[i].max.x - strips[i].min.x > clearance)
										continue;
									break;
								default:
									continue;
							}
							usable[i] = false;
							--sideCount;
						}
					}
					if (sideCount)
						found = true;
				}
			}
		}
	}
	if (!found)
		return -1;
	--type;
	uint32_t steps = gRandom_005CD710.RandomUint32Uniform(sideCount);
	int side = -1;
	do
	{
		++side;
		while (!usable[side])
			side = (side + 1) & 3;
	}
	while (steps--);
	if (side >= 0 && side <= 3)
	{
		cS3DVector3 direction(g_unsetComponent_00B22F98_005CD710);
		const cS3DBox3_005CD710 &strip = strips[side];
		float x = strip.min.x;
		float x2 = strip.max.x;
		float z = strip.min.z;
		float z2 = strip.max.z;
		float edge = kCraneBaseSize_005CD710 * 0.5f + kCraneMargin_005CD710;
		switch (side)
		{
			case 0:
				direction.x = 0.0f;
				direction.z = 1.0f;
				x = (x2 - x) * 0.5f + x;
				z = z2 - edge;
				break;
			case 1:
				direction.x = -1.0f;
				direction.z = 0.0f;
				x = edge + x;
				z = (z2 - z) * 0.5f + z;
				break;
			case 2:
				direction.x = 0.0f;
				direction.z = -1.0f;
				x = (x2 - x) * 0.5f + x;
				z = edge + z;
				break;
			case 3:
				direction.x = 1.0f;
				direction.z = 0.0f;
				x = x2 - edge;
				z = (z2 - z) * 0.5f + z;
				break;
		}
		float reach = kCraneReach_005CD710[type];
		cS3DBox3_005CD710 lot(strips[4].min, strips[6].max);
		if (direction.x != 0.0f)
		{
			float toMax = lot.max.z - z;
			float toMin = z - lot.min.z;
			float space = Min_005CD710(toMax, toMin);
			if (space < reach)
			{
				float angle = asin(space / reach);
				if (direction.x < 0.0f)
				{
					craneMinAngle = 3.1415927f - angle;
					craneMaxAngle = angle + 3.1415927f;
				}
				else
				{
					craneMinAngle = 6.2831855f - angle;
					craneMaxAngle = angle + 6.2831855f;
				}
			}
			else if (direction.x < 0.0f)
			{
				craneMinAngle = 1.5707964f;
				craneMaxAngle = 4.712389f;
			}
			else
			{
				craneMinAngle = 4.712389f;
				craneMaxAngle = 7.853982f;
			}
		}
		else
		{
			float toMax = lot.max.x - x;
			float toMin = x - lot.min.x;
			float space = Min_005CD710(toMax, toMin);
			if (space < reach)
			{
				float angle = asin(space / reach);
				if (direction.z < 0.0f)
				{
					craneMinAngle = 1.5707964f - angle;
					craneMaxAngle = angle + 1.5707964f;
				}
				else
				{
					craneMinAngle = 4.712389f - angle;
					craneMaxAngle = angle + 4.712389f;
				}
			}
			else if (direction.z < 0.0f)
			{
				craneMinAngle = 0.0f;
				craneMaxAngle = 3.1415927f;
			}
			else
			{
				craneMinAngle = 3.1415927f;
				craneMaxAngle = 6.2831855f;
			}
		}
		craneType = (char)type;
		CreateCrane_005CD710(x, z, type);
		cS3DBox3_005CD710 used;
		used.min.Set(x - clearance, 0.0f, z - clearance);
		used.max.Set(x + clearance, 1.0f, z + clearance);
		// clip it to the strip; an empty strip gives an inverted box
		if (used.min.x > used.max.x || strip.min.x > strip.max.x)
		{
			used = cS3DBox3_005CD710();
		}
		else
		{
			if (used.min.x < strip.min.x)
				used.min.x = strip.min.x;
			if (used.min.y < strip.min.y)
				used.min.y = strip.min.y;
			if (used.min.z < strip.min.z)
				used.min.z = strip.min.z;
			if (used.max.x > strip.max.x)
				used.max.x = strip.max.x;
			if (used.max.y > strip.max.y)
				used.max.y = strip.max.y;
			if (used.max.z > strip.max.z)
				used.max.z = strip.max.z;
		}
		SubtractBox_005CD710(&strips[side], &used);
		return side;
	}
	return -1;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
