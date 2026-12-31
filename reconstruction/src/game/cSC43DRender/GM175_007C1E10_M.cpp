#include "cS3DVector3.h"

struct G175_A_007C1E10 {
	char pad_0xad[0x10]; int idx; char pad_0x14[0x28 - 0x14]; int w; int h;
	void Conv(cS3DVector3 *v);
};
struct G175_T_007C1E10 {
	char pad_0xad[0x114]; G175_A_007C1E10 *a;
	char pad_0x118[0x268 - 0x118]; float fx[4]; float fy[4];
	void F(float *out);
};
#pragma code_seg(".text$007C1E10")
void G175_T_007C1E10::F(float *out)
{
	cS3DVector3 p0, p1;
	p0.x = 0.0f; p0.y = 0.0f; p0.z = 0.0f;
	p1.x = (float)a->w;
	p1.y = (float)a->h;
	p1.z = 0.0f;
	a->Conv(&p0);
	p0.x = p0.x + fx[a->idx];
	p0.y = -p0.y;
	p0.y = p0.y + fy[a->idx];
	a->Conv(&p1);
	p1.x = p1.x + fx[a->idx];
	p1.y = -p1.y;
	float y3 = p1.y + fy[a->idx];
	out[0] = p0.x;
	out[1] = p0.y;
	out[2] = p1.x;
	out[3] = y3;
}
#pragma code_seg()
