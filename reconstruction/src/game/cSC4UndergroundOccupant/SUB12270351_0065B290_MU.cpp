#include <vector>
#include "cRZAutoRefCount.h"
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

class cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
struct tVertex_0065B290   // vertex format 10
{
	float x, y, z;
	uint32_t color;
	float u, v;
};
typedef std::vector<tVertex_0065B290> tVertexList_0065B290;
struct tShade_0065B290 { float field_0x00[5]; };
struct cS3DTransform_0065B290 { char pad_0x00[0x38]; };
struct tTexture_0065B290 { int handle; };
struct tTextureHolder_0065B290 { tTexture_0065B290 *texture; };

// the material of one mesh (as in the integrated SetRenderState at 0x007D5310)
struct SC4Material_0065B290
{
	int field_0x00;
	uint16_t flags;             // 0x04
	uint8_t depthFunction;      // 0x06
	uint8_t alphaFunction;      // 0x07
	uint8_t alphaReference;     // 0x08
	uint8_t sourceBlend;        // 0x09
	uint8_t destinationBlend;   // 0x0a
	uint8_t textureCount;       // 0x0b
};
class cISC4ModelMeshes_0065B290 : public cIGZUnknown
{
public:
	virtual uint32_t GetMeshCount();                  // 0x0c
	virtual int GetMesh(uint32_t index);              // 0x10
	virtual void vfn_0x14_0065B290();
	virtual SC4Material_0065B290 *GetMaterial(uint32_t index);     // 0x18
};
class cISC4ModelInstance_0065B290 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0065B290(); virtual void vfn_0x10_0065B290(); virtual void vfn_0x14_0065B290(); virtual void vfn_0x18_0065B290(); virtual void vfn_0x1c_0065B290();
	virtual void vfn_0x20_0065B290(); virtual void vfn_0x24_0065B290(); virtual void vfn_0x28_0065B290(); virtual void vfn_0x2c_0065B290(); virtual void vfn_0x30_0065B290();
	virtual void vfn_0x34_0065B290(); virtual void vfn_0x38_0065B290();
	virtual void GetShade(tShade_0065B290 *shade);   // 0x3c
};
// asks the object for another interface (0x0048FF50, compiles to the same bytes; the original keeps the returned pointer in a
// register over the calls in Draw, so this body was visible there)
template <class T, class U> cRZAutoRefCount<T> QueryObject_0065B290(U *object, uint32_t iid, int /*unused*/)
{
	cRZAutoRefCount<T> result;
	object->QueryInterface(iid, (void **)&result.p);
	return result.p;   // (the returned holder takes its own reference)
}

struct tRenderState_0065B290;
class SC4DrawContext_0065B290
{
public:
	void ResetModelViewTransform();                                    // 0x007D2D20
	void SetRenderState(const tRenderState_0065B290 *state);                    // 0x007D4530
	void SetRenderState(SC4Material_0065B290 *material, const tShade_0065B290 *shade);       // 0x007D5310
	void DrawPrims(int type, int vertexFormat, uint32_t count, const tVertex_0065B290 *vertices);   // 0x007D2990
	void SetTexture(int handle, int stage);                            // 0x007D4070
	void SetTexWrapModes(int u, int v, int stage);                     // 0x007D41E0
	void SetTexFiltering(int minFilter, int magFilter, int stage);     // 0x007D4280
	void SetShade(const tShade_0065B290 &shade);                                // 0x007D3140
	void ResetShade();                                                 // 0x007D3290
	void SetModelTransform(const cS3DTransform_0065B290 *transform);            // 0x007D4B80
	void EnableCullFaceFlag(bool enable);                              // 0x007D2850
	void RenderMesh(int mesh);                                         // 0x007D4A80

