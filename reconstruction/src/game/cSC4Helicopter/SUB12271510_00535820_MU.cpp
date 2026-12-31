//@@block 00535820
// cSC4Helicopter_00535820::GetNewDirection: picks a random point of the city, at least 100 above the ground there, and gives the
// direction from `position` to it.
#include <algorithm>
#include <math.h>
#pragma intrinsic(sqrt)
#include "cRZRandom.h"
#include "cISC4City.h"

extern const float DAT_00b09b34_00535820;   // 1.0f

struct cS3DVector3_00535820
{
	float x, y, z;
	cS3DVector3_00535820(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_00535820(const cS3DVector3_00535820 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_00535820 &operator=(const cS3DVector3_00535820 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	// the constant form returns a value: the binary copies position[1] to its own slot for the maximum
	float operator[](int i) const { return (&x)[i]; }
	float &operator[](int i) { return (&x)[i]; }
	cS3DVector3_00535820 &operator-=(const cS3DVector3_00535820 &o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
	cS3DVector3_00535820 &operator*=(float f) { x *= f; y *= f; z *= f; return *this; }
	// a running sum: the binary squares z, y and x in this order
	float LengthSquared_00535820() const
	{
		float sum = z * z;
		sum += y * y;
		sum += x * x;
		return sum;
	}
	float Length() const { return (float)sqrt(LengthSquared_00535820()); }
	void Normalize()
	{
		float length = Length();
		if (length > 0.0f)
			*this *= DAT_00b09b34_00535820 / length;
	}
};

extern cISC4City *DAT_00b43cec_00535820;
// The binary loads the city once for both calls of a product and again for the next product.
inline cISC4City *GetCity_00535820() { return DAT_00b43cec_00535820; }
extern cRZRandomSuper *DAT_00b21af4_00535820;

class cSC4Helicopter_00535820
{
public:
	float GetAltitude_00535820(const cS3DVector3_00535820 &at);          // 0x004FB0B0
	void GetNewDirection(const cS3DVector3_00535820 &position, cS3DVector3_00535820 &direction);
};

#pragma code_seg(".text$00535820")
void cSC4Helicopter_00535820::GetNewDirection(const cS3DVector3_00535820 &position, cS3DVector3_00535820 &direction)
{
	float width = GetCity_00535820()->CellWidthX() * (float)GetCity_00535820()->CellCountX();
	float depth = GetCity_00535820()->CellWidthZ() * (float)GetCity_00535820()->CellCountZ();
	direction.x = (float)DAT_00b21af4_00535820->RandomDoubleRangeUniform(0.0, width);
	direction.z = (float)DAT_00b21af4_00535820->RandomDoubleRangeUniform(0.0, depth);
	float altitude = GetAltitude_00535820(direction);
	direction[1] = std::max(position[1], altitude + 100.0f);
	direction -= position;
	direction.Normalize();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
