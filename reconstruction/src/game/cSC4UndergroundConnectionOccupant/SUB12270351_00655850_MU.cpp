#include <vector>
#include <algorithm>
#include <math.h>
typedef unsigned int uint32_t;
#define VSLOT_(a, b) a##b
#define VSLOT(a, b) VSLOT_(a, b)
#define V1 virtual void VSLOT(vfn_pad_, __COUNTER__)();
#define V2 V1 V1
#define V4 V2 V2
#define V8 V4 V4
#define V16 V8 V8
#define V32 V16 V16
#define V64 V32 V32

struct cS3DVector3_00655850
{
	float x, y, z;
	cS3DVector3_00655850() {}
	cS3DVector3_00655850(float px, float py, float pz) : x(px), y(py), z(pz) {}
};
// the translation column is written from four components: the original reserves 16 bytes for it
struct cS3DVector4_00655850
{
	float x, y, z, w;
	cS3DVector4_00655850(float px, float py, float pz, float pw) : x(px), y(py), z(pz), w(pw) {}
};
struct cS3DMatrix4_00655850
{
	float m[4][4];
	cS3DVector3_00655850 Transform(const cS3DVector3_00655850 &p) const
	{
		return cS3DVector3_00655850(m[0][0] * p.x + (m[0][1] * p.y + m[0][2] * p.z) + m[0][3],
			m[1][0] * p.x + (m[1][1] * p.y + m[1][2] * p.z) + m[1][3],
			m[2][0] * p.x + m[2][1] * p.y + m[2][2] * p.z + m[2][3]);
	}
	void SetColumn(int column, const cS3DVector4_00655850 &t)
	{
		m[0][column] = t.x;
		m[1][column] = t.y;
		m[2][column] = t.z;
		m[3][column] = t.w;
	}
};
struct tColor_00655850 { unsigned char b, g, r, a; };
struct tVertex_00655850
{
	cS3DVector3_00655850 position;
	tColor_00655850 color;
	float u, v;
};
struct cGZPersistResourceKey
{
	uint32_t type, group, instance;
	cGZPersistResourceKey() {}
	cGZPersistResourceKey(uint32_t t, uint32_t g, uint32_t i) : type(t), group(g), instance(i) {}
};
class cS3DTextureBinding_00655850 { public: int Release(); };   // 0x8090E0
class cITextureBindingFactory_00655850
{
public:
	V4 V2
	virtual void GetBinding(const cGZPersistResourceKey &key, cS3DTextureBinding_00655850 **binding);   // +0x18
};
class cIGZFramework
{
public:
	V4 V1
	virtual bool GetSystemService(uint32_t clsid, uint32_t iid, void **service);   // +0x14
};
cIGZFramework *RZGetFramework();                       // 0x8793EC
// holds the texture manager service
struct cTextureBindingFactoryPtr_00655850
{
	cITextureBindingFactory_00655850 *object;
	cTextureBindingFactoryPtr_00655850() : object(0)
	{
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(0x1ac0e11a, 0xfac0e219, reinterpret_cast<void **>(&object));
	}
	~cTextureBindingFactoryPtr_00655850();                             // 0x4495C0
	cITextureBindingFactory_00655850 *operator->() const { return object; }
};
class cSC4UndergroundConnectionOccupant_00655850;
class cIModelInstance_00655850   // TODO(layout): slot names
{
public:
	V2
	virtual void Release();                            // +0x8
	V1
	virtual void SetOwner(cSC4UndergroundConnectionOccupant_00655850 *owner);   // +0x10
};
class cIModelResource_00655850
{
public:
	V2
	virtual void Release();                            // +0x8
	V2
	virtual void CreateInstance(int flags, cIModelInstance_00655850 **instance);   // +0x14
};
class cIGZPersistResourceManager_00655850
{
public:
	V2 V1
	virtual bool GetResource(const cGZPersistResourceKey &key, uint32_t iid, cIModelResource_00655850 **resource, uint32_t unknown, void *context);   // +0xc
};
extern cIGZPersistResourceManager_00655850 *gResourceManager_00655850;   // 0xB46830
class cISC4Occupant_00655850
{
public:
	V8
	virtual void GetPosition(cS3DVector3_00655850 *position);   // +0x20
};
class cSC4UndergroundOccupant_00655850
{
public:
	V64 V32
	virtual void GetQueryData(float *slopeX, float *slopeZ, cS3DVector3_00655850 *position, float *height);   // +0x180
};
bool __cdecl FindBuildingAtCell_00655850(int cellX, int cellZ, cISC4Occupant_00655850 **occupant);   // 0x655750

