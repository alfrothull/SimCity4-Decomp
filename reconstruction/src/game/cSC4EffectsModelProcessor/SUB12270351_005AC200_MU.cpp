// cSC4EffectsModelProcessor_005AC200::DeformModel
// Writes the animated copy of every vertex buffer: positions moved by the warp waves,
// scrolled texture coordinates and an alpha that depends on the direction of the normal.
#include <vector>

struct cS3DVector3_005AC200
{
	float x, y, z;

	cS3DVector3_005AC200() {}
	cS3DVector3_005AC200(const cS3DVector3_005AC200 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_005AC200 &operator=(const cS3DVector3_005AC200 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};

// two-argument form: the operand order of the three products is that of two arguments, not of this and one argument
inline float Dot_005AC200(const cS3DVector3_005AC200 &a, const cS3DVector3_005AC200 &b)
{
	return a.x * b.x + a.y * b.y + a.z * b.z;
}

struct cS3DVector2_005AC200
{
	float x, y;

	cS3DVector2_005AC200(float ax, float ay) : x(ax), y(ay) {}
	cS3DVector2_005AC200(const cS3DVector2_005AC200 &o) : x(o.x), y(o.y) {}
	cS3DVector2_005AC200 &operator=(const cS3DVector2_005AC200 &o) { x = o.x; y = o.y; return *this; }
	cS3DVector2_005AC200 operator+(const cS3DVector2_005AC200 &o) const { return cS3DVector2_005AC200(x + o.x, y + o.y); }
	cS3DVector2_005AC200 operator*(float factor) const { return cS3DVector2_005AC200(x * factor, y * factor); }
};

struct tWarpWave_005AC200
{
	float frequency;
	cS3DVector3_005AC200 phase;
	cS3DVector3_005AC200 amplitude;
};

struct tSourceVertex_005AC200
{
	cS3DVector3_005AC200 position;
	cS3DVector2_005AC200 uv;
};

struct tWarpedVertex_005AC200
{
	cS3DVector3_005AC200 position;
	unsigned char color[4];                                     // +0x0c, [3] is alpha
	cS3DVector2_005AC200 uv;                                             // +0x10
};

struct tVertexBuffer_005AC200
{
	unsigned int format;
	unsigned short field_0x04;
	unsigned short vertexCount;                                 // +0x06
	void *vertices;                                             // +0x08
};

#define SLOT_005AC200(n) virtual void vfn_0x##n();   // slots without a known role are named after their vtable offset
class cIEffectsModel_005AC200
{
public:
	SLOT_005AC200(00) SLOT_005AC200(04) SLOT_005AC200(08) SLOT_005AC200(0c)
	virtual tVertexBuffer_005AC200 **GetVertexBuffer(unsigned int index);   // +0x10
};

struct tEffectsModelDescription_005AC200
{
	unsigned char pad_0x000[0x108];
	std::vector<tWarpWave_005AC200> warpWaves;                           // +0x108
	float speed;                                                // +0x114
	cS3DVector2_005AC200 uvScroll;                                       // +0x118
	cS3DVector3_005AC200 alphaDirection;                                 // +0x120
	std::vector<float> alphaCurve;                              // +0x12c
};

unsigned int GDPackStandardVertexFormat_005AC200(unsigned int index);                                   // 0x8D01F0
void ApplyWarp_005AC200(float time, const std::vector<tWarpWave_005AC200> &waves, cS3DVector3_005AC200 *position);        // 0x5AC070

inline int FloorToInt_005AC200(float value)
{
	float shifted = value - 0.5f + 12582912.0f;
	int result = *reinterpret_cast<int *>(&shifted) - 0x4B400000;
	if (static_cast<float>(result + 1) == value)
		result = result + 1;
	return result;
}

inline unsigned char UnitToByte_005AC200(float value)
{
	float shifted = value + 49152.0f;
	unsigned int bits = *reinterpret_cast<unsigned int *>(&shifted) - 0x47400000;
	return static_cast<unsigned char>(bits - (bits >> 8));
}

// Value of a curve with evenly spaced points at a position from 0 to 1. The binary reads mDescription again
// after the empty test and works out the curve's address, as for an argument passed by reference.
// codegen-only: __forceinline, plain form tested here: it stays a call (0.352), the original expands it
__forceinline float EvaluateCurve_005AC200(const std::vector<float> &curve, float position)
{
	unsigned int last = curve.size() - 1;
	if (last == 0)
		return curve[0];
	float scaled = position * last;
	unsigned int index = FloorToInt_005AC200(scaled);
	float fraction = scaled - index;
	if (fraction > 0.0f)
		return (curve[index + 1] - curve[index]) * fraction + curve[index];
	return curve[index];
}

class cSC4EffectsModelProcessor_005AC200
{
public:
	void DeformModel(float time);

private:
	// the binary reads the pointer itself (not its address in the vector) before the call that packs the wanted format
	tVertexBuffer_005AC200 *GetSourceBuffer_005AC200(unsigned int index) const { return mSourceBuffers[index]; }
	bool CreateVertexNormals_005AC200();                                 // 0x803370

	unsigned int field_0x00;
	cIEffectsModel_005AC200 *mModel;                                     // +0x04
	unsigned int field_0x08;
	std::vector<tVertexBuffer_005AC200 *> mSourceBuffers;                // +0x0c
	unsigned char pad_0x18[0x24 - 0x18];
	std::vector<std::vector<cS3DVector3_005AC200> > mNormals;            // +0x24
	unsigned char pad_0x30[0x40 - 0x30];
	const tEffectsModelDescription_005AC200 *mDescription;               // +0x40
};

#pragma code_seg(".text$005AC200")
void cSC4EffectsModelProcessor_005AC200::DeformModel(float time)
{
	if (mNormals.empty())
		CreateVertexNormals_005AC200();

	// texture scroll, kept within one block of eight tiles
	cS3DVector2_005AC200 offset = mDescription->uvScroll * (time * mDescription->speed);
	offset.x -= FloorToInt_005AC200(offset.x * 0.125f) * 8;
	offset.y -= FloorToInt_005AC200(offset.y * 0.125f) * 8;

	for (unsigned int i = 0; i < mSourceBuffers.size(); ++i)
	{
		if (GetSourceBuffer_005AC200(i)->format == GDPackStandardVertexFormat_005AC200(2))
		{
			const tSourceVertex_005AC200 *source = static_cast<const tSourceVertex_005AC200 *>(GetSourceBuffer_005AC200(i)->vertices);
			tWarpedVertex_005AC200 *target = static_cast<tWarpedVertex_005AC200 *>((*mModel->GetVertexBuffer(i))->vertices);
			for (int j = 0; j < GetSourceBuffer_005AC200(i)->vertexCount; ++j)
			{
				target[j].position = source[j].position;
				if (!mDescription->warpWaves.empty())
					ApplyWarp_005AC200(time, mDescription->warpWaves, &target[j].position);
				target[j].uv = offset + source[j].uv;
				if (!mDescription->alphaCurve.empty())
				{
					float facing = (Dot_005AC200(mNormals[i][j], mDescription->alphaDirection) + 1.0f) * 0.5;
					target[j].color[3] = UnitToByte_005AC200(EvaluateCurve_005AC200(mDescription->alphaCurve, facing));
				}
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
