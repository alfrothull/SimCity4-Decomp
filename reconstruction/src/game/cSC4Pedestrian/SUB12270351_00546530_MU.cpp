//@@block 00546530
#include <math.h>
#include <vector>
#include "cRZAutoRefCount.h"
#pragma intrinsic(sqrt)

extern const float DAT_00b0a00c_00546530;   // 1.0f
extern float DAT_00b228dc_00546530;         // fill value of an unset vector component

struct cS3DVector3_00546530
{
	float x, y, z;
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }
	cS3DVector3_00546530() : x(DAT_00b228dc_00546530), y(DAT_00b228dc_00546530), z(DAT_00b228dc_00546530) {}
	cS3DVector3_00546530(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_00546530(const cS3DVector3_00546530 &o) : x(o[0]), y(o[1]), z(o[2]) {}
	cS3DVector3_00546530 &operator+=(const cS3DVector3_00546530 &o) { x += o[0]; y += o[1]; z += o[2]; return *this; }
	cS3DVector3_00546530 &operator*=(const float &f) { x *= f; y *= f; z *= f; return *this; }
	cS3DVector3_00546530 &operator/=(float f) { return *this *= DAT_00b0a00c_00546530 / f; }
	float LengthSquared_00546530() const { return x * x + y * y + z * z; }
	float Length() const { return (float)sqrt((double)LengthSquared_00546530()); }
	// codegen-only: __forceinline here and below, cl calls the plain members in this function
	__forceinline void SetLength(float length)
	{
		float square = LengthSquared_00546530();
		if (square > 0.0f)
			*this *= length / (float)sqrt((double)square);
	}
};

class cIGZUnknown
{
public:
	virtual bool QueryInterface(unsigned int iid, void **result);
	virtual unsigned int AddRef();
	virtual unsigned int Release();
};
class cISC4Automaton_00546530 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00546530();
	virtual void vfn_0x10_00546530();
	virtual void vfn_0x14_00546530();
	virtual void vfn_0x18_00546530();
	virtual void GetPosition(cS3DVector3_00546530 &position);   // +0x1c
};
class cAutomatonHolder_00546530 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00546530();
	virtual void vfn_0x10_00546530();
	virtual void vfn_0x14_00546530();
	virtual cIGZUnknown *GetOccupant();                // +0x18
};
struct cGroupMember_00546530
{
	int field_0x00;
	int type;                      // 9: a member that can be followed
	cRZAutoRefCount<cAutomatonHolder_00546530> holder;
};

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
class cISC4TrafficNetwork_00546530
{
public:
	V4 V4 V4 V1 V1
	virtual int *SafeGetTileInfoAtCell_00546530(int cellX, int cellZ);        // +0x38

	// An expanded test: in the binary the failure block follows it directly. With the condition written out in the
	// caller (||, nested or separate ifs) cl moves that block to the end of the function.
	bool HasRiot(int cellX, int cellZ)
	{
		int *cell = SafeGetTileInfoAtCell_00546530(cellX, cellZ);
		return cell && *cell;
	}
};
class cISC4City_00546530
{
public:
	V16 V16 V4 V4
	virtual cISC4TrafficNetwork_00546530 *GetTrafficNetwork();                    // +0xa0
};
extern cISC4City_00546530 *DAT_00b43cec_00546530;

class cRZRandomMT_00546530
{
public:
	double Rand(double low, double high);
};
extern cRZRandomMT_00546530 DAT_00b21d78_00546530;

// A value measured from the time of its last change of key.
struct cTimedState_00546530
{
	float value;
	unsigned int id;
	int field_0x08;
	int field_0x0c;

	float GetCurrent_00546530();            // 0x004FA960
	void Set(unsigned int newId)
	{
		if (id != newId)
		{
			value = GetCurrent_00546530();
			id = newId;
			field_0x08 = 0;
			field_0x0c = 0;
		}
	}
};

class cSC4Pedestrian_00546530
{
public:
	V4 V4 V4 V1
	virtual void Remove(int);                          // +0x34
	V16 V16 V16 V16 V16 V4 V4 V1 V1 V1
	virtual void vfn_0x1a4_00546530();                          // +0x1a4

	bool MoveForwardWithCollision_00546530(const cS3DVector3_00546530 &direction, float dt);   // 0x00545D60
	bool DoRiotFollowerTick(float dt);

	char pad_0x004[0x40 - 4];
	cS3DVector3_00546530 position;                              // +0x40
	char pad_0x04c[0x58 - 0x4c];
	cS3DVector3_00546530 direction;                             // +0x58
	char pad_0x064[0xb0 - 0x64];
	cRZAutoRefCount<cISC4Automaton_00546530> leader;            // +0xb0
	std::vector<cGroupMember_00546530 *> group;                 // +0xb4
	char pad_0x0c0[0x1a0 - 0xc0];
	cTimedState_00546530 animation;                             // +0x1a0
	char pad_0x1b0[0x258 - 0x1b0];
	bool wanders;                                      // +0x258
};

#pragma code_seg(".text$00546530")
bool cSC4Pedestrian_00546530::DoRiotFollowerTick(float dt)
{
	if (!leader)
	{
		for (int i = (int)group.size() - 1; i >= 0; --i)
		{
			cGroupMember_00546530 *member = group[i];
			if (member->type == 9 && member->holder)
			{
				cIGZUnknown *occupant = member->holder->GetOccupant();
				if (occupant)
				{
					occupant->QueryInterface(0xa9b40f05, leader.AsPPVoid());
					break;
				}
			}
		}
		if (!leader)
		{
			vfn_0x1a4_00546530();
			return true;
		}
	}
	// both coordinates are converted before the map is asked for
	int cellX = (int)(position[0] * 0.0625f);
	int cellZ = (int)(position[2] * 0.0625f);
	if (!DAT_00b43cec_00546530->GetTrafficNetwork()->HasRiot(cellX, cellZ))
	{
		Remove(0);
		return false;
	}

	cS3DVector3_00546530 heading = direction;
	if (wanders)
	{
		heading[1] = 0.0f;
		heading[0] = (float)DAT_00b21d78_00546530.Rand(-1.0, 1.0);
		heading[2] = (float)DAT_00b21d78_00546530.Rand(-1.0, 1.0);
	}
	else
	{
		cS3DVector3_00546530 side(-direction[2], 0.0f, direction[0]);
		side.SetLength((float)DAT_00b21d78_00546530.Rand(-0.6, 0.6));
		heading += side;
	}
	cS3DVector3_00546530 toLeader;
	leader->GetPosition(toLeader);
	toLeader[0] -= position[0];
	toLeader[2] -= position[2];
	toLeader[1] = 0.0f;
	if (toLeader.Length() > 10.0f)
	{
		toLeader /= 64.0f;
		heading += toLeader;
	}
	heading /= heading.Length();
	animation.Set(0x3b360b61);
	MoveForwardWithCollision_00546530(heading, dt);
	vfn_0x1a4_00546530();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
