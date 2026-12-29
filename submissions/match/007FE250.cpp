#include <math.h>
extern float DAT_00b0e324;                                // 1.0f

struct cS3DVector3
{
	float x, y, z;

	cS3DVector3(const float &newX, const float &newY, const float &newZ) : x(newX), y(newY), z(newZ) {}
	cS3DVector3(const cS3DVector3 &o) { x = o.x; y = o.y; z = o.z; }
	float Dot(const cS3DVector3 &o) const { return x * o.x + y * o.y + z * o.z; }
	float Length() const { return sqrtf(Dot(*this)); }
	cS3DVector3 Cross(const cS3DVector3 &b) const { return cS3DVector3(y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x); }
};
inline cS3DVector3 operator-(const cS3DVector3 &a, const cS3DVector3 &b) { return cS3DVector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline cS3DVector3 operator*(const cS3DVector3 &v, float scale) { return cS3DVector3(v.x * scale, v.y * scale, v.z * scale); }
inline cS3DVector3 operator/(const cS3DVector3 &v, float divisor)
{
	float scale = DAT_00b0e324 / divisor;
	return v * scale;
}
inline cS3DVector3 Cross(const cS3DVector3 &a, const cS3DVector3 &b) { return a.Cross(b); }
inline cS3DVector3 Normalized(const cS3DVector3 &v) { return v / v.Length(); }

class cS3DCamera
{
public:
	int LookAt(const cS3DVector3 &target, const cS3DVector3 &up);

private:
	void SetColumn(int i, cS3DVector3 v) { rotation[0][i] = v.x; rotation[1][i] = v.y; rotation[2][i] = v.z; }
	void SetAxes(const cS3DVector3 &right, const cS3DVector3 &up, const cS3DVector3 &backward)
	{
		SetColumn(0, right);
		SetColumn(1, up);
		SetColumn(2, backward);
	}
	void MarkChanged(int flags, int count) { changeFlags |= flags; changeCount += count; }

	char pad_0x00[0x38];
	unsigned char changeCount, changeFlags;               // +0x38, flag 4 = rotated
	float rotation[3][3];                                 // +0x3c
	cS3DVector3 position;                                 // +0x60
};

// turns the camera towards the target; the columns are the right, up and backward axes
#pragma code_seg(".text$007FE250")
int cS3DCamera::LookAt(const cS3DVector3 &target, const cS3DVector3 &up)
{
	cS3DVector3 direction = Normalized(position - target);
	cS3DVector3 right = Normalized(Cross(up, direction));
	cS3DVector3 newUp = Cross(direction, right);
	SetAxes(right, newUp, direction);
	MarkChanged(4, 2);
	return 2;                                             // eax holds 2 at the return
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
