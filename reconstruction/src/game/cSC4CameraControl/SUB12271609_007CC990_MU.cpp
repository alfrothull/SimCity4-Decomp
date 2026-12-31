// flags:
// cSC4CameraControl_007CC990::cSC4CameraControl_007CC990. Member names from the matched 0x007CC290, 0x007CBE40, 0x007CD330 and 0x007CCC60, others inferred.
// The move speeds halve with each zoom: a loop that cl unrolls (five separate constant stores place two pops elsewhere).
// The loop body is a choice: 100 / (1 << i), a running halved value and a constant table all give these bytes.
#include <string.h>
#include <float.h>
#include <vector>
#pragma intrinsic(memset)
#include "cS3DVector3.h"
#include "cS3DVector2.h"

extern const float DAT_00b4e268_007CC990;                     // fill value of an unset vector component

struct cS3DVector4_007CC990
{
	float x, y, z, w;
	cS3DVector4_007CC990() : x(DAT_00b4e268_007CC990), y(DAT_00b4e268_007CC990), z(DAT_00b4e268_007CC990), w(DAT_00b4e268_007CC990) {}
	cS3DVector4_007CC990(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
};
struct tViewState_007CC990
{
	int zoom, rotation;
	tViewState_007CC990() { memset(this, 0, sizeof(*this)); }
};
class cIGZOStream_007CC990;
class cIGZIStream_007CC990;
class cS3DCamera_007CC990;

class cSC4CameraControl_007CC990
{
public:
	cSC4CameraControl_007CC990();
	// cIGZSerializable
	virtual bool QueryInterface(unsigned int iid, void **result);   // 0x007CB940
	virtual unsigned int AddRef();                   // 0x004BDF00, counts at +0x08
	virtual unsigned int Release();                  // 0x007CB920
	virtual bool Write(cIGZOStream_007CC990 &stream) const;   // 0x007CBB10
	virtual bool Read(cIGZIStream_007CC990 &stream);          // 0x007CBBA0
	virtual unsigned int GetGZCLSID() const;         // 0x007CCBF0
	virtual void vfn_0x18_007CC990(unsigned int flags);       // 0x007CCC20, deleting destructor

	bool field_0x04_007CC990, field_0x05_007CC990;
	unsigned int refCount;                           // +0x08
	cS3DCamera_007CC990 *camera_007CC990;                              // +0x0c
	cS3DVector3 targetPlusOffset_007CC990;                    // +0x10
	cS3DVector3 target;                              // +0x1c
	cS3DVector4_007CC990 field_0x28;
	// the vectors from here to 0xb0 as 0x007CC290 fills them
	cS3DVector3 cameraPosition_007CC990;                      // +0x38
	cS3DVector3 lookAt_007CC990;                              // +0x44
	cS3DVector3 field_0x50_007CC990;
	cS3DVector3 viewDirection_007CC990;                       // +0x5c, negated third row of the view rotation
	cS3DVector3 viewUp_007CC990;                              // +0x68
	cS3DVector3 viewRight_007CC990;                           // +0x74
	cS3DVector4_007CC990 viewPlane_007CC990;                           // +0x80
	cS3DVector2 planePosition_007CC990, planePixels_007CC990;          // +0x90
	cS3DVector2 previousPlanePosition_007CC990, previousPlanePixels_007CC990;   // +0xa0
	cS3DVector2 pixelOffset_007CC990;                         // +0xb0
	float moveSpeeds[5];                             // +0xb8, one for each zoom
	cS3DVector3 field_0xcc_007CC990;
	cS3DVector3 field_0xd8_007CC990;
	float field_0xe4_007CC990, field_0xe8_007CC990, field_0xec_007CC990;
	float magnification_007CC990;                             // +0xf0
	float field_0xf4_007CC990, field_0xf8_007CC990, field_0xfc_007CC990;
	tViewState_007CC990 previousView, view, targetView;       // +0x100
	float yawOffset_007CC990, tilt_007CC990, distance;                 // +0x118
	float nearPlane_007CC990, farPlane_007CC990;                       // +0x124
	int viewWidth_007CC990, viewHeight_007CC990;                       // +0x12c
	float unitsPerPixel_007CC990, pixelsPerUnit_007CC990;              // +0x134
	cS3DVector3 cameraOffset;                        // +0x13c
	bool mbScrollBounds_007CC990;                             // +0x148
	std::vector<cS3DVector2> mScrollBounds;          // +0x14c
	float citySizeX_007CC990, citySizeZ_007CC990;                      // +0x158
};
#pragma code_seg(".text$007CC990")
cSC4CameraControl_007CC990::cSC4CameraControl_007CC990() : field_0x04_007CC990(false), field_0x05_007CC990(false), refCount(0), camera_007CC990(0), targetPlusOffset_007CC990(0, 0, 0), target(0, 0, 0), cameraPosition_007CC990(0, 0, 0), lookAt_007CC990(0, 0, 0), field_0x50_007CC990(0, 0, 0), viewDirection_007CC990(0, 0, 0), viewUp_007CC990(0, 1.0f, 0), viewRight_007CC990(0, 0, 0), viewPlane_007CC990(0, 0, 0, 0), planePosition_007CC990(0, 0), planePixels_007CC990(0, 0), previousPlanePosition_007CC990(0, 0), previousPlanePixels_007CC990(0, 0), pixelOffset_007CC990(0, 0), field_0xcc_007CC990(0, 0, 0), field_0xd8_007CC990(FLT_MAX, FLT_MAX, FLT_MAX), field_0xe4_007CC990(FLT_MAX), field_0xe8_007CC990(FLT_MAX), field_0xec_007CC990(FLT_MAX), magnification_007CC990(1.0f), field_0xf4_007CC990(0), field_0xf8_007CC990(4.0f), field_0xfc_007CC990(5.0f), yawOffset_007CC990(-0.39269909f), tilt_007CC990(0.52359879f), distance(8192.0f), nearPlane_007CC990(0), farPlane_007CC990(0), viewWidth_007CC990(800), viewHeight_007CC990(600), unitsPerPixel_007CC990(1.0f), pixelsPerUnit_007CC990(1.0f), cameraOffset(DAT_00b4e268_007CC990), mbScrollBounds_007CC990(true), citySizeX_007CC990(4096.0f), citySizeZ_007CC990(4096.0f) {
	view.zoom = 0;
	view.rotation = 0;
	previousView = view;
	targetView = view;
	for (int i = 0; i < 5; ++i)
		moveSpeeds[i] = 100.0f / (1 << i);
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
