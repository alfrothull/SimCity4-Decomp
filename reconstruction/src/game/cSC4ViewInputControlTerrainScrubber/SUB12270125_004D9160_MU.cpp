// cSC4ViewInputControlTerrainScrubber_004D9160::SetCursorEchoPos (004D9160)
#include <numeric>
#include <functional>

// Virtual slots without a known role are named after their vtable offset.
#define SLOT_004D9160(n) virtual void vfn_0x##n();
#define SLOT4_004D9160(n) SLOT_004D9160(n##0) SLOT_004D9160(n##4) SLOT_004D9160(n##8) SLOT_004D9160(n##c)

struct cS3DVector3_004D9160
{
	float x, y, z;
	cS3DVector3_004D9160() {}
	cS3DVector3_004D9160(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_004D9160 &operator=(const cS3DVector3_004D9160 &other) { x = other.x; y = other.y; z = other.z; return *this; }
};
class cSTETransform_004D9160   // rotation, translation and scale with a change counter
{
public:
	enum { kTranslated = 1, kScaled = 2 };
	cSTETransform_004D9160()
	{
		rotation[0][0] = 1.0f; rotation[1][0] = 0.0f; rotation[2][0] = 0.0f;
		rotation[0][1] = 0.0f; rotation[1][1] = 1.0f; rotation[2][1] = 0.0f;
		rotation[0][2] = 0.0f; rotation[1][2] = 0.0f; rotation[2][2] = 1.0f;
		scale = 1.0f;
		translation.x = 0.0f; translation.y = 0.0f; translation.z = 0.0f;
		flags = 0;
		changeCount = 0;
	}
	void SetScale(float newScale)
	{
		scale = newScale;
		if (newScale == 1.0f)
			flags &= ~kScaled;
		else
			flags |= kScaled;
		++changeCount;
	}
	void SetTranslation(const cS3DVector3_004D9160 &newTranslation)
	{
		translation = newTranslation;
		flags |= kTranslated;
		++changeCount;
	}

	char changeCount;
	char flags;
	float rotation[3][3];          // +0x04
	cS3DVector3_004D9160 translation;       // +0x28
	float scale;                   // +0x34
};
class cCursorEcho_004D9160
{
public:
	SLOT_004D9160(00) SLOT_004D9160(04) SLOT_004D9160(08)
	virtual void Show(int);                                   // +0x0c
	virtual void Hide(int);                                   // +0x10
	virtual bool IsVisible();                                 // +0x14
	SLOT_004D9160(18)
	virtual void SetTransform(const cSTETransform_004D9160 &transform);        // +0x1c
	virtual void SetCursorTransform(const cSTETransform_004D9160 &transform);  // +0x20
};
class cBrushScaleSource_004D9160                                       // neutral name, the class is not known
{
public:
	SLOT4_004D9160(0) SLOT4_004D9160(1) SLOT4_004D9160(2) SLOT4_004D9160(3) SLOT4_004D9160(4) SLOT4_004D9160(5) SLOT4_004D9160(6) SLOT4_004D9160(7) SLOT4_004D9160(8) SLOT4_004D9160(9) SLOT4_004D9160(a) SLOT4_004D9160(b)
	SLOT4_004D9160(c) SLOT4_004D9160(d) SLOT4_004D9160(e) SLOT_004D9160(f0)
	virtual float vfn_0xf4(int brush);                         // +0xf4
};
class cSC4CameraControl_004D9160
{
public:
	void GetZoomAndRotation(int &zoom, int &rotation);        // 0x007F66A0
};
extern cSC4CameraControl_004D9160 *gCameraControl_004D9160;                     // 0x00B43DD8

class cSC4ViewInputControlTerrainScrubber_004D9160   // TODO(layout)
{
public:
	SLOT4_004D9160(0) SLOT4_004D9160(1)
	virtual void SetCursor(int cursor);                       // +0x20
	void SetCursorEchoPos(const cS3DVector3_004D9160 &position, bool show);

	char pad_0x04[0x28];
	int brush;                                                // +0x2c
	char pad_0x30[0x2c];
	cBrushScaleSource_004D9160 *scaleSource;                                      // +0x5c
	char pad_0x60[0x30];
	float brushScale;                                         // +0x90
	char pad_0x94[0x54];
	cCursorEcho_004D9160 *brushEcho;                                   // +0xe8
	cCursorEcho_004D9160 *pointerEcho;                                 // +0xec
	cS3DVector3_004D9160 echoPosition;                                 // +0xf0
	int activeCursor;                                         // +0xfc
	int inactiveCursor;                                       // +0x100
};
#pragma code_seg(".text$004D9160")
void cSC4ViewInputControlTerrainScrubber_004D9160::SetCursorEchoPos(const cS3DVector3_004D9160 &position, bool show)
{
	echoPosition = position;
	if (brushEcho)
	{
		cSTETransform_004D9160 transform;
		transform.SetScale(scaleSource->vfn_0xf4(brush) * brushScale);
		transform.SetTranslation(position);
		brushEcho->SetCursorTransform(transform);
		if (show)
		{
			if (!brushEcho->IsVisible())
				brushEcho->Show(0);
		}
		else if (brushEcho->IsVisible())
			brushEcho->Hide(0);
	}
	if (pointerEcho)
	{
		cSTETransform_004D9160 transform;
		int zoom, rotation;
		gCameraControl_004D9160->GetZoomAndRotation(zoom, rotation);
		// STLport's integer power; the build sets _STLP_NO_EXTENSIONS, which hides std::power
		transform.SetScale((float)(3.0 / std::__power(1.7, zoom, std::multiplies<double>())));
		transform.SetTranslation(position);
		pointerEcho->SetTransform(transform);
		if (show)
		{
			if (!pointerEcho->IsVisible())
				pointerEcho->Show(0);
		}
		else if (pointerEcho->IsVisible())
			pointerEcho->Hide(1);
	}
	SetCursor(show ? activeCursor : inactiveCursor);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
