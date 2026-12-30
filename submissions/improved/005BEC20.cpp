#include <string>
#include <vector>
#include "cRZAutoRefCount.h"

// default fill value of an unset vector component
extern float gUnsetComponent_00B22E74;

// codegen-only: the subscripts in the copy constructor, Set and operator+=, and in the left operand of operator-; with members
// throughout cl loads and stores in another order
struct cS3DVector3
{
	float x, y, z;

	cS3DVector3() : x(gUnsetComponent_00B22E74), y(gUnsetComponent_00B22E74), z(gUnsetComponent_00B22E74) {}
	cS3DVector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3(const cS3DVector3 &o) { (*this)[0] = o[0]; (*this)[1] = o[1]; (*this)[2] = o[2]; }
	cS3DVector3 &operator=(const cS3DVector3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3 &operator*=(float factor) { x *= factor; y *= factor; z *= factor; return *this; }
	cS3DVector3 &operator+=(const cS3DVector3 &o) { (*this)[0] += o[0]; (*this)[1] += o[1]; (*this)[2] += o[2]; return *this; }

	float &operator[](int i) { return (&x)[i]; }
	float operator[](int i) const { return (&x)[i]; }
	void Set(float ax, float ay, float az) { (*this)[0] = ax; (*this)[1] = ay; (*this)[2] = az; }
};
inline cS3DVector3 operator+(const cS3DVector3 &a, const cS3DVector3 &b) { return cS3DVector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline cS3DVector3 operator-(const cS3DVector3 &a, const cS3DVector3 &b) { return cS3DVector3(a[0] - b.x, a[1] - b.y, a[2] - b.z); }
inline cS3DVector3 operator*(const cS3DVector3 &v, float factor) { return cS3DVector3(v.x * factor, v.y * factor, v.z * factor); }
inline float Dot(const cS3DVector3 &a, const cS3DVector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

struct cS3DMatrix3
{
	cS3DVector3 rows[3];

	__forceinline cS3DMatrix3() {}
	__forceinline cS3DMatrix3(const cS3DMatrix3 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; }
	cS3DMatrix3 &operator=(const cS3DMatrix3 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; return *this; }
	__forceinline cS3DMatrix3(const cS3DVector3 &row0, const cS3DVector3 &row1, const cS3DVector3 &row2) { rows[0] = row0; rows[1] = row1; rows[2] = row2; }

	// codegen-only: the vector form calls the one with three floats; written out there, cl orders the terms of later sums differently
	void SetColumn(int i, float x, float y, float z) { rows[0][i] = x; rows[1][i] = y; rows[2][i] = z; }
	void SetColumn(int i, const cS3DVector3 &v) { SetColumn(i, v.x, v.y, v.z); }
	void SetIdentity()
	{
		SetColumn(0, cS3DVector3(1.0f, 0.0f, 0.0f));
		SetColumn(1, cS3DVector3(0.0f, 1.0f, 0.0f));
		SetColumn(2, cS3DVector3(0.0f, 0.0f, 1.0f));
	}
};
inline cS3DVector3 operator*(const cS3DMatrix3 &a, const cS3DVector3 &v)
{
	return cS3DVector3(Dot(a.rows[0], v),
		Dot(a.rows[1], v),
		Dot(a.rows[2], v));
}

// codegen-only: the parentheses round each sum, known only from the bytes
__forceinline cS3DMatrix3 operator*(const cS3DMatrix3 &a, const cS3DMatrix3 &b)
{
	return cS3DMatrix3(
		cS3DVector3((a.rows[0].x * b.rows[0][0] + a.rows[0].y * b.rows[1][0] + a.rows[0].z * b.rows[2][0]),
			(a.rows[0].x * b.rows[0][1] + a.rows[0].y * b.rows[1][1] + a.rows[0].z * b.rows[2][1]),
			(a.rows[0].x * b.rows[0][2] + a.rows[0].y * b.rows[1][2] + a.rows[0].z * b.rows[2][2])),
		cS3DVector3((a.rows[1].x * b.rows[0][0] + a.rows[1].y * b.rows[1][0] + a.rows[1].z * b.rows[2][0]),
			(a.rows[1].x * b.rows[0][1] + a.rows[1].y * b.rows[1][1] + a.rows[1].z * b.rows[2][1]),
			(a.rows[1].x * b.rows[0][2] + a.rows[1].y * b.rows[1][2] + a.rows[1].z * b.rows[2][2])),
		cS3DVector3((a.rows[2].x * b.rows[0][0] + a.rows[2].y * b.rows[1][0] + a.rows[2].z * b.rows[2][0]),
			(a.rows[2].x * b.rows[0][1] + a.rows[2].y * b.rows[1][1] + a.rows[2].z * b.rows[2][1]),
			(a.rows[2].x * b.rows[0][2] + a.rows[2].y * b.rows[1][2] + a.rows[2].z * b.rows[2][2])));
}

struct cS3DTransform
{
	enum { kTranslated = 1, kScaled = 2, kRotated = 4 };

	unsigned char changeCount;
	unsigned char flags; // 0 while it is the identity
	cS3DMatrix3 rotation; // +0x04
	cS3DVector3 position; // +0x28
	float scale; // +0x34

	// codegen-only: the position goes through Set here, known only from the bytes; with position = o.position cl orders the x87 operands differently
	__forceinline cS3DTransform(const cS3DTransform &o)
	{
		changeCount = 0;
		rotation = o.rotation;
		position.Set(o.position.x, o.position.y, o.position.z);
		scale = o.scale;
		flags = o.flags;
	}
	__forceinline cS3DTransform &operator=(const cS3DTransform &o)
	{
		++changeCount;
		rotation = o.rotation;
		position = o.position;
		scale = o.scale;
		flags = o.flags;
		return *this;
	}
	__forceinline cS3DTransform(const cS3DMatrix3 &newRotation, const cS3DVector3 &newPosition)
		: changeCount(0), flags(kTranslated | kRotated), rotation(newRotation), position(newPosition), scale(1.0f) {}
	cS3DVector3 GetPosition() const { return position; }
	void ResetRotation()
	{
		if (flags & kRotated)
		{
			rotation.SetIdentity();
			flags &= ~kRotated;
			++changeCount;
		}
	}
	void Reset()
	{
		if (flags)
		{
			rotation.SetIdentity();
			scale = 1.0f;
			position = cS3DVector3(0.0f, 0.0f, 0.0f);
			flags = 0;
			++changeCount;
		}
	}
	__forceinline void Transform(cS3DVector3 &v) const { v = rotation * v; v *= scale; v += position; }
	__forceinline cS3DVector3 TransformPoint(const cS3DVector3 &point) const { return rotation * point * scale + position; }
	// the other transform is applied first
	__forceinline void Multiply(const cS3DTransform &o)
	{
		if (o.flags)
		{
			if (flags)
			{
				position = TransformPoint(o.position);
				rotation = rotation * o.rotation;
				scale *= o.scale;
				flags |= o.flags;
				++changeCount;
			}
			else
				*this = o;
		}
	}
};

__forceinline cS3DTransform operator*(const cS3DTransform &a, const cS3DTransform &b)
{
	cS3DTransform result(a);
	result.Multiply(b);
	return result;
}

struct cIEffect
{
	virtual void vfn_0x00() = 0;
};
struct cISC4EffectInstance // vtable 0x00A9EBE4
{
	virtual void Start();
	virtual void Stop();
	virtual bool IsStarted();
	virtual void SetTransforms(const cS3DTransform &local, const cS3DTransform &parent);
	virtual void ApplyEffect();
	virtual void SetFloatParams();
	virtual void SetVoidParams();
	virtual unsigned int AddRef();
	virtual unsigned int Release();
};
struct cEffectPart
{
	cS3DTransform transform;
	cRZAutoRefCount<cISC4EffectInstance> effect; // +0x38
	int field_0x3c;
	int field_0x40;
};
class SC4ViewUtilities // the view at 0x00B43DD8, class as in the matched 0046C8B0
{
public:
	void GetZoomAndRotation(int &zoom, int &rotation); // 0x007F66A0
};
extern SC4ViewUtilities *DAT_00b43dd8;

// Effect object with four transforms (vtables 0x00AA1170, 0x00AA1148), laid out as in its constructor 0x005C0150.
class cTransformedEffect : public cIEffect, public cISC4EffectInstance
{
public:
	virtual void vfn_0x00();
	virtual void SetTransforms(const cS3DTransform &local, const cS3DTransform &parent);

	// codegen-only: the named results; with plain returns cl orders the terms of the x87 sums differently
	bool FacesView() const { bool result = (flags & 1) != 0; return result; }
	bool AppliesParent() const { bool result = ((flags >> 3) & 1) != 0; return result; }
	bool IgnoresRotation() const { bool result = ((flags >> 6) & 1) != 0; return result; }

	int refCount; // +0x08
	std::string name; // +0x0c
	int field_0x18;
	int field_0x1c;
	int field_0x20;
	bool field_0x24;
	bool field_0x25;
	unsigned int flags; // +0x28
	int field_0x2c;
	int field_0x30;
	cS3DTransform parentTransform; // +0x34
	cS3DTransform localTransform; // +0x6c
	cS3DTransform partParent; // +0xa4
	cS3DTransform partLocal; // +0xdc
	std::vector<cEffectPart> parts; // +0x114
};

// Takes the two transforms, turns the effect towards the view when it asks for that, and passes them on to every part.
#pragma code_seg(".text$005BEC20")
void cTransformedEffect::SetTransforms(const cS3DTransform &local, const cS3DTransform &parent)
{
	localTransform = local;
	parentTransform = parent;
	if (IgnoresRotation())
	{
		localTransform.ResetRotation();
		parentTransform.ResetRotation();
	}
	if (AppliesParent())
	{
		partParent = parentTransform * localTransform;
		partLocal.Reset();
	}
	else
	{
		partParent = parentTransform;
		partLocal = localTransform;
	}
	if (FacesView())
	{
		int zoom, rotation;
		DAT_00b43dd8->GetZoomAndRotation(zoom, rotation);
		int quarterCosine[4] = { 1, 0, -1, 0 };
		// each entry is copied to a slot of its own before its fild
		int cosine = quarterCosine[rotation & 3];
		int minusSine = quarterCosine[(rotation + 1) & 3];
		int sine = quarterCosine[(rotation - 1) & 3];
		cS3DMatrix3 turn;
		turn.rows[0].Set(static_cast<float>(cosine), 0.0f, static_cast<float>(minusSine));
		turn.rows[1].Set(0.0f, 1.0f, 0.0f);
		turn.rows[2].Set(static_cast<float>(sine), 0.0f, static_cast<float>(cosine));
		// the centre is copied first and then moved in place
		// codegen-only: declared first and then assigned
		cS3DVector3 center;
		center = partLocal.GetPosition();
		partParent.Transform(center);
		partParent = cS3DTransform(turn, center - turn * center) * partParent;
	}
	for (std::vector<cEffectPart>::iterator part = parts.begin(); part != parts.end(); ++part)
		part->effect->SetTransforms(partLocal * part->transform, partParent);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 005BEC20
