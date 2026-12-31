// cS3DModelInstanceAnimatedSprite_007FE400::UpdateCorners: places the four corners of the sprite quad for the current view and
// rebuilds the bounding box. Class and context as in 007FEA90 (cS3DModelInstanceAnimatedSprite_007FE400::Draw).
#include "cS3DTransform.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

inline float Max(float a, float b) { return a > b ? a : b; }
inline float Min_007FE400(float a, float b) { return a < b ? a : b; }
struct cS3DBox3_007FE400
{
	cS3DVector3 min, max;
	// an empty box: the minimum is above the maximum
	bool IsEmpty_007FE400() const { return min.x > max.x; }
	void Reset() { min.Set(1.0f, 1.0f, 1.0f); max.Set(0.0f, 0.0f, 0.0f); }
	// codegen-only: __forceinline, tested alone without it: cl calls Add (775 bytes, 0.785), the original expands it
	__forceinline void Add(const cS3DVector3 &point)
	{
		if (!IsEmpty_007FE400())
		{
			max[0] = Max(max[0], point[0]);
			min[0] = Min_007FE400(min[0], point[0]);
			max[1] = Max(max[1], point[1]);
			min[1] = Min_007FE400(min[1], point[1]);
			max[2] = Max(max[2], point[2]);
			min[2] = Min_007FE400(min[2], point[2]);
		}
		else
		{
			max = point;
			min = point;
		}
	}
};
class cS3DCamera_007FE400
{
public:
	const cS3DTransform &GetTransform() const;                                     // 0x007FF0E0
	void GetViewVolume(float *left, float *right, float *bottom, float *top, float *nearPlane, float *farPlane) const;  // 0x007FF340
};
class cSC4CameraControl_007FE400
{
public:
	float GetCustomMagnification() const;                                          // 0x007624E0
};
struct sViewParameters_007FE400
{
	char pad_0x000[0x150];
	float unitsPerPixel;      // +0x150
};
class SC4DrawContext_007FE400
{
public:
	char pad_0x00[0x08];
	uint32_t viewWidth;                // +0x08
	char pad_0x0c[0x24 - 0x0c];
	sViewParameters_007FE400 *viewParameters;   // +0x24
	char pad_0x28[0x3c - 0x28];
	cS3DCamera_007FE400 *camera;                // +0x3c
	cSC4CameraControl_007FE400 *cameraControl;  // +0x40
};
struct sSpriteFrame_007FE400                    // size and origin in pixels
{
	uint32_t texture;
	float width, height;      // +0x04
	float originX, originY;   // +0x0c
};
class cS3DModelInstanceAnimatedSprite_007FE400
{
public:
	void UpdateCorners(SC4DrawContext_007FE400 *context);

	char pad_0x00[0x70];
	cS3DBox3_007FE400 bounds;          // +0x70
	char pad_0x88[0x94 - 0x88];
	sSpriteFrame_007FE400 *frame;      // +0x94
	char pad_0x98[0x13c - 0x98];
	cS3DVector3 corners[4];   // +0x13c
};

#pragma code_seg(".text$007FE400")
void cS3DModelInstanceAnimatedSprite_007FE400::UpdateCorners(SC4DrawContext_007FE400 *context)
{
	cS3DCamera_007FE400 *camera = context->camera;
	float magnification = context->cameraControl->GetCustomMagnification();
	float unitsPerPixel;
	if (context->viewParameters)
		unitsPerPixel = context->viewParameters->unitsPerPixel;
	else
	{
		float left, right, bottom, top, nearPlane, farPlane;
		camera->GetViewVolume(&left, &right, &bottom, &top, &nearPlane, &farPlane);
		unitsPerPixel = (right - left) / context->viewWidth;
	}
	const cS3DMatrix3 &view = camera->GetTransform().rotation;
	cS3DVector3 origin;
	cS3DVector3 direction = view.GetColumn(2);
	float height = frame->height - frame->originY;
	float scale = unitsPerPixel / view.rows[1][1] * magnification;
	if (height < 0.0f)
		origin.Set(0.0f, 0.0f, 0.0f);
	else
	{
		float distance = scale * height;
		distance /= direction.y;
		origin = direction * distance;
	}
	cS3DVector3 across = view.GetColumn(0) * unitsPerPixel;
	bounds.Reset();
	across *= magnification;
	bounds.Add(cS3DVector3(0.0f, 0.0f, 0.0f));
	cS3DVector3 top = origin;
	top.y += scale * frame->originY;
	cS3DVector3 toLeft = across * frame->originX;
	cS3DVector3 toRight = across * (frame->width - frame->originX);
	bounds.Add(corners[0] = top - toLeft);
	bounds.Add(corners[3] = toRight + top);
	cS3DVector3 bottom = origin;
	bottom.y -= scale * height;
	corners[1] = bottom - toLeft;
	corners[2] = toRight + bottom;
	bounds.Add(cS3DVector3(-bounds.max.x, bounds.max.y, -bounds.max.z));
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
