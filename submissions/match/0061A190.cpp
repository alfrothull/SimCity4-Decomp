// flags: o2
// cSC4NetworkOccupant::Write (persistence interface at +8 of the object), the counterpart of Read 0x0061CC00. The members and
// their offsets are those of Read; member and helper names are inferred from their use here.
#include <vector>
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

class cIGZOStream
{
public:
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void SetUint8(uint8_t value);	// 0x14
	virtual void vfn_0x18();
	virtual void SetUint16(uint16_t value);	// 0x1c
	virtual void vfn_0x20();
	virtual void SetUint32(uint32_t value);	// 0x24
	virtual void SetSint64(__int64 value);	// 0x28
	virtual void vfn_0x2c();
	virtual void SetFloat32(float value);	// 0x30
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual bool GetError();	// 0x48
};

struct cS3DTransform { char pad_0x00[0x38]; };
struct cNetworkVertex
{
	float x, y, z;	// 0x00
	uint8_t color[4];	// 0x0c, the last one is the alpha value
	float u, v;	// 0x10
};
// The four corners of the network piece.
// codegen-only: a class whose operator[] takes const uint32_t &, called with an int counter; known only from the bytes
struct cNetworkQuad
{
	cNetworkVertex corners[4];
	const cNetworkVertex &operator[](const uint32_t &corner) const { return corners[corner]; }
};
struct cNetworkAddOn
{
	uint32_t id;	// 0x00
	cNetworkVertex vertices[3];	// 0x04
};
struct cSC4EdgeConnectionStore { int field_0x00[4]; bool Write(cIGZOStream &stream); };	// 0x00619C10

cIGZOStream &operator<<(cIGZOStream &stream, const cS3DTransform &transform);	// 0x005DA8C0
bool WriteObject(cIGZOStream &stream, void *object);	// 0x005D9940

class cISC4NetworkOccupant { public: virtual void vfn_0x00(); };
class cISC4Occupant { public: virtual void vfn_0x00_occupant(); };
class cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Write(cIGZOStream &stream);
	virtual bool Read(void *stream);
};
class cSC4Occupant : public cISC4Occupant, public cIGZSerializable
{
public:
	virtual bool Write(cIGZOStream &stream);
private:
	char pad_0x08[0x2c];
};
class cS3DModelInstance { public: virtual void instance_0x00(); };
class cS3DModelInstanceBasic : public virtual cS3DModelInstance
{
public:
	virtual void vfn_0x00_basic();
private:
	char pad_0x08[0x24];
};

class cSC4NetworkOccupant : public cISC4NetworkOccupant, public cSC4Occupant, public cS3DModelInstanceBasic
{
public:
	virtual bool Write(cIGZOStream &stream);
private:
	// codegen-only: a __forceinline member that takes both indices; known only from the bytes
	__forceinline void WriteAddOnVertex(cIGZOStream &stream, uint32_t addOn, uint32_t vertex)
	{
		stream.SetFloat32(mAddOns[addOn].vertices[vertex].x);
		stream.SetFloat32(mAddOns[addOn].vertices[vertex].y);
		stream.SetFloat32(mAddOns[addOn].vertices[vertex].z);
		stream.SetFloat32(mAddOns[addOn].vertices[vertex].u);
		stream.SetFloat32(mAddOns[addOn].vertices[vertex].v);
		stream.SetUint8(mAddOns[addOn].vertices[vertex].color[2]);
		stream.SetUint8(mAddOns[addOn].vertices[vertex].color[1]);
		stream.SetUint8(mAddOns[addOn].vertices[vertex].color[0]);
		stream.SetUint8(mAddOns[addOn].vertices[vertex].color[3]);
	}

	cS3DTransform mTransform;	// 0x64
	cNetworkQuad mVertices;	// 0x9c
	uint32_t mField_0xfc;
	uint32_t mField_0x100;
	uint8_t mField_0x104;
	uint8_t mField_0x105;
	cSC4EdgeConnectionStore mEdgeConnections;	// 0x108
	std::vector<cNetworkAddOn> mAddOns;	// 0x118
	float mField_0x124[3];
	float mField_0x130[3];
	uint32_t mNetworkFlags;	// 0x13c
	void *mField_0x140;
	char pad_0x144[0x20];
	uint32_t mIsIntersection;	// 0x164
	char pad_0x168[8];
	__int64 mField_0x170;
};

#pragma code_seg(".text$0061A190")
bool cSC4NetworkOccupant::Write(cIGZOStream &stream)
{
	stream.SetUint16(8);	// the version
	if (cSC4Occupant::Write(stream))
	{
		stream << mTransform;
		for (int corner = 0; corner < 4; ++corner)
		{
			stream.SetFloat32(mVertices[corner].x);
			stream.SetFloat32(mVertices[corner].y);
			stream.SetFloat32(mVertices[corner].z);
			stream.SetFloat32(mVertices[corner].u);
			stream.SetFloat32(mVertices[corner].v);
			stream.SetUint8(mVertices[corner].color[2]);
			stream.SetUint8(mVertices[corner].color[1]);
			stream.SetUint8(mVertices[corner].color[0]);
			stream.SetUint8(mVertices[corner].color[3]);
		}
		stream.SetUint32(mField_0xfc);
		stream.SetUint8(mField_0x105);
		stream.SetUint32(mField_0x100);
		stream.SetUint8(mField_0x104);
		mEdgeConnections.Write(stream);

		uint32_t addOnCount = mAddOns.size();
		stream.SetUint32(addOnCount);
		for (uint32_t i = 0; i < addOnCount; ++i)
		{
			stream.SetUint32(mAddOns[i].id);
			for (uint32_t j = 0; j < 3; ++j)
				WriteAddOnVertex(stream, i, j);
		}
		for (int axis = 0; axis < 3; ++axis)
		{
			stream.SetFloat32(mField_0x124[axis]);
			stream.SetFloat32(mField_0x130[axis]);
		}

		stream.SetUint32(mNetworkFlags);
		stream.SetUint32(mIsIntersection);
		WriteObject(stream, mField_0x140);
		stream.SetSint64(mField_0x170);
	}
	return !stream.GetError();
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
