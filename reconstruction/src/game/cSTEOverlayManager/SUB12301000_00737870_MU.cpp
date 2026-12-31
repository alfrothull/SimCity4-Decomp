// cSTEOverlayManager::DrawShadowsRough: draws the shadow overlays in "visible" with the mask texture only.
#include <vector>
#include "cISC43DRender.h"
#include "cISC4LightingManager.h"

// Vector, matrix and overlay record as in the integrated 0x00738A10
extern float DAT_00b4b3c8_00737870;                           // start value of the vectors

struct cS3DVector4_00737870
{
	float x, y, z, w;
	cS3DVector4_00737870() : x(DAT_00b4b3c8_00737870), y(DAT_00b4b3c8_00737870), z(DAT_00b4b3c8_00737870), w(DAT_00b4b3c8_00737870) {}
	cS3DVector4_00737870(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
	cS3DVector4_00737870(const cS3DVector4_00737870 &o) { x = o.x; y = o.y; z = o.z; w = o.w; }
	cS3DVector4_00737870 &operator=(const cS3DVector4_00737870 &o) { x = o[0]; y = o[1]; z = o[2]; w = o[3]; return *this; }
	float operator[](int i) const { return (&x)[i]; }
};
struct cS3DMatrix4_00737870
{
	cS3DVector4_00737870 rows[4];
	const cS3DVector4_00737870 &operator[](int i) const { return rows[i]; }
	__forceinline cS3DMatrix4_00737870() {}
	// codegen-only: __forceinline (the plain form is called, not expanded)
	__forceinline cS3DMatrix4_00737870(const cS3DVector4_00737870 &row0, const cS3DVector4_00737870 &row1, const cS3DVector4_00737870 &row2, const cS3DVector4_00737870 &row3)
	{
		rows[0] = row0;
		rows[1] = row1;
		rows[2] = row2;
		rows[3] = row3;
	}
};
// codegen-only: the parentheses round each sum; they change the order in which cl adds the terms
__forceinline cS3DMatrix4_00737870 operator*(const cS3DMatrix4_00737870 &a, const cS3DMatrix4_00737870 &b)
{
	return cS3DMatrix4_00737870(
		cS3DVector4_00737870((a[0][0] * b[0][0] + a[0][1] * b[1][0] + a[0][2] * b[2][0] + a[0][3] * b[3][0]), (a[0][0] * b[0][1] + a[0][1] * b[1][1] + a[0][2] * b[2][1] + a[0][3] * b[3][1]), (a[0][0] * b[0][2] + a[0][1] * b[1][2] + a[0][2] * b[2][2] + a[0][3] * b[3][2]), (a[0][0] * b[0][3] + a[0][1] * b[1][3] + a[0][2] * b[2][3] + a[0][3] * b[3][3])),
		cS3DVector4_00737870((a[1][0] * b[0][0] + a[1][1] * b[1][0] + a[1][2] * b[2][0] + a[1][3] * b[3][0]), (a[1][0] * b[0][1] + a[1][1] * b[1][1] + a[1][2] * b[2][1] + a[1][3] * b[3][1]), (a[1][0] * b[0][2] + a[1][1] * b[1][2] + a[1][2] * b[2][2] + a[1][3] * b[3][2]), (a[1][0] * b[0][3] + a[1][1] * b[1][3] + a[1][2] * b[2][3] + a[1][3] * b[3][3])),
		cS3DVector4_00737870((a[2][0] * b[0][0] + a[2][1] * b[1][0] + a[2][2] * b[2][0] + a[2][3] * b[3][0]), (a[2][0] * b[0][1] + a[2][1] * b[1][1] + a[2][2] * b[2][1] + a[2][3] * b[3][1]), (a[2][0] * b[0][2] + a[2][1] * b[1][2] + a[2][2] * b[2][2] + a[2][3] * b[3][2]), (a[2][0] * b[0][3] + a[2][1] * b[1][3] + a[2][2] * b[2][3] + a[2][3] * b[3][3])),
		cS3DVector4_00737870((a[3][0] * b[0][0] + a[3][1] * b[1][0] + a[3][2] * b[2][0] + a[3][3] * b[3][0]), (a[3][0] * b[0][1] + a[3][1] * b[1][1] + a[3][2] * b[2][1] + a[3][3] * b[3][1]), (a[3][0] * b[0][2] + a[3][1] * b[1][2] + a[3][2] * b[2][2] + a[3][3] * b[3][2]), (a[3][0] * b[0][3] + a[3][1] * b[1][3] + a[3][2] * b[2][3] + a[3][3] * b[3][3])));
}

struct tTextureData_00737870
{
	uint32_t handle;
};
class cOverlayTexture_00737870
{
public:
	tTextureData_00737870 *data;
};
class cIGZGDriver
{
public:
	virtual void vfn_0x00() = 0;
	virtual void vfn_0x04() = 0;
	virtual void vfn_0x08() = 0;
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void vfn_0x38() = 0;
	virtual void vfn_0x3c() = 0;
	virtual void vfn_0x40() = 0;
	virtual void vfn_0x44() = 0;
	virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0;
	virtual void vfn_0x50() = 0;
	virtual void vfn_0x54() = 0;
	virtual void vfn_0x58() = 0;
	virtual void vfn_0x5c() = 0;
	virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0;
	virtual void vfn_0x68() = 0;
	virtual void vfn_0x6c() = 0;
	virtual void vfn_0x70() = 0;
	virtual void vfn_0x74() = 0;
	virtual void vfn_0x78() = 0;
	virtual void vfn_0x7c() = 0;
	virtual void vfn_0x80() = 0;
	virtual void vfn_0x84() = 0;
	virtual void vfn_0x88() = 0;
	virtual void vfn_0x8c() = 0;
	virtual void vfn_0x90() = 0;
	virtual void vfn_0x94() = 0;
	virtual void vfn_0x98() = 0;
	virtual void vfn_0x9c() = 0;
	virtual void vfn_0xa0() = 0;
	virtual void vfn_0xa4() = 0;
	virtual void vfn_0xa8() = 0;
	virtual void vfn_0xac() = 0;
	virtual void Enable(uint32_t state) = 0;               // +0xb0
	virtual void Disable(uint32_t state) = 0;              // +0xb4
	virtual bool IsEnabled(uint32_t state) = 0;            // +0xb8
};

extern cISC43DRender *DAT_00b43dd0_00737870;

struct tRenderState_00737870 { int field_0x00, field_0x04; };
struct tTextureCombiner_00737870
{
	int field_0x00, field_0x04, field_0x08;
};
class SC4DrawContext_00737870
{
public:
	void SetRenderState(const tRenderState_00737870 &state);        // 0x007D4530
	void SetTexColor(const cS3DVector4_00737870 &color);            // 0x007D30B0, texture environment color, four floats
	void EnableAlphaTestFlag(bool on);                     // 0x007D3E90
	void SetAlphaFunc(int function, float reference);      // 0x007D2F50
	void SetTexture(uint32_t handle, int stage);           // 0x007D4070
	void SetTexFiltering(int minFilter, int magFilter, int stage);   // 0x007D4280
	void SetTexWrapModes(int u, int v, int stage);         // 0x007D41E0
	void SetTexCombiner(const tTextureCombiner_00737870 &combiner, int stage);   // 0x007D3030
	void SetDepthOffset(int offset);                       // 0x007D4480
	void SetTexTransform4(const cS3DMatrix4_00737870 &transform, int stage);  // 0x007D4340

