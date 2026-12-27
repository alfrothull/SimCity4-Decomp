// cSC4DisasterInstanceEarthquake_00575DE0: moves the quake along the fault line and deforms the terrain behind it.
#include <vector>
#define SLOT_00575DE0(n) virtual void vfn_##n();
#define SLOT4_00575DE0(n) SLOT_00575DE0(n##0) SLOT_00575DE0(n##4) SLOT_00575DE0(n##8) SLOT_00575DE0(n##c)
class cSC4ResponseCurve_00575DE0
{
public:
	float GetOutputValue(float input);                    // 0x005F4250
private:
	int data[4];
};
extern cSC4ResponseCurve_00575DE0 DAT_00b22b20_00575DE0;
extern cSC4ResponseCurve_00575DE0 DAT_00b22b30_00575DE0;
struct cS3DVector2_00575DE0
{
	cS3DVector2_00575DE0() : x(0), z(0) {}
	float x, z;
};
struct tFaultPoint_00575DE0
{
	bool valid;
	cS3DVector2_00575DE0 position;                                 // +0x4
	// field by field: the binary interleaves these copies with the additions at the end of the loop
	tFaultPoint_00575DE0 &operator=(const tFaultPoint_00575DE0 &other) { valid = other.valid; position.x = other.position.x; position.z = other.position.z; return *this; }
};
struct cCellRect_00575DE0
{
	int left, top, right, bottom;
	cCellRect_00575DE0() : left(0x7fffffff), top(0x7fffffff), right(0x80000000), bottom(0x80000000) {}
	bool IsValid() const { return left <= right && top <= bottom; }
	void SetUnion(const cCellRect_00575DE0 *a, const cCellRect_00575DE0 *b);   // 0x004665C0
};
// Rotation, position and scale of an effect.
class cS3DTransform_00575DE0
{
public:
	cS3DTransform_00575DE0()
	{
		flags = 0;
		changeCount = 0;
		rotation[0] = 1.0f; rotation[3] = 0; rotation[6] = 0;
		rotation[1] = 0; rotation[4] = 1.0f; rotation[7] = 0;
		rotation[2] = 0; rotation[5] = 0; rotation[8] = 1.0f;
		scale = 1.0f;
		x = 0; y = 0; z = 0;
	}
	void SetPosition(float newX, float newY, float newZ)
	{
		x = newX;
		y = newY;
		z = newZ;
		flags |= 1;
		++changeCount;
	}

private:
	unsigned char changeCount, flags;
	float rotation[9];
	float x, y, z;
	float scale;
};
class cISTEEffect_00575DE0
{
public:
	SLOT4_00575DE0(0x0) SLOT4_00575DE0(0x1)
	virtual void SetTransform(const cS3DTransform_00575DE0 &transform);        // +0x20
};
class cISTETerrain_00575DE0
{
public:
	SLOT4_00575DE0(0x0) SLOT4_00575DE0(0x1) SLOT4_00575DE0(0x2) SLOT_00575DE0(0x30)
	virtual float GetAltitude(float x, float z);                      // +0x34
	SLOT_00575DE0(0x38) SLOT_00575DE0(0x3c) SLOT4_00575DE0(0x4) SLOT4_00575DE0(0x5) SLOT4_00575DE0(0x6) SLOT4_00575DE0(0x7)
	SLOT4_00575DE0(0x8) SLOT4_00575DE0(0x9) SLOT4_00575DE0(0xa) SLOT4_00575DE0(0xb) SLOT4_00575DE0(0xc) SLOT4_00575DE0(0xd) SLOT_00575DE0(0xe0)
	virtual void vfn_0xe4(char brush, const cS3DVector2_00575DE0 *position);   // +0xe4
	SLOT_00575DE0(0xe8) SLOT_00575DE0(0xec) SLOT4_00575DE0(0xf) SLOT4_00575DE0(0x10)
	virtual void vfn_0x110(int, int, const cCellRect_00575DE0 *cells, int);    // +0x110
	SLOT_00575DE0(0x114) SLOT_00575DE0(0x118) SLOT_00575DE0(0x11c) SLOT4_00575DE0(0x12) SLOT_00575DE0(0x130) SLOT_00575DE0(0x134)
	virtual void vfn_0x138();                             // +0x138
};
#undef SLOT4
#undef SLOT
// Rounds down (the bias 1.5 * 2^23 leaves the integer in the low mantissa bits).
inline int FloorToInt_00575DE0(float value)
{
	float biased = value - 0.5f + 12582912.0f;
	int result = reinterpret_cast<int &>(biased) - 0x4b400000;
	if (value == static_cast<float>(result + 1))
		result = result + 1;
	return result;
}
// This function and the two bodies in the class below stand right before DoDeformation in the binary, and they were
// visible to it: point2.valid stays in a register across the calls that receive the address of point2.
// Cubic Bezier curve through four control points; 0x00575A30, in its integrated file this is a function of its own.
inline void EvaluateFaultLine_00575DE0(const std::vector<cS3DVector2_00575DE0> &line, float t, cS3DVector2_00575DE0 *position)
{
	float u = 1.0f - t;
	float uu = u * u;
	float tt = t * t;
	float weight0 = uu * u;
	float weight1 = 3.0f * (uu * t);
	float weight2 = 3.0f * (tt * u);
	float weight3 = tt * t;
	position->x = weight3 * line[3].x + weight2 * line[2].x + weight1 * line[1].x + weight0 * line[0].x;
	position->z = weight3 * line[3].z + weight2 * line[2].z + weight1 * line[1].z + weight0 * line[0].z;
}
// TODO(layout): only the members used here are named.
class cSC4DisasterInstanceEarthquake_00575DE0
{
public:
	bool DoDeformation(int elapsed);
	// 0x00575AC0
	bool GetNextPointsOnFaultLine_00575DE0(tFaultPoint_00575DE0 *first, tFaultPoint_00575DE0 *second)
	{
		if (finished1 && finished2)
			return false;
		first->valid = !finished1;
		second->valid = !finished2;
		if (first->valid)
		{
			EvaluateFaultLine_00575DE0(faultLine1, faultDistance, &first->position);
			if (!IsInsideCity_00575DE0(first->position.x, first->position.z))
			{
				first->valid = false;
				finished1 = true;
			}
		}
		if (second->valid)
		{
			EvaluateFaultLine_00575DE0(faultLine2, faultDistance, &second->position);
			if (!IsInsideCity_00575DE0(second->position.x, second->position.z))
			{
				second->valid = false;
				finished2 = true;
			}
		}
		faultDistance += stepLength;
		return true;
	}
	// 0x00575B70 (not byte-verified)
	void PlaceParticleEffect_00575DE0(cISTEEffect_00575DE0 *effect, const cS3DVector2_00575DE0 &position)
	{
		cS3DTransform_00575DE0 transform;
		float x = position.x;
		float z = position.z;
		transform.SetPosition(x, terrain->GetAltitude(x, z), z);
		effect->SetTransform(transform);
	}
	bool IsInsideCity_00575DE0(float x, float z);                                           // 0x005755B0
	char pad_0x00[0x1c];
	cISTETerrain_00575DE0 *terrain;                                // +0x1c
	char pad_0x20[0x48 - 0x20];
	std::vector<cS3DVector2_00575DE0> faultLine1;                  // +0x48
	std::vector<cS3DVector2_00575DE0> faultLine2;                  // +0x54
	bool finished1, finished2;                            // +0x60
	float stepLength;                                     // +0x64
	float faultDistance;                                  // +0x68
	float effectDistance1;                                // +0x6c
	float effectDistance2;                                // +0x70
	tFaultPoint_00575DE0 previous1;                                // +0x74
	tFaultPoint_00575DE0 previous2;                                // +0x80
	float distance;                                       // +0x8c
	float targetDistance;                                 // +0x90
	float scale1, scale2;                                 // +0x94
	struct tDeformation_00575DE0
	{
		cS3DVector2_00575DE0 from, to;
		char pad_0x10[8];
		float width, depth;                               // +0x18
		char pad_0x20[4];
		cCellRect_00575DE0 cells;                                  // +0x24
		char pad_0x34[4];
	} deformation1, deformation2;                         // +0x9c, +0xd4
	cISTEEffect_00575DE0 *effect1;                                      // +0x10c
	cISTEEffect_00575DE0 *effect2;                                      // +0x110
};