	uint32_t field_0x00;
	int pass;   // 0x04
};
class cISC4City_0065B290 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0065B290(); virtual void vfn_0x10_0065B290(); virtual void vfn_0x14_0065B290(); virtual void vfn_0x18_0065B290(); virtual void vfn_0x1c_0065B290();
	virtual void vfn_0x20_0065B290(); virtual void vfn_0x24_0065B290(); virtual void vfn_0x28_0065B290(); virtual void vfn_0x2c_0065B290(); virtual void vfn_0x30_0065B290();
	virtual void vfn_0x34_0065B290(); virtual void vfn_0x38_0065B290(); virtual void vfn_0x3c_0065B290(); virtual void vfn_0x40_0065B290(); virtual void vfn_0x44_0065B290();
	virtual void vfn_0x48_0065B290(); virtual void vfn_0x4c_0065B290(); virtual void vfn_0x50_0065B290(); virtual void vfn_0x54_0065B290(); virtual void vfn_0x58_0065B290();
	virtual void vfn_0x5c_0065B290(); virtual void vfn_0x60_0065B290(); virtual void vfn_0x64_0065B290(); virtual void vfn_0x68_0065B290(); virtual void vfn_0x6c_0065B290();
	virtual void vfn_0x70_0065B290(); virtual void vfn_0x74_0065B290(); virtual void vfn_0x78_0065B290(); virtual void vfn_0x7c_0065B290(); virtual void vfn_0x80_0065B290();
	virtual void vfn_0x84_0065B290(); virtual void vfn_0x88_0065B290(); virtual void vfn_0x8c_0065B290(); virtual void vfn_0x90_0065B290(); virtual void vfn_0x94_0065B290();
	virtual void vfn_0x98_0065B290(); virtual void vfn_0x9c_0065B290(); virtual void vfn_0xa0_0065B290(); virtual void vfn_0xa4_0065B290(); virtual void vfn_0xa8_0065B290();
	virtual void vfn_0xac_0065B290(); virtual void vfn_0xb0_0065B290(); virtual void vfn_0xb4_0065B290(); virtual void vfn_0xb8_0065B290(); virtual void vfn_0xbc_0065B290();
	virtual void vfn_0xc0_0065B290(); virtual void vfn_0xc4_0065B290(); virtual void vfn_0xc8_0065B290(); virtual void vfn_0xcc_0065B290(); virtual void vfn_0xd0_0065B290();
	virtual void vfn_0xd4_0065B290(); virtual void vfn_0xd8_0065B290(); virtual void vfn_0xdc_0065B290(); virtual void vfn_0xe0_0065B290(); virtual void vfn_0xe4_0065B290();
	virtual void vfn_0xe8_0065B290(); virtual void vfn_0xec_0065B290(); virtual void vfn_0xf0_0065B290(); virtual void vfn_0xf4_0065B290(); virtual void vfn_0xf8_0065B290();
	virtual void vfn_0xfc_0065B290(); virtual void vfn_0x100_0065B290(); virtual void vfn_0x104_0065B290(); virtual void vfn_0x108_0065B290(); virtual void vfn_0x10c_0065B290();
	virtual void vfn_0x110_0065B290(); virtual void vfn_0x114_0065B290(); virtual void vfn_0x118_0065B290(); virtual void vfn_0x11c_0065B290(); virtual void vfn_0x120_0065B290();
	virtual void vfn_0x124_0065B290(); virtual void vfn_0x128_0065B290(); virtual void vfn_0x12c_0065B290(); virtual void vfn_0x130_0065B290(); virtual void vfn_0x134_0065B290();
	virtual void vfn_0x138_0065B290(); virtual void vfn_0x13c_0065B290(); virtual void vfn_0x140_0065B290(); virtual void vfn_0x144_0065B290(); virtual void vfn_0x148_0065B290();
	virtual void vfn_0x14c_0065B290(); virtual void vfn_0x150_0065B290(); virtual void vfn_0x154_0065B290(); virtual void vfn_0x158_0065B290(); virtual void vfn_0x15c_0065B290();
	virtual void vfn_0x160_0065B290(); virtual void vfn_0x164_0065B290(); virtual void vfn_0x168_0065B290(); virtual void vfn_0x16c_0065B290(); virtual void vfn_0x170_0065B290();
	virtual void vfn_0x174_0065B290(); virtual void vfn_0x178_0065B290(); virtual void vfn_0x17c_0065B290(); virtual void vfn_0x180_0065B290(); virtual void vfn_0x184_0065B290();
	virtual void vfn_0x188_0065B290();
	virtual bool CellIsInBounds(int cellX, int cellZ);   // 0x18c
};
extern cISC4City_0065B290 *DAT_00b43cec_0065B290;
extern const tRenderState_0065B290 baseState_0065B290_0065B290;      // 0x00B46878
extern const tRenderState_0065B290 networkState_0065B290_0065B290;   // 0x00B46880
extern const tRenderState_0065B290 outlineState_0065B290_0065B290;   // 0x00B46888