	char pad_0x00[0x30];
	cIGZGDriver *driver;                                   // +0x30
};

struct cRZRect { int left, top, right, bottom; };
class cIOverlayResource_00737870;
struct tOverlay_00737870                                      // 0xB4 bytes
{
	int next;
	uint32_t flags;                                  // +0x04
	uint8_t drawMode;                                // +0x08
	short field_0x0a;
	cRZRect cells;                                   // +0x0c
	cS3DMatrix4_00737870 textureTransform;                    // +0x1c
	cS3DMatrix4_00737870 inverseTransform;                    // +0x5c, textureTransform * (scale .5, translation .25)
	float alpha;                                     // +0x9c
	float color[3];                                  // +0xa0
	cOverlayTexture_00737870 *texture;                        // +0xac, counted reference
	cIOverlayResource_00737870 *resource;                     // +0xb0, counted reference
};

// A pool of slots; both list ends are -1 when it is empty.
template <class T> struct tSlotPool_00737870
{
	std::vector<T> slots;
	int firstFree;
	int lastFree;
};

class cSTEOverlayManager_00737870
{
public:
	void DrawRect(SC4DrawContext_00737870 *context, const cRZRect &cells);   // 0x00735720
	void DrawShadowsRough(const cS3DMatrix4_00737870 &viewTransform, SC4DrawContext_00737870 *context, const std::vector<int> &visible);

	char pad_0x00[0x24];
	tRenderState_00737870 *renderStates;                            // +0x24
	char pad_0x28[0x38 - 0x28];
	tTextureCombiner_00737870 textureCombiner;                      // +0x38
	char pad_0x44[0x98 - 0x44];
	tSlotPool_00737870<tOverlay_00737870> overlays;                          // +0x98
	char pad_0xac[0xd4 - 0xac];
	cOverlayTexture_00737870 *maskTexture;                          // +0xd4
	int drawnDecalCount;                                   // +0xd8
	int drawnShadowCount;                                  // +0xdc
};

#pragma code_seg(".text$00737870")
void cSTEOverlayManager_00737870::DrawShadowsRough(const cS3DMatrix4_00737870 &viewTransform, SC4DrawContext_00737870 *context, const std::vector<int> &visible)
{
	if (visible.empty())
		return;
	context->SetRenderState(renderStates[4]);
	bool wasEnabled = context->driver->IsEnabled(7);
	context->driver->Enable(7);
	cS3DVector4_00737870 color;
	float &strength = color.w;
	float referenceFactor;
	DAT_00b43dd0_00737870->GetLightingManager()->GetShadowParams(strength, referenceFactor, reinterpret_cast<cS3DVector3 &>(color));   // 0x007D6B70 writes three floats
	context->SetTexColor(color);
	if (referenceFactor > 0.0)
	{
		context->EnableAlphaTestFlag(true);
		context->SetAlphaFunc(6, strength * referenceFactor);
	}
	else
	{
		context->EnableAlphaTestFlag(false);
	}
	context->SetTexture(maskTexture->data->handle, 0);
	context->SetTexFiltering(1, 1, 0);
	context->SetTexWrapModes(2, 2, 0);
	context->SetTexCombiner(textureCombiner, 0);
	context->SetDepthOffset(3);
	drawnShadowCount = 0;
	for (uint32_t i = 0; i < visible.size(); ++i)
	{
		int index = visible[i];
		if (overlays.slots[index].next == -1)
		{
			const tOverlay_00737870 &overlay = overlays.slots[index];
			if ((overlay.flags & 9) == 9)
			{
				context->SetTexTransform4(viewTransform * overlay.inverseTransform, 0);
				DrawRect(context, overlay.cells);
				++drawnShadowCount;
			}
		}
	}
	if (!wasEnabled)
		context->driver->Disable(7);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
