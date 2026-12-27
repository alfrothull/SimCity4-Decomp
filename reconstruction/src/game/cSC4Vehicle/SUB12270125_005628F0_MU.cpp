//@@block 005628F0
#include <string.h>
#include <deque>
#pragma intrinsic(memset)

struct cS3DVector3_005628F0
{
	float x, y, z;
	cS3DVector3_005628F0(const cS3DVector3_005628F0 &o) : x(o.x), y(o.y), z(o.z) {}
};
class cRZRandomMT_005628F0
{
public:
	int RandRange(int low, int high);   // 0x00913A14
};
// Value that moves towards a target over time.
struct cSmoothedValue_005628F0
{
	float start;
	float target;
	int startTime;
	int duration;
	float GetCurrent_005628F0();                 // 0x004FA960
	void SetTarget(float value)
	{
		if (value != target)
		{
			start = GetCurrent_005628F0();
			target = value;
			startTime = 0;
			duration = 0;
		}
	}
};

// Base classes as in the integrated constructor 0x005544D0.
struct cAutomatonInterface0_005628F0 { virtual void f0_005628F0(); };
struct cAutomatonInterface1_005628F0 { virtual void f1(); };
struct cAutomatonInterface2_005628F0 { virtual void f2(); };
struct cPropertyBase0_005628F0 { virtual void f3_005628F0(); int field_0x4[4]; };
struct cPropertyBase1_005628F0 { virtual void f4_005628F0(); int field_0x4; unsigned int type; int field_0xc[3]; };
struct cAutomatonInterface5_005628F0 { virtual void f5_005628F0(); };
struct cSC4TrafficAutomaton_005628F0 : cAutomatonInterface0_005628F0, cAutomatonInterface1_005628F0, cAutomatonInterface2_005628F0, cPropertyBase0_005628F0, cPropertyBase1_005628F0, cAutomatonInterface5_005628F0
{
	cSC4TrafficAutomaton_005628F0(int automatonType, cS3DVector3_005628F0 position);   // 0x005544D0
	virtual void f0_005628F0(); virtual void f1(); virtual void f2(); virtual void f3_005628F0(); virtual void f4_005628F0(); virtual void f5_005628F0();
	char pad_0x3c[0x44];
	float hoursPerStep;                 // +0x80
	char pad_0x84[0x11c];
	cSmoothedValue_005628F0 speed;               // +0x1a0
	char pad_0x1b0[0xa4];
};

struct cPathStep_005628F0 { int first, second; };
class cS3DModelInstance_005628F0;
extern const cS3DVector3_005628F0 gZeroVector_00B09A04_005628F0;
extern cRZRandomMT_005628F0 gRandom_00B21D78_005628F0;
extern int gVehicleTimeLow_00B21BCC, gVehicleTimeHigh_00B21BD0_005628F0;

struct cSC4Vehicle_005628F0 : cSC4TrafficAutomaton_005628F0
{
	int field_0x254_005628F0;
	int field_0x258_005628F0;
	int field_0x25c_005628F0;
	int field_0x260_005628F0;
	cS3DVector3_005628F0 vector_0x264_005628F0;
	cS3DVector3_005628F0 vector_0x270_005628F0;
	std::deque<cPathStep_005628F0> path;         // +0x27c
	cS3DModelInstance_005628F0 *models[2][2];    // +0x2a4, both indices used at 0x0055DD50
	unsigned char currentModel_005628F0;         // +0x2b4

	cSC4Vehicle_005628F0(int automatonType, cS3DVector3_005628F0 position);
	virtual void f0_005628F0(); virtual void f1(); virtual void f2(); virtual void f3_005628F0(); virtual void f4_005628F0(); virtual void f5_005628F0();
};

#pragma code_seg(".text$005628F0")
cSC4Vehicle_005628F0::cSC4Vehicle_005628F0(int automatonType, cS3DVector3_005628F0 position)
	: cSC4TrafficAutomaton_005628F0(automatonType, position), field_0x254_005628F0(0), field_0x258_005628F0(0), field_0x25c_005628F0(0), field_0x260_005628F0(0),
	  vector_0x264_005628F0(gZeroVector_00B09A04_005628F0), vector_0x270_005628F0(gZeroVector_00B09A04_005628F0), currentModel_005628F0(0)
{
	type = 0xC7CC75F1;
	for (int i = 0; i < 2; ++i)
		for (int j = 0; j < 2; ++j)
			models[i][j] = 0;
	hoursPerStep = (float)gRandom_00B21D78_005628F0.RandRange(gVehicleTimeLow_00B21BCC, gVehicleTimeHigh_00B21BD0_005628F0) * 0.00027777781f;
	speed.SetTarget(hoursPerStep);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