class cISC4NetworkOccupant_0065B290 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0065B290(); virtual void vfn_0x10_0065B290(); virtual void vfn_0x14_0065B290(); virtual void vfn_0x18_0065B290(); virtual void vfn_0x1c_0065B290();
	virtual bool HasNetworkFlag_0065B290(uint32_t flags);   // 0x20
	virtual void vfn_0x24_0065B290(); virtual void vfn_0x28_0065B290(); virtual void vfn_0x2c_0065B290(); virtual void vfn_0x30_0065B290(); virtual void vfn_0x34_0065B290();
	virtual void vfn_0x38_0065B290(); virtual void vfn_0x3c_0065B290(); virtual void vfn_0x40_0065B290(); virtual void vfn_0x44_0065B290(); virtual void vfn_0x48_0065B290();
	virtual void vfn_0x4c_0065B290(); virtual void vfn_0x50_0065B290(); virtual void vfn_0x54_0065B290(); virtual void vfn_0x58_0065B290(); virtual void vfn_0x5c_0065B290();
	virtual uint8_t vfn_0x60_0065B290(); virtual bool vfn_0x64_0065B290(); virtual void vfn_0x68_0065B290(); virtual void vfn_0x6c_0065B290(); virtual void vfn_0x70_0065B290();
	virtual void vfn_0x74_0065B290(); virtual void vfn_0x78_0065B290(); virtual void vfn_0x7c_0065B290(); virtual void vfn_0x80_0065B290(); virtual void vfn_0x84_0065B290();
	virtual void vfn_0x88_0065B290(); virtual void vfn_0x8c_0065B290(); virtual void vfn_0x90_0065B290(); virtual void vfn_0x94_0065B290(); virtual void vfn_0x98_0065B290();
	virtual void vfn_0x9c_0065B290(); virtual void vfn_0xa0_0065B290(); virtual void vfn_0xa4_0065B290(); virtual void vfn_0xa8_0065B290(); virtual void vfn_0xac_0065B290();
	virtual void vfn_0xb0_0065B290(); virtual void vfn_0xb4_0065B290(); virtual void vfn_0xb8_0065B290(); virtual void vfn_0xbc_0065B290(); virtual void vfn_0xc0_0065B290();
	virtual void vfn_0xc4_0065B290(); virtual void vfn_0xc8_0065B290(); virtual void vfn_0xcc_0065B290(); virtual void vfn_0xd0_0065B290(); virtual void vfn_0xd4_0065B290();
	virtual void vfn_0xd8_0065B290(); virtual void vfn_0xdc_0065B290(); virtual void vfn_0xe0_0065B290(); virtual void vfn_0xe4_0065B290(); virtual void vfn_0xe8_0065B290();
	virtual void vfn_0xec_0065B290(); virtual void vfn_0xf0_0065B290(); virtual void vfn_0xf4_0065B290(); virtual void vfn_0xf8_0065B290(); virtual void vfn_0xfc_0065B290();
	virtual void vfn_0x100_0065B290(); virtual void vfn_0x104_0065B290(); virtual void vfn_0x108_0065B290(); virtual void vfn_0x10c_0065B290(); virtual void vfn_0x110_0065B290();
	virtual void vfn_0x114_0065B290(); virtual void vfn_0x118_0065B290(); virtual void vfn_0x11c_0065B290(); virtual void vfn_0x120_0065B290(); virtual void vfn_0x124_0065B290();
	virtual void vfn_0x128_0065B290(); virtual void vfn_0x12c_0065B290(); virtual void vfn_0x130_0065B290(); virtual void vfn_0x134_0065B290(); virtual void vfn_0x138_0065B290();
	virtual void vfn_0x13c_0065B290(); virtual void vfn_0x140_0065B290(); virtual void vfn_0x144_0065B290(); virtual void vfn_0x148_0065B290(); virtual void vfn_0x14c_0065B290();
	virtual void vfn_0x150_0065B290(); virtual void vfn_0x154_0065B290(); virtual void vfn_0x158_0065B290(); virtual void vfn_0x15C_0065B290(int rotation, bool value, int reserved);   // 0x15c
	virtual void vfn_0x160_0065B290();
	virtual void vfn_0x164_0065B290(); virtual void vfn_0x168_0065B290(); virtual void vfn_0x16c_0065B290(); virtual void vfn_0x170_0065B290(); virtual void vfn_0x174_0065B290();
	virtual void vfn_0x178_0065B290(); virtual void vfn_0x17c_0065B290(); virtual void vfn_0x180_0065B290(); virtual void vfn_0x184_0065B290(); virtual void vfn_0x188_0065B290();
	virtual void vfn_0x18c_0065B290(); virtual void vfn_0x190_0065B290(); virtual void vfn_0x194_0065B290(); virtual void vfn_0x198_0065B290();
	virtual tShade_0065B290 GetShade();   // 0x19c
	virtual void vfn_0x1A0_0065B290(tTextureHolder_0065B290 **first, tTextureHolder_0065B290 **second);   // 0x1a0

	char pad_0x04[0x5c - 0x04];
};
class cS3DModelInstanceBase_0065B290
{
public:
	virtual int Draw(SC4DrawContext_0065B290 *context, bool outline);
};
// The function is entered with `this` at the virtual base (+0x274, behind its vtordisp field).
class cSC4UndergroundOccupant_0065B290 : public cISC4NetworkOccupant_0065B290, public virtual cS3DModelInstanceBase_0065B290
{
public:
	cSC4UndergroundOccupant_0065B290();
	virtual int Draw(SC4DrawContext_0065B290 *context, bool outline);

