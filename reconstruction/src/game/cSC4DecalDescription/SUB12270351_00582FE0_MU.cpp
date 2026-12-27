// cSC4DecalDescription_00582FE0 constructor (class name from the neighbours in this area; members named after their offset).
#include <vector>

// One component of a vector: a float with its own assignment (inferred; the binary copies it through integer registers
// and keeps the by-value copy of the fill value on the stack, which a plain float never does; same in 005A8ED0, 005EE360).
struct cVectorComponent_00582FE0
{
	float value;
	cVectorComponent_00582FE0() {}
	cVectorComponent_00582FE0 &operator=(const cVectorComponent_00582FE0 &other) { value = other.value; return *this; }
};
extern cVectorComponent_00582FE0 DAT_00b22c08_00582FE0;                          // fill value of an unset vector component
struct cS3DVector2_00582FE0
{
	cVectorComponent_00582FE0 component[2];
	cS3DVector2_00582FE0() { Fill(DAT_00b22c08_00582FE0); }
	void Fill(cVectorComponent_00582FE0 value)
	{
		for (int i = 0; i < 2; ++i)
			component[i] = value;
	}
};
struct cS3DVector3_00582FE0
{
	float x, y, z;
	cS3DVector3_00582FE0() {}
	cS3DVector3_00582FE0(const cS3DVector3_00582FE0 &other) : x(other.x), y(other.y), z(other.z) {}
};
extern cS3DVector3_00582FE0 DAT_00b0a214_00582FE0;

struct cSC4DecalDescription_00582FE0
{
	int field_0x00_00582FE0, field_0x04_00582FE0;
	bool field_0x08_00582FE0, field_0x09_00582FE0;
	float field_0x0c_00582FE0;
	std::vector<float> field_0x10_00582FE0, field_0x1c_00582FE0, field_0x28_00582FE0;
	std::vector<cS3DVector3_00582FE0> field_0x34_00582FE0;
	std::vector<float> field_0x40_00582FE0;
	int field_0x4c_00582FE0, field_0x50_00582FE0, field_0x54_00582FE0;
	float field_0x58_00582FE0;
	cS3DVector2_00582FE0 field_0x5c;
	cSC4DecalDescription_00582FE0();
};
#pragma code_seg(".text$00582FE0")
cSC4DecalDescription_00582FE0::cSC4DecalDescription_00582FE0()
	: field_0x00_00582FE0(0), field_0x04_00582FE0(0), field_0x08_00582FE0(false), field_0x09_00582FE0(true), field_0x0c_00582FE0(5.0f), field_0x10_00582FE0(1, 0), field_0x1c_00582FE0(1, 1),
	field_0x28_00582FE0(1, 1), field_0x34_00582FE0(1, DAT_00b0a214_00582FE0), field_0x40_00582FE0(1, 1), field_0x4c_00582FE0(0), field_0x50_00582FE0(0), field_0x54_00582FE0(0), field_0x58_00582FE0(1.0f)
{
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
