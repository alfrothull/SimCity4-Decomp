#include <math.h>
#include <hash_map>
#include "cRZAutoRefCount.h"
#include "cISTETerrain.h"

struct cS3DVector4_00750CF0
{
	float x;
	float y;
	float z;
	float w;
	cS3DVector4_00750CF0(float newX, float newY, float newZ, float newW) : x(newX), y(newY), z(newZ), w(newW) {}
	cS3DVector4_00750CF0 &operator=(const cS3DVector4_00750CF0 &other)
	{
		x = other.x;
		y = other.y;
		z = other.z;
		w = other.w;
		return *this;
	}
};
// codegen-only: __forceinline; as a plain inline function cl leaves a call to it in the operator!= below
__forceinline bool operator==(const cS3DVector4_00750CF0 &a, const cS3DVector4_00750CF0 &b)
{
	return fabs(a.x - b.x) < 0.0001f && fabs(a.y - b.y) < 0.0001f && fabs(a.z - b.z) < 0.0001f && fabs(a.w - b.w) < 0.0001f;
}
// 0x007507A0; the body is visible so that cl knows that the colour does not escape
inline bool operator!=(const cS3DVector4_00750CF0 &a, const cS3DVector4_00750CF0 &b)
{
	return !(a == b);
}

struct cTextureKey_00750CF0
{
	uint32_t type;
	uint32_t group;
	uint32_t instance;
	cTextureKey_00750CF0() : type(0), group(0), instance(0) {}
	cTextureKey_00750CF0 &operator=(const cTextureKey_00750CF0 &other)
	{
		type = other.type;
		group = other.group;
		instance = other.instance;
		return *this;
	}
	bool operator!=(const cTextureKey_00750CF0 &other) const
	{
		return type != other.type || group != other.group || instance != other.instance;
	}
};

struct cGDCombiner
{
	uint8_t rgbMode;
	uint8_t pad_0x01[11];
};

// one textured cell of the selection
struct cSelectedCell_00750CF0
{
	cTextureKey_00750CF0 mTextureKey;
	uint8_t mRotation;    // +0x0C, quarter turns of the texture
	uint8_t mFlipped;     // +0x0D
	uint8_t mOpacity;     // +0x0E
	uint8_t pad_0x0F;
	cS3DVector4_00750CF0 mColor;   // +0x10
	int mCombineMode;     // +0x20
};

struct cS3DTextureInfo_00750CF0
{
	uint32_t mTexture;
};

class cS3DTexture_00750CF0
{
public:
	void AddRef();
	int Release();

	cS3DTextureInfo_00750CF0 *mInfo;
};

class cIS3DTextureManager_00750CF0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0C();
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual bool GetTexture(const cTextureKey_00750CF0 &key, void **texture);   // +0x18
};

class SC4DrawContext_00750CF0
{
public:
	void ResetModelViewTransform();
	void SetRenderState(const void *state);
	void SetTransparency(float opacity);
	void ResetTransparency();
	void SetTexture(uint32_t texture, int stage);
	void SetTexWrapModes(int u, int v, int stage);
	void SetTexFiltering(int minFilter, int magFilter, int stage);
	void SetTexColor(const cS3DVector4_00750CF0 &color);
	void SetTexCombiner(const cGDCombiner &combiner, int stage);
	void SetVertexBuffer(int format, int count, const void *vertices);
	void DrawPrimsIndexed(int primType, int count, const void *indices);

	uint8_t pad_0x00[0x78];
	bool mTextureStagesEnabled;   // +0x78
};

extern cGDCombiner DAT_00b0d6f0_00750CF0;
extern uint8_t DAT_00b4bdb0_00750CF0[8];   // render state of the first pass
extern uint8_t DAT_00b4bdb8_00750CF0[8];   // render state of the second pass
extern uint8_t DAT_00ab42c0_00750CF0[];    // quad indices, one diagonal
extern uint8_t DAT_00ab42b4_00750CF0[];    // quad indices, the other diagonal