struct tPieceDescription_00655850
{
	uint32_t texture;                                  // +0x0
	uint32_t alternateTexture;                         // +0x4
	uint32_t mainTexture;                              // +0x8
	uint32_t model;                                    // +0xc
	uint32_t secondModel;                              // +0x10
	tVertex_00655850 *vertices;                                 // +0x14
	uint32_t vertexCount;                              // +0x18
	uint32_t *topVertices;                             // +0x1c
	uint32_t *bottomVertices;                          // +0x20
	uint32_t edgeCount;                                // +0x24, entries of both index arrays
	char pad_0x28;
	bool alternateU;                                   // +0x29
	char pad_0x2a[2];
	float depth;                                       // +0x2c
};
struct cRenderBase_00655850 { virtual void vfn_0x00_00655850(); };
class cISC43DRender_00655850
{
public:
	V16 V8 V4 V2 V1
	virtual void ChangeModel(cRenderBase_00655850 *object, int what);   // +0x7c
};
extern cISC43DRender_00655850 *g3DRender_00655850;                    // 0xB43DD0
class cSC4Occupant_00655850
{
public:
	V32 V8 V2
	virtual void vfn_0xA8_00655850(cS3DVector3_00655850 *low, cS3DVector3_00655850 *high);   // +0xa8
	char pad_0x04[0x2b];
	unsigned char flags;                               // +0x2f
	char pad_0x30[0xc];
};
struct cRenderPart_00655850 : virtual cRenderBase_00655850 {};

class cSC4UndergroundConnectionOccupant_00655850 : public cSC4Occupant_00655850, public cRenderPart_00655850
{
public:
	char pad_0x40[0x24];
	cS3DTextureBinding_00655850 *sideTexture;                   // +0x64
	char pad_0x68[0x34];
	cS3DTextureBinding_00655850 *secondTexture;                 // +0x9c
	char pad_0xa0[0x18];
	cS3DTextureBinding_00655850 *pieceTexture;                  // +0xb8
	std::vector<tVertex_00655850> vertices;                     // +0xbc
	cSC4UndergroundOccupant_00655850 *undergroundOccupant;                             // +0xc8
	cISC4Occupant_00655850 *building;                           // +0xcc
	char pad_0xd0[0x40];
	cS3DMatrix4_00655850 transform;                             // +0x110
	int cellX, cellZ;                                  // +0x150
	cIModelInstance_00655850 *model;                            // +0x158
	cIModelInstance_00655850 *secondModel;                      // +0x15c
	char pad_0x160[0x10];
	float topHeight;                                   // +0x170
	float bottomHeight;                                // +0x174
	char pad_0x178[4];
	bool boundsSet;                                    // +0x17c
	char pad_0x17d[3];
	cS3DVector3_00655850 low, high;                             // +0x180
	char pad_0x198[0x98];
	cS3DVector3_00655850 position;                              // +0x230
	tPieceDescription_00655850 *description;                    // +0x23c

