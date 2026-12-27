// cSC4EffectsManager_0058E870: advances the running screen animation and draws it as a full-screen rectangle.
// Class and member names as in 0x005908A0; the camera and driver members are inferred from their use.
#include <vector>

struct cS3DVector3_0058E870
{
	float x, y, z;

	cS3DVector3_0058E870() {}
	cS3DVector3_0058E870(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_0058E870(const cS3DVector3_0058E870 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_0058E870 &operator=(const cS3DVector3_0058E870 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
inline cS3DVector3_0058E870 operator+(const cS3DVector3_0058E870 &a, const cS3DVector3_0058E870 &b) { return cS3DVector3_0058E870(a.x + b.x, a.y + b.y, a.z + b.z); }
inline cS3DVector3_0058E870 operator-(const cS3DVector3_0058E870 &a, const cS3DVector3_0058E870 &b) { return cS3DVector3_0058E870(a.x - b.x, a.y - b.y, a.z - b.z); }
inline cS3DVector3_0058E870 operator*(const cS3DVector3_0058E870 &v, float factor) { return cS3DVector3_0058E870(v.x * factor, v.y * factor, v.z * factor); }
inline cS3DVector3_0058E870 operator*(float factor, const cS3DVector3_0058E870 &v) { return cS3DVector3_0058E870(factor * v.x, factor * v.y, factor * v.z); }
struct cS3DVector2_0058E870
{
	float x, y;
	cS3DVector2_0058E870() {}
	cS3DVector2_0058E870(float ax, float ay) : x(ax), y(ay) {}
	float LengthSquared() const { return x * x + y * y; }
};
struct cS3DVector4_0058E870
{
	float x, y, z, w;
	cS3DVector4_0058E870() {}
	cS3DVector4_0058E870(const cS3DVector3_0058E870 &v, float aw) : x(v.x), y(v.y), z(v.z), w(aw) {}
};
struct cIntRect_0058E870
{
	int left, top, right, bottom;
	cIntRect_0058E870(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
};

inline int FloorToInt_0058E870(float value)
{
	float biased = value - 0.5f + 12582912.0f;
	int result = *(int *)&biased - 0x4b400000;
	if ((float)(result + 1) == value) result = result + 1;
	return result;
}
// codegen-only: __forceinline, expanded in the original; with a plain inline it stays a call (0.348)
__forceinline cS3DVector3_0058E870 Interpolate_0058E870(const cS3DVector3_0058E870 &a, const cS3DVector3_0058E870 &b, float t) { return (1.0f - t) * a + t * b; }
inline float Interpolate_0058E870(const float &a, const float &b, float t) { return (b - a) * t + a; }

// value of an evenly spaced curve at a time between 0 and 1
// codegen-only: __forceinline, expanded twice in the original; with a plain inline it stays a call (0.524)
template <class T> __forceinline T EvaluateCurve_0058E870(const std::vector<T> &values, float time)
{
	unsigned int last = values.size() - 1;
	if (last == 0)
		return values[0];
	float position = last * time;
	unsigned int index = FloorToInt_0058E870(position);
	float fraction = position - index;
	if (fraction > 0.0f)
		return Interpolate_0058E870(values[index], values[index + 1], fraction);
	return values[index];
}

struct cScreenAnimation_0058E870                                         // 0x1c bytes
{
	std::vector<cS3DVector3_0058E870> colors;                            // +0x00
	std::vector<float> alphas;                                  // +0x0c
	float duration;                                             // +0x18
};
struct cS3DMaterialState_0058E870
{
	int low, high;
};
class cS3DCamera_0058E870
{
public:
	cS3DVector3_0058E870 GetTarget() const { return target; }

	char pad_0x000[0x150];
	float viewScale;                                            // +0x150
	char pad_0x154[0x3dc - 0x154];
	cS3DVector3_0058E870 target;                                         // +0x3dc
};
class cIGZRenderTarget_0058E870
{
public:
	virtual void vfn_0x00_0058E870(); virtual void vfn_0x04_0058E870(); virtual void vfn_0x08_0058E870(); virtual void vfn_0x0c_0058E870();
	virtual void vfn_0x10_0058E870(); virtual void vfn_0x14_0058E870(); virtual void vfn_0x18_0058E870(); virtual void vfn_0x1c_0058E870();
	virtual void vfn_0x20_0058E870(); virtual void vfn_0x24_0058E870(); virtual void vfn_0x28_0058E870();
	virtual void GetSize(int &width, int &height);              // +0x2c
	virtual void vfn_0x30_0058E870(); virtual void vfn_0x34_0058E870(); virtual void vfn_0x38_0058E870(); virtual void vfn_0x3c_0058E870();
	virtual void vfn_0x40_0058E870(); virtual void vfn_0x44_0058E870(); virtual void vfn_0x48_0058E870(); virtual void vfn_0x4c_0058E870();
	virtual void vfn_0x50_0058E870(); virtual void vfn_0x54_0058E870(); virtual void vfn_0x58_0058E870(); virtual void vfn_0x5c_0058E870();
	virtual void vfn_0x60_0058E870(); virtual void vfn_0x64_0058E870(); virtual void vfn_0x68_0058E870(); virtual void vfn_0x6c_0058E870();
	virtual void vfn_0x70_0058E870(); virtual void vfn_0x74_0058E870(); virtual void vfn_0x78_0058E870(); virtual void vfn_0x7c_0058E870();
	virtual void vfn_0x80_0058E870(); virtual void vfn_0x84_0058E870(); virtual void vfn_0x88_0058E870(); virtual void vfn_0x8c_0058E870();
	virtual void vfn_0x90_0058E870(); virtual void vfn_0x94_0058E870(); virtual void vfn_0x98_0058E870(); virtual void vfn_0x9c_0058E870();
	virtual void vfn_0xa0_0058E870(); virtual void vfn_0xa4_0058E870(); virtual void vfn_0xa8_0058E870(); virtual void vfn_0xac_0058E870();
	virtual void vfn_0xb0_0058E870(); virtual void vfn_0xb4_0058E870(); virtual void vfn_0xb8_0058E870(); virtual void vfn_0xbc_0058E870();
	virtual void vfn_0xc0_0058E870();
	virtual void FillRect(const cIntRect_0058E870 &rect, const cS3DVector4_0058E870 &color, int unused, int count);   // +0xc4
};
class SC4DrawContext_0058E870
{
public:
	void SetRenderState(const cS3DMaterialState_0058E870 *state);        // 0x007D4530

	char pad_0x00[0x24];
	cS3DCamera_0058E870 *camera;                                         // +0x24
	char pad_0x28[0x34 - 0x28];
	cIGZRenderTarget_0058E870 *target;                                   // +0x34
};
extern const cS3DVector3_0058E870 gWhite_0058E870_0058E870;                       // 0x00B0A270 (1, 1, 1)

class cSC4EffectsManager_0058E870
{
public:
	void DrawScreenAnimation(SC4DrawContext_0058E870 *context, float elapsed);

private:
	char pad_0x000[0xc80];
	int detailLevel;                                            // +0xc80
	char pad_0xc84[0xd28 - 0xc84];
	cScreenAnimation_0058E870 animation;                                 // +0xd28
	float animationTime;                                        // +0xd44
	float animationRate;                                        // +0xd48
	bool animationPositioned;                                   // +0xd4c
	cS3DVector2_0058E870 animationPosition;                              // +0xd50
	float animationRadius;                                      // +0xd58
	cS3DMaterialState_0058E870 blendState;                               // +0xd5c
	cS3DMaterialState_0058E870 subtractState;                            // +0xd64
};

#pragma code_seg(".text$0058E870")
void cSC4EffectsManager_0058E870::DrawScreenAnimation(SC4DrawContext_0058E870 *context, float elapsed)
{
	float time = elapsed * animationRate + animationTime;
	animationTime = time;
	if (time > 1.0f)
	{
		animationRate = 0.0f;
		return;
	}
	cS3DVector3_0058E870 color = EvaluateCurve_0058E870(animation.colors, time);
	float alpha = EvaluateCurve_0058E870(animation.alphas, time);
	if (animationPositioned)
	{
		cS3DVector3_0058E870 center = context->camera->GetTarget();
		cS3DVector2_0058E870 offset(animationPosition.x - center.x, animationPosition.y - center.z);
		float radius = context->camera->viewScale * animationRadius;
		float falloff = 1.0f - offset.LengthSquared() / (radius * radius);
		if (falloff < 0.0f)
			return;
		for (int level = 4; level > detailLevel; --level)
			falloff *= 0.6f;
		alpha *= falloff;
	}
	cIGZRenderTarget_0058E870 *target = context->target;
	int width, height;
	target->GetSize(width, height);
	cIntRect_0058E870 rect(0, 0, width, height);
	cS3DVector4_0058E870 fill;
	if (alpha >= 0.0f)
	{
		fill.x = color.x; fill.y = color.y; fill.z = color.z;
		fill.w = std::min(1.0f, alpha);
		context->SetRenderState(&blendState);
	}
	else
	{
		cS3DVector3_0058E870 difference = (color - gWhite_0058E870_0058E870) * alpha;
		fill.x = difference.x; fill.y = difference.y; fill.z = difference.z;
		fill.w = -alpha;
		context->SetRenderState(&subtractState);
	}
	target->FillRect(rect, fill, 0, 1);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
