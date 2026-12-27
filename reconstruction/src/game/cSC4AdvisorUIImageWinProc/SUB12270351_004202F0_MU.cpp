// cSC4AdvisorUIImageWinProc_004202F0::Init: keeps the image window, builds an orthographic camera for its area and stores the
// transposed projection matrix.
#include <math.h>
#pragma intrinsic(sin, cos)

typedef unsigned int uint32_t;
// Virtual slots without a known role are named after their vtable offset.
#define SLOT_004202F0(n) virtual void vfn_0x##n();
#define SLOT4_004202F0(n) SLOT_004202F0(n##0) SLOT_004202F0(n##4) SLOT_004202F0(n##8) SLOT_004202F0(n##c)

struct cRZRect { int left, top, right, bottom; };
struct cS3DVector3_004202F0
{
	float x, y, z;
	cS3DVector3_004202F0(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_004202F0(const cS3DVector3_004202F0 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_004202F0 &operator=(const cS3DVector3_004202F0 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_004202F0 operator-(const cS3DVector3_004202F0 &o) const { return cS3DVector3_004202F0(x - o.x, y - o.y, z - o.z); }
	cS3DVector3_004202F0 operator+(const cS3DVector3_004202F0 &o) const { return cS3DVector3_004202F0(x + o.x, y + o.y, z + o.z); }
	cS3DVector3_004202F0 operator*(float s) const { return cS3DVector3_004202F0(x * s, y * s, z * s); }
};
struct Matrix3_004202F0
{
	float m[3][3];
	cS3DVector3_004202F0 Column(int i) const { return cS3DVector3_004202F0(m[0][i], m[1][i], m[2][i]); }
	void SetColumn(int i, cS3DVector3_004202F0 v) { m[0][i] = v.x; m[1][i] = v.y; m[2][i] = v.z; }
};
struct PlainVector3_004202F0 { float x, y, z; };
struct cS3DTransform_004202F0
{
	unsigned char serial;     // +0x0, change counter
	unsigned char flags;      // +0x1: 1 = moved, 2 = scaled, 4 = rotated
	Matrix3_004202F0 rotation;         // +0x4
	PlainVector3_004202F0 position;    // +0x28
	float scale;              // +0x34
	// codegen-only: forced (tested: as a plain inline function cl calls it)
	__forceinline void RotateY(float angle)
	{
		float c = (float)cos(angle);
		float s = (float)sin(angle);
		cS3DVector3_004202F0 side = rotation.Column(0);
		cS3DVector3_004202F0 front = rotation.Column(2);
		rotation.SetColumn(0, side * c - front * s);
		rotation.SetColumn(2, side * s + front * c);
		flags |= 4;
		serial++;
	}
};
class cS3DCamera_004202F0
{
public:
	SLOT_004202F0(0)
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	cS3DCamera_004202F0();                                       // 0x7FF930
	static void *operator new(unsigned int size);       // 0x5E55E0
	void SetIdentity();                                 // 0x648F00
	bool SetOrtho(float left, float right, float bottom, float top, float zNear, float zFar);   // 0x7FF2E0
	const float (*GetProjectionMatrix())[4];            // 0x7FFEF0
	cS3DTransform_004202F0 *GetTransform();                      // 0x7FF0E0
	char pad_0x04[0x1a4];
};
class cIGZWin;
class cIGZWinMgr
{
public:
	SLOT_004202F0(0) SLOT_004202F0(4) SLOT_004202F0(8)
	virtual cIGZWin *GetMainWindow();                   // +0x0c
};
cIGZWinMgr *RZGetWinMgr();                        // 0x913C46
class cIGZWin
{
public:
	SLOT_004202F0(0)
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	SLOT_004202F0(c) SLOT4_004202F0(1) SLOT4_004202F0(2) SLOT4_004202F0(3) SLOT4_004202F0(4) SLOT4_004202F0(5) SLOT4_004202F0(6) SLOT4_004202F0(7) SLOT4_004202F0(8) SLOT4_004202F0(9) SLOT_004202F0(a0)
	virtual int GetW();                                         // +0xa4
	virtual int GetH();                                         // +0xa8
	SLOT_004202F0(ac) SLOT4_004202F0(b) SLOT_004202F0(c0) SLOT_004202F0(c4)
	virtual const cRZRect &GetAreaAbsolute();                   // +0xc8
};
#include "cRZAutoRefCount.h"
class cSC4AdvisorUIImageWinProc_004202F0
{
public:
	bool Init(cIGZWin *imageWindow);
	char pad_0x00[0xc];
	bool initialized;                                   // +0x0c
	char pad_0x0d[0x1b];
	cRZAutoRefCount<cIGZWin> window;                    // +0x28
	cRZRect area;                                       // +0x2c
	short screenWidth, screenHeight;                    // +0x3c
	cRZAutoRefCount<cS3DCamera_004202F0> camera;                 // +0x40
	int field_0x44;
	float projection[4][4];                             // +0x48
};
#pragma code_seg(".text$004202F0")
bool cSC4AdvisorUIImageWinProc_004202F0::Init(cIGZWin *imageWindow)
{
	if (!initialized)
	{
		initialized = true;
		window = imageWindow;
		area = imageWindow->GetAreaAbsolute();
		cIGZWin *mainWindow = RZGetWinMgr()->GetMainWindow();
		screenWidth = mainWindow->GetW();
		screenHeight = mainWindow->GetH();
		camera = new cS3DCamera_004202F0;
		camera->SetIdentity();
		camera->SetOrtho(0.0f, (float)(area.right - area.left), 0.0f, (float)(area.bottom - area.top), -400.0f, 400.0f);
		float *dest = projection[0];
		const float (*matrix)[4] = camera->GetProjectionMatrix();
		for (int column = 0; column < 4; ++column)
			for (int row = 0; row < 4; ++row)
				*dest++ = matrix[row][column];
		cS3DTransform_004202F0 *transform = camera->GetTransform();
		transform->RotateY(3.14159265358979f);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
