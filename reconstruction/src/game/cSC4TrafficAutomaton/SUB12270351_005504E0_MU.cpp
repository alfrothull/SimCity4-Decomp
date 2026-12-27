// cSC4TrafficAutomaton_005504E0: walks along its path points (member names inferred).
#include <math.h>
#include <vector>
typedef unsigned int uint32_t;

extern float DAT_00b2293c_005504E0;   // default fill value of an unset vector component
extern const float gOne_005504E0;     // 0x00B0A07C

struct cS3DVector3_005504E0
{
	float x, y, z;
	cS3DVector3_005504E0() : x(DAT_00b2293c_005504E0), y(DAT_00b2293c_005504E0), z(DAT_00b2293c_005504E0) {}
	cS3DVector3_005504E0(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_005504E0 &operator=(const cS3DVector3_005504E0 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_005504E0 operator-(const cS3DVector3_005504E0 &o) const { return cS3DVector3_005504E0(x - o.x, y - o.y, z - o.z); }
	cS3DVector3_005504E0 operator*(float f) const { return cS3DVector3_005504E0(x * f, y * f, z * f); }
	cS3DVector3_005504E0 &operator+=(const cS3DVector3_005504E0 &o) { x += o.x; y += o.y; z += o.z; return *this; }
	float Length() const { return (float)sqrt(x * x + y * y + z * z); }
	void Normalize() { float scale = gOne_005504E0 / Length(); x *= scale; y *= scale; z *= scale; }
};

class cSC4TrafficAutomaton_005504E0
{
public:
	virtual void vfn_0x0_005504E0(); virtual void vfn_0x4_005504E0(); virtual void vfn_0x8_005504E0(); virtual void vfn_0xc_005504E0();
	virtual void vfn_0x10_005504E0(); virtual void vfn_0x14_005504E0(); virtual void vfn_0x18_005504E0(); virtual void vfn_0x1c_005504E0();
	virtual void vfn_0x20_005504E0(); virtual void vfn_0x24_005504E0(); virtual void vfn_0x28_005504E0(); virtual void vfn_0x2c_005504E0();
	virtual void vfn_0x30_005504E0(); virtual void vfn_0x34_005504E0(); virtual void vfn_0x38_005504E0(); virtual void vfn_0x3c_005504E0();
	virtual void vfn_0x40_005504E0(); virtual void vfn_0x44_005504E0(); virtual void vfn_0x48_005504E0(); virtual void vfn_0x4c_005504E0();
	virtual void vfn_0x50_005504E0(); virtual void vfn_0x54_005504E0(); virtual void vfn_0x58_005504E0(); virtual void vfn_0x5c_005504E0();
	virtual void vfn_0x60_005504E0(); virtual void vfn_0x64_005504E0(); virtual void vfn_0x68_005504E0(); virtual void vfn_0x6c_005504E0();
	virtual void vfn_0x70_005504E0(); virtual void vfn_0x74_005504E0(); virtual void vfn_0x78_005504E0(); virtual void vfn_0x7c_005504E0();
	virtual void vfn_0x80_005504E0(); virtual void vfn_0x84_005504E0(); virtual void vfn_0x88_005504E0(); virtual void vfn_0x8c_005504E0();
	virtual void vfn_0x90_005504E0(); virtual void vfn_0x94_005504E0(); virtual void vfn_0x98_005504E0(); virtual void vfn_0x9c_005504E0();
	virtual void vfn_0xa0_005504E0(); virtual void vfn_0xa4_005504E0(); virtual void vfn_0xa8_005504E0(); virtual void vfn_0xac_005504E0();
	virtual void vfn_0xb0_005504E0(); virtual void vfn_0xb4_005504E0(); virtual void vfn_0xb8_005504E0(); virtual void vfn_0xbc_005504E0();
	virtual void vfn_0xc0_005504E0(); virtual void vfn_0xc4_005504E0(); virtual void vfn_0xc8_005504E0(); virtual void vfn_0xcc_005504E0();
	virtual void vfn_0xd0_005504E0(); virtual void vfn_0xd4_005504E0(); virtual void vfn_0xd8_005504E0(); virtual void vfn_0xdc_005504E0();
	virtual void vfn_0xe0_005504E0(); virtual void vfn_0xe4_005504E0(); virtual void vfn_0xe8_005504E0(); virtual void vfn_0xec_005504E0();
	virtual void vfn_0xf0_005504E0(); virtual void vfn_0xf4_005504E0(); virtual void vfn_0xf8_005504E0(); virtual void vfn_0xfc_005504E0();
	virtual void vfn_0x100_005504E0(); virtual void vfn_0x104_005504E0(); virtual void vfn_0x108_005504E0(); virtual void vfn_0x10c_005504E0();
	virtual void vfn_0x110_005504E0(); virtual void vfn_0x114_005504E0(); virtual void vfn_0x118_005504E0(); virtual void vfn_0x11c_005504E0();
	virtual void vfn_0x120_005504E0(); virtual void vfn_0x124_005504E0(); virtual void vfn_0x128_005504E0(); virtual void vfn_0x12c_005504E0();
	virtual void vfn_0x130_005504E0(); virtual void vfn_0x134_005504E0(); virtual void vfn_0x138_005504E0(); virtual void vfn_0x13c_005504E0();
	virtual void vfn_0x140_005504E0(); virtual void vfn_0x144_005504E0(); virtual void vfn_0x148_005504E0(); virtual void vfn_0x14c_005504E0();
	virtual void vfn_0x150_005504E0(); virtual void vfn_0x154_005504E0(); virtual void vfn_0x158_005504E0(); virtual void vfn_0x15c_005504E0();
	virtual void vfn_0x160_005504E0(); virtual void vfn_0x164_005504E0(); virtual void vfn_0x168_005504E0(); virtual void vfn_0x16c_005504E0();
	virtual void vfn_0x170_005504E0(); virtual void vfn_0x174_005504E0(); virtual void vfn_0x178_005504E0(); virtual void vfn_0x17c_005504E0();
	virtual void vfn_0x180_005504E0(); virtual void vfn_0x184_005504E0(); virtual void vfn_0x188_005504E0(); virtual void vfn_0x18c_005504E0();
	virtual void vfn_0x190_005504E0(); virtual void vfn_0x194_005504E0(); virtual void vfn_0x198_005504E0(); virtual void vfn_0x19c_005504E0();
	virtual void vfn_0x1a0_005504E0(); virtual void vfn_0x1a4_005504E0(); virtual void vfn_0x1a8_005504E0(); virtual void vfn_0x1ac_005504E0();
	virtual void vfn_0x1b0_005504E0(); virtual void vfn_0x1b4_005504E0(); virtual void vfn_0x1b8_005504E0(); virtual void vfn_0x1bc_005504E0();
	virtual void vfn_0x1c0_005504E0(); virtual void vfn_0x1c4_005504E0(); virtual void vfn_0x1c8_005504E0(); virtual void vfn_0x1cc_005504E0();
	virtual void vfn_0x1d0_005504E0(); virtual void vfn_0x1d4_005504E0(); virtual void vfn_0x1d8_005504E0(); virtual void vfn_0x1dc_005504E0();
	virtual void vfn_0x1e0_005504E0(); virtual void vfn_0x1e4_005504E0(); virtual void vfn_0x1e8_005504E0(); virtual void vfn_0x1ec_005504E0();
	virtual void vfn_0x1f0_005504E0(); virtual void vfn_0x1f4_005504E0(); virtual void vfn_0x1f8_005504E0(); virtual void vfn_0x1fc_005504E0();
	virtual void vfn_0x200_005504E0(); virtual void vfn_0x204_005504E0(); virtual void vfn_0x208_005504E0(); virtual void vfn_0x20c_005504E0();
	virtual void vfn_0x210_005504E0(); virtual void vfn_0x214_005504E0(); virtual void vfn_0x218_005504E0(); virtual void vfn_0x21c_005504E0();
	virtual void vfn_0x220_005504E0(); virtual void vfn_0x224_005504E0(); virtual void vfn_0x228_005504E0(); virtual void vfn_0x22c_005504E0();
	virtual void vfn_0x230_005504E0(); virtual void vfn_0x234_005504E0(); virtual void vfn_0x238_005504E0(); virtual void vfn_0x23c_005504E0();
	virtual void vfn_0x240_005504E0(); virtual void vfn_0x244_005504E0(); virtual void vfn_0x248_005504E0(); virtual void vfn_0x24c_005504E0();
	virtual void vfn_0x250_005504E0(); virtual void vfn_0x254_005504E0(); virtual void vfn_0x258_005504E0(); virtual void vfn_0x25c_005504E0();
	virtual void vfn_0x260_005504E0(); virtual void vfn_0x264_005504E0(); virtual void vfn_0x268_005504E0(); virtual void vfn_0x26c_005504E0();
	virtual void vfn_0x270_005504E0();
	virtual void OffsetPathPoint_005504E0(cS3DVector3_005504E0 *point);   // +0x274
	bool InterpolateAlongPath(float distance, const cS3DVector3_005504E0 &start, cS3DVector3_005504E0 &position, int *index, const std::vector<cS3DVector3_005504E0> *path, float *remaining);
	char pad_0x4[0x1f4];
	const std::vector<cS3DVector3_005504E0> *mpPath;   // +0x1f8
	int mPathIndex;						  // +0x1fc
};

#pragma code_seg(".text$005504E0")
bool cSC4TrafficAutomaton_005504E0::InterpolateAlongPath(float distance, const cS3DVector3_005504E0 &start, cS3DVector3_005504E0 &position, int *index,
	const std::vector<cS3DVector3_005504E0> *path, float *remaining)
{
	bool isMoving = false;
	cS3DVector3_005504E0 target;
	if (remaining)
		*remaining = 0.0f;
	if (!path)
	{
		path = mpPath;
		if (!path)
			return false;
	}
	if (!index)
		index = &mPathIndex;
	uint32_t count = path->size();
	position = start;
	if (*index < 0)
		*index = 0;
	else if ((uint32_t)*index >= count - 1)
	{
		if (remaining)
			*remaining = distance;
		return false;
	}
	uint32_t last = count - 1;
	bool done = false;
	while (!done && (uint32_t)*index < last)
	{
		target = (*path)[*index + 1];
		OffsetPathPoint_005504E0(&target);
		cS3DVector3_005504E0 direction;
		direction = target - position;
		float length = direction.Length();
		if (length > 1e-05f)
			direction.Normalize();
		if (length >= distance)
		{
			isMoving = true;
			position += direction * distance;
			done = true;
		}
		else if ((uint32_t)++*index >= last)
		{
			if (length > 0.0f && distance > 0.0f)
			{
				if (remaining)
					*remaining = distance - length;
				position += direction * distance;
			}
			isMoving = false;
			done = true;
		}
		else
		{
			distance -= length;
			position = target;
		}
	}
	return isMoving;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