	char pad_0x60[0x104 - 0x60];
	uint8_t field_0x104;                    // 0x104
	char pad_0x105[0x178 - 0x105];
	tTextureHolder_0065B290 *segmentTexture;         // 0x178
	uint32_t segmentCount;                  // 0x17c
	tVertexList_0065B290 segments[4];                // 0x180
	tTextureHolder_0065B290 *baseTexture;            // 0x1b0
	tVertexList_0065B290 baseVertices;               // 0x1b4
	tVertexList_0065B290 outlineVertices;            // 0x1c0
	char pad_0x1cc[0x1e4 - 0x1cc];
	tVertexList_0065B290 firstVertices;              // 0x1e4
	tVertexList_0065B290 secondVertices;             // 0x1f0
	cS3DTransform_0065B290 modelTransform;           // 0x1fc
	char pad_0x234[0x23c - 0x234];
	int cellX;                              // 0x23c
	int cellZ;                              // 0x240
	cISC4ModelInstance_0065B290 *model;              // 0x244
	char pad_0x248[0x260 - 0x248];
	bool field_0x260;                       // cleared after drawing
	bool needsGeometry;                     // 0x261
	char pad_0x262[0x270 - 0x262];
};

#pragma code_seg(".text$0065B290")
int cSC4UndergroundOccupant_0065B290::Draw(SC4DrawContext_0065B290 *context, bool outline)
{
	if (needsGeometry && DAT_00b43cec_0065B290->CellIsInBounds(cellX, cellZ))
	{
		vfn_0x15C_0065B290(vfn_0x60_0065B290(), vfn_0x64_0065B290(), 0);
		needsGeometry = false;
	}
	if (outline)
	{
		if (!outlineVertices.empty())
		{
			context->ResetModelViewTransform();
			context->SetRenderState(&outlineState_0065B290_0065B290);
			context->DrawPrims(1, 10, outlineVertices.size(), &outlineVertices[0]);
		}
		return 1;
	}
	if (context->pass == 0)
	{
		if (baseTexture && !baseVertices.empty())
		{
			int texture = baseTexture->texture->handle;
			context->ResetModelViewTransform();
			context->SetRenderState(&baseState_0065B290_0065B290);
			context->SetTexture(texture, 0);
			context->SetTexWrapModes(2, 2, 0);
			context->SetTexFiltering(1, 7, 0);
			context->DrawPrims(6, 10, baseVertices.size(), &baseVertices[0]);
		}
		if (segmentTexture && segmentCount)
		{
			int texture = segmentTexture->texture->handle;
			context->ResetModelViewTransform();
			context->SetRenderState(&baseState_0065B290_0065B290);
			context->SetTexture(texture, 0);
			context->SetTexWrapModes(2, 2, 0);
			context->SetTexFiltering(1, 7, 0);
			for (uint32_t i = 0; i < segmentCount; ++i)
			{
				if (!segments[i].empty())
					context->DrawPrims(6, 10, segments[i].size(), &segments[i][0]);
			}
		}
		return 2;
	}
	if (!HasNetworkFlag_0065B290(0x200000) && context->pass == 1)
	{
		tTextureHolder_0065B290 *firstTexture = 0;
		tTextureHolder_0065B290 *secondTexture = 0;
		vfn_0x1A0_0065B290(&firstTexture, &secondTexture);
		context->SetShade(GetShade());
		if (firstTexture && !firstVertices.empty())
		{
			int texture = firstTexture->texture->handle;
			context->ResetModelViewTransform();
			context->SetRenderState(&networkState_0065B290_0065B290);
			context->SetTexture(texture, 0);
			context->SetTexWrapModes(2, 2, 0);
			context->SetTexFiltering(1, 7, 0);
			context->DrawPrims(1, 10, firstVertices.size(), &firstVertices[0]);
			if (!secondVertices.empty() && secondTexture)
			{
				context->SetTexture(secondTexture->texture->handle, 0);
				context->DrawPrims(1, 10, secondVertices.size(), &secondVertices[0]);
			}
		}
		if (model)
		{
			context->SetModelTransform(&modelTransform);
			tShade_0065B290 shade;
			model->GetShade(&shade);
			cRZAutoRefCount<cISC4ModelMeshes_0065B290> meshes = QueryObject_0065B290<cISC4ModelMeshes_0065B290>(model, 0x26a68448, 0);
			if (meshes)
			{
				uint32_t count = meshes->GetMeshCount();
				for (uint32_t i = 0; i < count; ++i)
				{
					SC4Material_0065B290 *material = meshes->GetMaterial(i);
					int mesh = meshes->GetMesh(i);
					material->flags |= 0x10;
					material->sourceBlend = 4;
					material->destinationBlend = 5;
					context->SetRenderState(material, &shade);
					if (field_0x104 & 0x80)
						context->EnableCullFaceFlag(false);
					context->RenderMesh(mesh);
				}
			}
		}
		context->ResetShade();
	}
	field_0x260 = false;
	return 1;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