void __cdecl AssignTextureCoordinates_00750CF0(void *quad, const cSelectedCell_00750CF0 &cell);   // 0x007504F0

class cSTESelectedTerrainArea_00750CF0
{
public:
	bool DrawTexturedSelections(SC4DrawContext_00750CF0 *drawContext);
	void DetermineQuadCoordinates(void *quad, unsigned long cellIndex);   // 0x00750960

	uint8_t pad_0x00[0x3C];
	uint8_t mTexturedQuad[0x50];                                 // +0x3C
	std::hash_map<unsigned long, cSelectedCell_00750CF0> mTexturedCells;   // +0x8C
	uint8_t pad_0xA0[0x14];
	cISTETerrain *mTerrain;                 // +0xB4
	uint8_t pad_0xB8[8];
	uint32_t mCellCountX;                   // +0xC0
	cIS3DTextureManager_00750CF0 *mTextureManager;   // +0xC4
};

#pragma code_seg(".text$00750CF0")
bool cSTESelectedTerrainArea_00750CF0::DrawTexturedSelections(SC4DrawContext_00750CF0 *drawContext)
{
	if (!mTexturedCells.empty())
	{
		cS3DVector4_00750CF0 currentColor(-1.0f, -1.0f, -1.0f, -1.0f);
		int currentMode = -1;
		drawContext->ResetModelViewTransform();
		for (int pass = 0; pass < 1; ++pass)
		{
			if (pass == 0)
				drawContext->SetRenderState(DAT_00b4bdb0_00750CF0);
			else
				drawContext->SetRenderState(DAT_00b4bdb8_00750CF0);

			cRZAutoRefCount<cS3DTexture_00750CF0> texture;
			cTextureKey_00750CF0 currentKey;
			for (std::hash_map<unsigned long, cSelectedCell_00750CF0>::iterator it = mTexturedCells.begin(); it != mTexturedCells.end(); ++it)
			{
				const cSelectedCell_00750CF0 &cell = it->second;
				DetermineQuadCoordinates(mTexturedQuad, it->first);
				AssignTextureCoordinates_00750CF0(mTexturedQuad, cell);

				float opacity = cell.mOpacity * 0.003921569f;
				if (pass == 1)
					opacity *= 0.67f;
				drawContext->SetTransparency(opacity);

				bool loaded = true;
				if (currentKey != cell.mTextureKey)
				{
					currentKey = cell.mTextureKey;
					loaded = mTextureManager->GetTexture(cell.mTextureKey, texture.AsPPVoid());
				}
				if (loaded && texture)
				{
					drawContext->SetTexture(texture->mInfo->mTexture, 0);
					drawContext->SetTexWrapModes(2, 2, 0);
					drawContext->SetTexFiltering(1, 1, 0);
					if (drawContext->mTextureStagesEnabled)
					{
						if (currentColor != cell.mColor)
						{
							currentColor = cell.mColor;
							drawContext->SetTexColor(cell.mColor);
						}
						if (currentMode != cell.mCombineMode)
						{
							currentMode = cell.mCombineMode;
							DAT_00b0d6f0_00750CF0.rgbMode = cell.mCombineMode;
							drawContext->SetTexCombiner(DAT_00b0d6f0_00750CF0, 0);
						}
					}

					uint32_t z = it->first / mCellCountX;
					uint32_t x = it->first % mCellCountX;
					drawContext->SetVertexBuffer(2, 4, mTexturedQuad);
					if (mTerrain->IsTriangulationFlipped(x, z))
						drawContext->DrawPrimsIndexed(0, 6, DAT_00ab42c0_00750CF0);
					else
						drawContext->DrawPrimsIndexed(0, 6, DAT_00ab42b4_00750CF0);
				}
			}
		}
		drawContext->ResetTransparency();
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
