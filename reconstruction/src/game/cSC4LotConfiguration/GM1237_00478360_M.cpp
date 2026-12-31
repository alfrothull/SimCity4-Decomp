#include "cS3DVector2.h"

extern int gDefault_00478360;   // 0x00B21670

struct tBounds_00478360
{
	tBounds_00478360()
	{
		second.Set(0, 0);
		first.Set(0, 0);
	}
	cS3DVector2 first;
	cS3DVector2 second;
};

class cObject_00478360
{
public:
	cObject_00478360();

private:
	int f00;
	int f04, f08, f0c;
	tBounds_00478360 bounds;   // +0x10
	int f20, f24;
	int f28, f2c, f30;
};

#pragma code_seg(".text$00478360")
cObject_00478360::cObject_00478360()
	: f04(gDefault_00478360), f08(gDefault_00478360), f0c(gDefault_00478360)
{
	bounds.second.Set(1.0f, 1.0f);
	f28 = 0;
	f2c = 0;
	f30 = 0;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
