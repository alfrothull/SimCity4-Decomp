template <class T> inline void Swap(T &a, T &b) { T t = a; a = b; b = t; }

struct cS3DVector3_0061B1D0
{
	float x, y, z;
	cS3DVector3_0061B1D0() {}
	cS3DVector3_0061B1D0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_0061B1D0(const cS3DVector3_0061B1D0 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_0061B1D0 &operator=(const cS3DVector3_0061B1D0 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_0061B1D0 operator-() const { return cS3DVector3_0061B1D0(-x, -y, -z); }
	cS3DVector3_0061B1D0 &operator*=(float factor) { x *= factor; y *= factor; z *= factor; return *this; }
	float &operator[](int i) { return (&x)[i]; }
};
struct cS3DMatrix3_0061B1D0
{
	cS3DVector3_0061B1D0 rows[3];
	cS3DMatrix3_0061B1D0(const cS3DMatrix3_0061B1D0 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; }
	void Transpose()
	{
		Swap(rows[0][1], rows[1][0]);
		Swap(rows[0][2], rows[2][0]);
		Swap(rows[1][2], rows[2][1]);
	}
	cS3DVector3_0061B1D0 operator*(const cS3DVector3_0061B1D0 &v) const { return cS3DVector3_0061B1D0(rows[0].x * v.x + rows[0].y * v.y + rows[0].z * v.z,
		                   rows[1].x * v.x + rows[1].y * v.y + rows[1].z * v.z,
		                   rows[2].x * v.x + rows[2].y * v.y + rows[2].z * v.z); }
};
struct cS3DTransform_0061B1D0
{
	enum { kHasPosition = 1, kHasScale = 2, kHasRotation = 4 };
	unsigned char changeCount;
	unsigned char flags;
	cS3DMatrix3_0061B1D0 rotation; // +0x04
	cS3DVector3_0061B1D0 position; // +0x28
	float scale;          // +0x34
	// codegen-only: __forceinline because the plain copy constructor stays a call (plain form tested here), the original expands it here
	__forceinline cS3DTransform_0061B1D0(const cS3DTransform_0061B1D0 &o)
		: rotation(o.rotation), position(o.position), scale(o.scale)
	{
		flags = o.flags; // the binary copies it after the scale
		changeCount = o.changeCount;
	}
};
struct cS3DBox3_0061B1D0 { cS3DVector3_0061B1D0 min, max; };
void TransformBox_0061B1D0(const cS3DTransform_0061B1D0 *transform, cS3DBox3_0061B1D0 *box); // 0x7F8170

#define SLOT4_0061B1D0(n) virtual void vfn_0x##n##0(); virtual void vfn_0x##n##4(); virtual void vfn_0x##n##8(); virtual void vfn_0x##n##c();
class cSC4NetworkOccupantBase_0061B1D0
{
public:
	SLOT4_0061B1D0(0) SLOT4_0061B1D0(1) virtual void vfn_0x20_0061B1D0(); virtual void vfn_0x24_0061B1D0();
	virtual void GetExtents_0061B1D0(cS3DVector3_0061B1D0 *min, cS3DVector3_0061B1D0 *max); // +0x28
	char pad_0x04[0x58];                                         // TODO(layout): the other bases and members
};
class cS3DModelInstanceBase_0061B1D0
{
public:
	virtual void GetBoundingBox(cS3DBox3_0061B1D0 *box);
};
// The function is entered with `this` at the virtual base (+0x178, behind its vtordisp field).
class cSC4NetworkOccupant_0061B1D0 : public cSC4NetworkOccupantBase_0061B1D0, public virtual cS3DModelInstanceBase_0061B1D0
{
public:
	cSC4NetworkOccupant_0061B1D0();
	virtual void GetBoundingBox(cS3DBox3_0061B1D0 *box);

	cS3DTransform_0061B1D0 transform;   // +0x60
	char pad_0x98[0xdc];
};
#pragma code_seg(".text$0061B1D0")
void cSC4NetworkOccupant_0061B1D0::GetBoundingBox(cS3DBox3_0061B1D0 *box)
{
	GetExtents_0061B1D0(&box->min, &box->max);
	cS3DTransform_0061B1D0 toLocal_0061B1D0(transform);
	toLocal_0061B1D0.position = -toLocal_0061B1D0.position;
	if (toLocal_0061B1D0.flags & cS3DTransform_0061B1D0::kHasRotation)
	{
		toLocal_0061B1D0.rotation.Transpose();
		toLocal_0061B1D0.position = toLocal_0061B1D0.rotation * toLocal_0061B1D0.position;
	}
	if (toLocal_0061B1D0.flags & cS3DTransform_0061B1D0::kHasScale)
	{
		toLocal_0061B1D0.scale = 1.0f / toLocal_0061B1D0.scale;
		toLocal_0061B1D0.position *= toLocal_0061B1D0.scale;
	}
	toLocal_0061B1D0.changeCount = 1;
	TransformBox_0061B1D0(&toLocal_0061B1D0, box);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