#pragma code_seg(".text$00575DE0")
bool cSC4DisasterInstanceEarthquake_00575DE0::DoDeformation(int elapsed)
{
	tFaultPoint_00575DE0 point1, point2;
	cCellRect_00575DE0 cells1, cells2;
	targetDistance += static_cast<unsigned int>(elapsed) * 25.0f;
	int steps = FloorToInt_00575DE0((targetDistance - distance) * 0.125f);
	for (int step = 0; step < steps; ++step)
	{
		if (!GetNextPointsOnFaultLine_00575DE0(&point1, &point2))
			return true;
		deformation1.width = deformation2.width = DAT_00b22b20_00575DE0.GetOutputValue(distance) * scale1;
		deformation1.depth = deformation2.depth = DAT_00b22b30_00575DE0.GetOutputValue(distance) * scale2;
		if (deformation1.width < 0.001f || deformation1.depth < 0.002f)
			return true;
		if (point1.valid)
		{
			deformation1.to.x = point1.position.x;
			deformation1.to.z = point1.position.z;
			if (previous1.valid)
			{
				deformation1.from.x = previous1.position.x;
				deformation1.from.z = previous1.position.z;
			}
			else
				deformation1.from = deformation1.to;
			terrain->vfn_0xe4(0x11, &deformation1.from);
			cells1.SetUnion(&cells1, &deformation1.cells);
			if (effectDistance1 >= 40.0f)
			{
				if (effect1)
					PlaceParticleEffect_00575DE0(effect1, point1.position);
				effectDistance1 = 0.0f;
			}
		}
		if (point2.valid)
		{
			deformation2.to.x = point2.position.x;
			deformation2.to.z = point2.position.z;
			if (previous2.valid)
			{
				deformation2.from.x = previous2.position.x;
				deformation2.from.z = previous2.position.z;
			}
			else
				deformation2.from = deformation2.to;
			terrain->vfn_0xe4(0x12, &deformation2.from);
			cells2.SetUnion(&cells2, &deformation2.cells);
			if (effectDistance2 >= 40.0f)
			{
				if (effect2)
					PlaceParticleEffect_00575DE0(effect2, point2.position);
				effectDistance2 = 0.0f;
			}
		}
		distance += 8.0f;
		effectDistance1 += 8.0f;
		effectDistance2 += 8.0f;
		previous1 = point1;
		previous2 = point2;
	}
	terrain->vfn_0x138();
	if (cells1.IsValid())
		terrain->vfn_0x110(1, 1, &cells1, 3);
	if (cells2.IsValid())
		terrain->vfn_0x110(1, 1, &cells2, 3);
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
