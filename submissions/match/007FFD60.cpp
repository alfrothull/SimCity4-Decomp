#include <math.h>
extern float DAT_00b0e354;   // 1.0f

struct cS3DVector3
{
	float x, y, z;

	cS3DVector3(const float &ax, const float &ay, const float &az) : x(ax), y(ay), z(az) {}
	cS3DVector3(const cS3DVector3 &o) { x = o.x; y = o.y; z = o.z; }
	cS3DVector3 &operator=(const cS3DVector3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	inline float Length() const;
	float &operator[](int i) { return (&x)[i]; }
};
inline float Dot(const cS3DVector3 &a, const cS3DVector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float cS3DVector3::Length() const { return sqrtf(Dot(*this, *this)); }
inline cS3DVector3 operator-(const cS3DVector3 &a, const cS3DVector3 &b) { return cS3DVector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline cS3DVector3 operator/(const cS3DVector3 &v, float divisor)
{
	float scale = DAT_00b0e354 / divisor;
	return cS3DVector3(v.x * scale, v.y * scale, v.z * scale);
}
inline cS3DVector3 Cross(const cS3DVector3 &a, const cS3DVector3 &b)
{
	return cS3DVector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline cS3DVector3 Normalized(const cS3DVector3 &v) { return v / v.Length(); }

struct cS3DMatrix3
{
	cS3DVector3 rows[3];
};

struct cS3DTransform
{
	unsigned char changeCount;
	unsigned char flags;    // 1 = moved, 2 = scaled, 4 = rotated
	cS3DMatrix3 rotation;   // +0x04
	cS3DVector3 position;   // +0x28
	float scale;            // +0x34
};

class cS3DCamera
{
public:
	void LookAt(const cS3DVector3 &target, const cS3DVector3 &up);

private:
	void SetColumn(int i, cS3DVector3 v)
	{
		transform.rotation.rows[0][i] = v.x;
		transform.rotation.rows[1][i] = v.y;
		transform.rotation.rows[2][i] = v.z;
	}

	char pad_0x00[0x28];
	cS3DTransform transform;   // +0x28
	char pad_0x60[0x100];
	cS3DVector3 lookAtTarget;    // +0x160
	unsigned int lookAtChange;   // +0x16c, change count of the transform when the target was set
	cS3DVector3 lookAtUp;        // +0x170
};

// turns the camera towards the target; the columns of the rotation are the right, up and backward axes
#pragma code_seg(".text$007FFD60")
void cS3DCamera::LookAt(const cS3DVector3 &target, const cS3DVector3 &up)
{
	cS3DVector3 direction = Normalized(transform.position - target);
	cS3DVector3 right = Normalized(Cross(up, direction));
	cS3DVector3 newUp = Cross(direction, right);
	SetColumn(0, right);
	SetColumn(1, newUp);
	SetColumn(2, direction);
	transform.flags |= 4;
	transform.changeCount++;
	transform.changeCount++;
	lookAtTarget = target;
	lookAtUp = up;
	lookAtChange = transform.changeCount;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