	void CreatePieceModel();
};
#pragma code_seg(".text$00655850")
void cSC4UndergroundConnectionOccupant_00655850::CreatePieceModel()
{
	vertices.clear();
	if (pieceTexture)
		pieceTexture->Release();
	pieceTexture = 0;
	if (model)
		model->Release();
	model = 0;
	if (secondModel)
		secondModel->Release();
	secondModel = 0;

	cGZPersistResourceKey textureKey_00655850(0x7ab50e44, 0x1abe787d, 0);
	textureKey_00655850.instance = description->mainTexture;
	cTextureBindingFactoryPtr_00655850 textures;
	textures->GetBinding(textureKey_00655850, &pieceTexture);

	vertices.clear();
	for (uint32_t i = 0; i < description->vertexCount; ++i)
		vertices.push_back(description->vertices[i]);

	cIModelResource_00655850 *resource;
	cGZPersistResourceKey modelKey;
	{
		cS3DVector3_00655850 center;
		{
			cISC4Occupant_00655850 *occupant = building;
			if (!occupant)
				FindBuildingAtCell_00655850(cellX, cellZ, &occupant);
			if (occupant)
			{
				occupant->GetPosition(&center);
				topHeight = center.y;
			}
		}
		modelKey.instance = 0;
		modelKey.type = 0x5ad0e817;
		modelKey.group = 0xbadb57f1;
		modelKey.instance = description->model;
		if (gResourceManager_00655850->GetResource(modelKey, 0x9ad0e7e3, &resource, 0, 0))
		{
			resource->CreateInstance(0, &model);
			if (model)
				model->SetOwner(this);
			resource->Release();
		}
		modelKey.instance = description->secondModel;
		if (gResourceManager_00655850->GetResource(modelKey, 0x9ad0e7e3, &resource, 0, 0))
		{
			resource->CreateInstance(0, &secondModel);
			if (secondModel)
				secondModel->SetOwner(this);
			resource->Release();
		}
		for (uint32_t i = 0; i < description->edgeCount; ++i)
			vertices[description->topVertices[i]].position.y = 0.0f;
		if (undergroundOccupant)
		{
			float slopeX, slopeZ, height;
			undergroundOccupant->GetQueryData(&slopeX, &slopeZ, &center, &height);
			bottomHeight = height;
		}
		else
			bottomHeight = topHeight - 15.0f;
		float depth = bottomHeight - topHeight;
		for (uint32_t i = 0; i < description->edgeCount; ++i)
			vertices[description->bottomVertices[i]].position.y = depth - description->depth;
	}

	{
		float minX = 0.0f, maxX = 0.0f, minZ = 0.0f, maxZ = 0.0f;
		for (uint32_t i = 0; i < vertices.size(); ++i)
		{
			tVertex_00655850 vertex = vertices[i];
			if (vertex.position.x < minX)
				minX = vertex.position.x;
			if (vertex.position.x > maxX)
				maxX = vertex.position.x;
			if (vertex.position.z < minZ)
				minZ = vertex.position.z;
			if (vertex.position.z > maxZ)
				maxZ = vertex.position.z;
		}
		float size = (float)fabs(std::max(maxX - minX, maxZ - minZ));
		transform.SetColumn(3, cS3DVector4_00655850(position.x, topHeight, position.z, 1.0f));
		for (int i = 0; i < vertices.size(); ++i)
		{
			tVertex_00655850 vertex = vertices[i];
			if (description->alternateU)
				vertex.u = (float)(i / 2);
			else
				vertex.u = (vertex.position.x + size * 0.5f) * (1.0f / size);
			vertex.color.b = vertex.color.g = vertex.color.r = vertex.color.a = 0xff;
			vertex.v = (float)fabs(vertex.position.y) * (1.0f / size);
			cS3DVector3_00655850 moved = transform.Transform(vertex.position);
			vertex.position.x = moved.x;
			vertex.position.y = moved.y;
			vertex.position.z = moved.z;
			vertices[i] = vertex;
		}
	}

	if (secondTexture)
	{
		secondTexture->Release();
		secondTexture = 0;
	}
	if (sideTexture)
	{
		sideTexture->Release();
		sideTexture = 0;
	}
	textureKey_00655850.type = 0x7ab50e44;
	textureKey_00655850.group = 0x891b0e1a;
	textureKey_00655850.instance = description->alternateTexture;
	textures->GetBinding(textureKey_00655850, &secondTexture);
	textureKey_00655850.instance = description->texture;
	textures->GetBinding(textureKey_00655850, &sideTexture);
	if (!boundsSet)
	{
		boundsSet = true;
		vfn_0xA8_00655850(&low, &high);
		if (flags & 2)
			g3DRender_00655850->ChangeModel(this, 3);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
