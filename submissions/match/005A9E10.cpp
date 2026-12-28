// cSC4TriangleParticlesEffect: emits particles from the quads of a model, each quad split into divisions x divisions
// pieces. Member names are taken from what the function does with them; classes as in 0x005A9150.
#include <vector>
extern "C" double sqrt(double);
#pragma intrinsic(sqrt)

extern float gUnsetComponent;                 // 0x00B216F8, fill value of an unset vector component

struct cS3DVector3
{
	float x, y, z;

	cS3DVector3() : x(gUnsetComponent), y(gUnsetComponent), z(gUnsetComponent) {}
	cS3DVector3(const cS3DVector3 &o) : x(o.x), y(o.y), z(o.z) {}
};
struct cS3DVector2
{
	float x, y;

	cS3DVector2() : x(0.0f), y(0.0f) {}
};
struct tTriangle                              // 0x3c bytes
{
	tTriangle(const tTriangle &o);            // 0x005A6220
	tTriangle &operator=(const tTriangle &o)
	{
		for (int i = 0; i < 3; ++i) corners[i] = o.corners[i];
		for (int j = 0; j < 3; ++j) texCoords[j] = o.texCoords[j];
		return *this;
	}

	cS3DVector3 corners[3];
	cS3DVector2 texCoords[3];                 // +0x24
};

struct tVertexGroup
{
	int stride;
	unsigned short field_0x04;
	unsigned short vertexCount;               // +0x06
	const void *vertices;                     // +0x08
};
struct tPrimitive
{
	int type, first, count;
};
struct tPrimitiveGroup
{
	int field_0x00;
	std::vector<tPrimitive> primitives;       // +0x04
};
struct tMesh
{
	tVertexGroup *vertexGroup;
	int field_0x04;
	tPrimitiveGroup *primitiveGroup;          // +0x08
};
struct SC4Material
{
	char pad_0x00[0x0b];
	unsigned char textureCount;               // +0x0b
};
class cISC4Model
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual unsigned int GetMeshCount();                       // +0x0c
	virtual tMesh *GetMesh(unsigned int index);                // +0x10
	virtual void vfn_0x14();
	virtual SC4Material *GetMaterial(unsigned int index);      // +0x18
};
// copies one component of the vertices (0: position, 7: first texture coordinates) into an array
void __cdecl ReadVertexComponent(unsigned int count, const void *vertices, void *result, int stride, int component, int flags);   // 0x008D0520

struct tDetail
{
	char pad_0x000[0x1d8];
	float divisionScale;                      // +0x1d8
};

class cSC4TriangleParticlesEffect
{
public:
	void BuildQuads();
	void AddQuad(const cS3DVector3 *vertices, const cS3DVector2 *texCoords, unsigned int divisions, unsigned char flag);   // 0x005A9150

private:
	char pad_0x000[0x24];
	tDetail *mDetail;                         // +0x024
	char pad_0x028[0x1c4 - 0x28];
	float mArea;                              // +0x1c4
	char pad_0x1c8[0x1e8 - 0x1c8];
	float *mDensity;                          // +0x1e8
	char pad_0x1ec[0x220 - 0x1ec];
	std::vector<tTriangle> mTriangles;        // +0x220
	char pad_0x22c[0x254 - 0x22c];
	cISC4Model *mModel;                       // +0x254
};

#pragma code_seg(".text$005A9E10")
void cSC4TriangleParticlesEffect::BuildQuads()
{
	mTriangles.clear();
	unsigned int meshCount = mModel->GetMeshCount();
	for (unsigned int i = 0; i < meshCount; ++i)
	{
		SC4Material *material = mModel->GetMaterial(i);
		if (material->textureCount > 0)
		{
			tMesh *mesh = mModel->GetMesh(i);
			for (unsigned int j = 0; j < mesh->primitiveGroup->primitives.size(); ++j)
			{
				tVertexGroup *group = mesh->vertexGroup;
				unsigned int count = group->vertexCount;
				if ((count & 3) == 0)
				{
					std::vector<cS3DVector3> positions(count);
					std::vector<cS3DVector2> texCoords(count);
					ReadVertexComponent(count, group->vertices, &positions[0], group->stride, 0, 0);
					ReadVertexComponent(count, group->vertices, &texCoords[0], group->stride, 7, 0);
					float divisions = (float)sqrt(*mDensity * mArea) * mDetail->divisionScale;
					for (unsigned int k = 0; k < positions.size(); k += 4)
						AddQuad(&positions[k], &texCoords[k], (unsigned int)divisions, i);
				}
			}
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
