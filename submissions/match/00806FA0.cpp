// cS3DResModelFactory::SerialRead: reads an S3D model ("3DMD" record) with its HEAD, VERT, INDX, PRIM, MATS and ANIM
// chunks, and the PROP (minor version 1) and REGP (minor version 2) chunks of newer files.
#include <algorithm>
#include <map>
#include <string.h>
#include <vector>
// codegen-only: the game copies char ranges with a byte loop (0x00807D10)
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
#include "cRZString.h"

struct cGZPersistResourceKey
{
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

class cIGZPersistResource : public cIGZUnknown
{
public:
	virtual void GetKey(cGZPersistResourceKey *key) = 0;
	virtual bool SetKey(const cGZPersistResourceKey &key) = 0;
	virtual uint32_t GetType() = 0;   // +0x14
};

class cIGZPersistDBRecord;
class cIGZVariant;

// Each pair is declared value first: cl gives the overload declared last the lower slot.
class cIGZPersistDBSerialRecord : public cIGZUnknown
{
public:
	virtual cIGZPersistDBRecord *AsIGZPersistDBRecord() = 0;
	virtual bool GetFieldUint8(uint8_t &value) = 0;
	virtual bool GetFieldUint8(uint8_t *values, uint32_t count) = 0;
	virtual bool GetFieldSint8(int8_t &value) = 0;
	virtual bool GetFieldSint8(int8_t *values, uint32_t count) = 0;
	virtual bool GetFieldUint16(uint16_t &value) = 0;
	virtual bool GetFieldUint16(uint16_t *values, uint32_t count) = 0;
	virtual bool GetFieldSint16(int16_t &value) = 0;
	virtual bool GetFieldSint16(int16_t *values, uint32_t count) = 0;
	virtual bool GetFieldUint32(uint32_t &value) = 0;
	virtual bool GetFieldUint32(uint32_t *values, uint32_t count) = 0;
	virtual bool GetFieldSint32(int32_t &value) = 0;
	virtual bool GetFieldSint32(int32_t *values, uint32_t count) = 0;
	virtual bool GetFieldUint64(uint64_t &value) = 0;
	virtual bool GetFieldUint64(uint64_t *values, uint32_t count) = 0;
	virtual bool GetFieldSint64(int64_t &value) = 0;
	virtual bool GetFieldSint64(int64_t *values, uint32_t count) = 0;
	virtual bool GetFieldFloat32(float &value) = 0;
	virtual bool GetFieldFloat32(float *values, uint32_t count) = 0;
	virtual bool GetFieldFloat64(double &value) = 0;
	virtual bool GetFieldFloat64(double *values, uint32_t count) = 0;
	virtual bool GetFieldString(cIGZString &value) = 0;
	virtual bool GetFieldResKey(cGZPersistResourceKey &value) = 0;
	virtual bool GetFieldVariant(cIGZVariant **value) = 0;
	virtual bool GetFieldVoid(void *data, uint32_t size) = 0;
};

void *AllocateSharedObject(size_t size);   // 0x00800E80
void FreeSharedObject(void *object, size_t size);   // 0x00800EC0

// The allocator of the shared mesh data: it takes its blocks from pools behind a lock (0x00B62698).
template <class T> class tPoolAllocator
{
public:
	typedef T value_type;
	typedef T *pointer;
	typedef const T *const_pointer;
	typedef T &reference;
	typedef const T &const_reference;
	typedef size_t size_type;
	typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef tPoolAllocator<U> other; };

	T *allocate(size_type count);
	void deallocate(T *block, size_type count);   // 0x00614380
};

// std::vector with the resize of STLport 4.5.3, which takes the value by reference; the headers used here take it by value.
template <class T, class Allocator = std::allocator<T> > class tVector : public std::vector<T, Allocator>
{
public:
	void resize(size_type newSize, const T &value)
	{
		if (newSize < size())
			erase(begin() + newSize, end());
		else
			insert(end(), newSize - size(), value);
	}
	void resize(size_type newSize) { resize(newSize, T()); }
};

struct cS3DMesh   // 0x30 bytes
{
	uint32_t format;
	uint16_t vertexSize;
	uint16_t vertexCount;
	tVector<char, tPoolAllocator<char> > data;   // +0x08
	float boundsMin[3];
	float boundsMax[3];
	uint16_t refCount;       // +0x2c

	cS3DMesh();              // 0x00802B90
	static void *operator new(size_t size) { return AllocateSharedObject(size); }
	static void operator delete(void *object, size_t size) { FreeSharedObject(object, size); }
	void ComputeBounds();    // 0x00801040
	void AddRef() { ++refCount; }
	uint32_t Release()   // 0x0050C660
	{
		if (refCount > 1)
			return --refCount;
		delete this;
		return 0;
	}
};

struct cS3DIndexList   // 0x10 bytes
{
	tVector<uint16_t, tPoolAllocator<uint16_t> > indices;
	uint16_t refCount;       // +0x0c

	cS3DIndexList() : refCount(0) {}
	static void *operator new(size_t size) { return AllocateSharedObject(size); }
	static void operator delete(void *object, size_t size) { FreeSharedObject(object, size); }
	void AddRef() { ++refCount; }
	uint32_t Release()   // 0x006160D0
	{
		if (refCount > 1)
			return --refCount;
		delete this;
		return 0;
	}
};

struct sPrimitive
{
	uint32_t type;
	uint32_t first;
	uint32_t count;
};

struct cS3DPrimitiveList   // 0x10 bytes
{
	uint16_t refCount;
	tVector<sPrimitive, tPoolAllocator<sPrimitive> > primitives;   // +0x04

	cS3DPrimitiveList() : refCount(0) {}
	static void *operator new(size_t size) { return AllocateSharedObject(size); }
	static void operator delete(void *object, size_t size) { FreeSharedObject(object, size); }
	void AddRef() { ++refCount; }
	uint32_t Release()   // 0x00616490
	{
		if (refCount > 1)
			return --refCount;
		delete this;
		return 0;
	}
};

class cS3DTextureBinding
{
public:
	uint32_t Release();      // 0x008090E0
};

struct sTextureSlot   // 0x14 bytes
{
	uint32_t instance;
	cS3DTextureBinding *binding;
	uint32_t wrapU;
	uint32_t wrapV;
	uint32_t filter;
	~sTextureSlot()
	{
		if (binding)
			binding->Release();
	}
};

struct cS3DMaterial   // 0x34 bytes
{
	uint16_t flags;
	uint16_t refCount;
	uint32_t state[2];
	sTextureSlot slots[2];   // +0x0c

	void AddRef() { ++refCount; }
	uint32_t Release()
	{
		if (refCount > 1)
			return --refCount;
		delete this;
		return 0;
	}
};

template <class T> class tSharedRef
{
public:
	tSharedRef() : object(0) {}
	tSharedRef(const tSharedRef &other) : object(other.object)
	{
		if (object)
			object->AddRef();
	}
	~tSharedRef()
	{
		if (object)
			object->Release();
	}
	tSharedRef &operator=(const tSharedRef &other)
	{
		if (&other != this)
			*this = other.object;
		return *this;
	}
	tSharedRef &operator=(T *newObject)
	{
		T *oldObject = object;
		if (newObject != oldObject)
		{
			if (newObject)
				newObject->AddRef();
			object = newObject;
			if (oldObject)
				oldObject->Release();
		}
		return *this;
	}
	void Reset()
	{
		if (object)
		{
			T *oldObject = object;
			object = 0;
			oldObject->Release();
		}
	}
	T **Receive()
	{
		Reset();
		return &object;
	}

private:
	T *object;
};

struct sFrameRef
{
	int16_t mesh;
	int16_t indices;
	int16_t primitives;
	int16_t material;
	sFrameRef() : mesh(-1), indices(-1), primitives(-1), material(-1) {}
};

struct sAnimPart   // 0x1c bytes
{
	uint8_t flags;
	cRZString name;        // +0x04
	sFrameRef *frames;     // +0x18, new[]
	sAnimPart() : frames(0) {}
};

struct sPropertyGroup   // 0x2c bytes
{
	int16_t mesh;
	int16_t frame;
	cRZString name;        // +0x04
	cRZString value;       // +0x18
	// the sort key is the frame, and the assignment copies it first: both as in 0x008053F0
	bool operator<(const sPropertyGroup &other) const
	{
		if (frame < other.frame)
			return true;
		return false;
	}
	sPropertyGroup &operator=(const sPropertyGroup &other)
	{
		frame = other.frame;
		mesh = other.mesh;
		name = other.name;
		value = other.value;
		return *this;
	}
};

struct sRegistrationPoint   // 0x1c bytes
{
	float translation[3];
	float orientation[4];
};

struct sTextureDescription   // 0x20 bytes
{
	uint32_t instance;
	cRZString name;        // +0x04
	uint16_t animRate;     // +0x18
	uint16_t animMode;
	uint8_t wrapU;         // +0x1c
	uint8_t wrapV;
	uint8_t magFilter;
	uint8_t minFilter;
};

struct sMaterialDescription   // 0x54 bytes
{
	uint32_t flags;
	uint8_t alphaFunc;
	uint8_t depthFunc;
	uint8_t sourceBlend;
	uint8_t destBlend;
	uint16_t alphaThreshold;
	uint32_t materialClass;            // +0x0c
	uint32_t textureCount;             // +0x10
	sTextureDescription textures[2];   // +0x14
	sMaterialDescription();            // 0x00804B70
};

class cIS3DMaterialFactory : public cIGZUnknown
{
public:
	virtual bool CreateMaterial(const sMaterialDescription &description, cS3DMaterial **material) = 0;   // +0x0c
};

struct tMaterialFactoryRef
{
	cIS3DMaterialFactory *object;
	tMaterialFactoryRef() : object(0) {}
	~tMaterialFactoryRef();   // 0x00804220
	cIS3DMaterialFactory *operator->() { return object; }
};

class cIGZFramework : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual bool GetSystemService(uint32_t clsid, uint32_t iid, void **out) = 0;   // +0x14
};
cIGZFramework *RZGetFramework();   // 0x008793EC

int GDVertexFormatStride(int format);   // 0x008D0370

class cIS3DResModel : public cIGZUnknown {};

class cGZPersistResourceImpl : public cIGZPersistResource
{
	uint32_t refCount;                // +0x04
	uint32_t field_0x08;
	cGZPersistResourceKey key;        // +0x0c
};

class cS3DResModel : public cIS3DResModel, public cGZPersistResourceImpl
{
public:
	tVector<tSharedRef<cS3DMesh> > meshes;                     // +0x1c
	tVector<tSharedRef<cS3DIndexList> > indexLists;            // +0x28
	tVector<tSharedRef<cS3DPrimitiveList> > primitiveLists;    // +0x34
	tVector<tSharedRef<cS3DMaterial> > materials;              // +0x40
	uint16_t frameCount;                                           // +0x4c
	uint16_t frameRate;
	uint8_t animMode;                                              // +0x50
	uint8_t animFlags;
	float displacement;                                            // +0x54
	uint16_t partCount;                                            // +0x58
	uint32_t groupCount;                                           // +0x5c
	sPropertyGroup *groups;                                        // +0x60, new[]
	std::map<cRZString, std::vector<sRegistrationPoint> > registrationPoints;   // +0x64
	std::vector<sAnimPart> animParts;                              // +0x70
};

class cS3DResModelFactory
{
public:
	bool SerialRead(cIGZPersistResource *resource, cIGZPersistDBSerialRecord *record);
};

// Reads from the record.
// codegen-only: the small inline functions from here to ReadChunkHeader; with the calls written out two loads or the operands of
// an address come in another order. Their names and cut are inferred.
inline bool ReadValue(cIGZPersistDBSerialRecord *record, uint8_t &value)
{
	return record->GetFieldUint8(value);
}
inline bool ReadValue(cIGZPersistDBSerialRecord *record, uint16_t &value)
{
	return record->GetFieldUint16(value);
}
inline bool ReadValue(cIGZPersistDBSerialRecord *record, int16_t &value)
{
	return record->GetFieldSint16(value);
}
inline bool ReadValue(cIGZPersistDBSerialRecord *record, uint32_t &value)
{
	return record->GetFieldUint32(value);
}
inline bool ReadValue(cIGZPersistDBSerialRecord *record, float &value)
{
	return record->GetFieldFloat32(value);
}

// Reads the characters of a text.
inline bool ReadChars(cIGZPersistDBSerialRecord *record, char *text, uint8_t length)
{
	return record->GetFieldUint8(reinterpret_cast<uint8_t *>(text), length);
}

// True if the four characters read as tag are the expected ones.
inline bool IsTag(const uint32_t &tag, const char *expected)
{
	return strncmp(reinterpret_cast<const char *>(&tag), expected, 4) == 0;
}

inline bool ReadTag(cIGZPersistDBSerialRecord *record, uint32_t &tag, const char *expected)
{
	bool ok = ReadValue(record, tag);   // codegen-only: a local; known only from the bytes
	return ok && IsTag(tag, expected);
}

// Reads the tag and the size of a chunk.
// codegen-only: __forceinline; known only from the bytes
__forceinline bool ReadChunkHeader(cIGZPersistDBSerialRecord *record, uint32_t &tag, uint32_t &size, const char *expected)
{
	return ReadTag(record, tag, expected) && ReadValue(record, size);
}

#pragma code_seg(".text$00806FA0")
bool cS3DResModelFactory::SerialRead(cIGZPersistResource *resource, cIGZPersistDBSerialRecord *record)
{
	if (resource->GetType() == 0x5ad0e817)
	{
		cS3DResModel &model = static_cast<cS3DResModel &>(*resource);
		uint32_t tag;
		uint32_t size;
		uint32_t count;
		uint32_t i;
		uint16_t major;
		uint16_t minor;

		bool ok = ReadChunkHeader(record, tag, size, "3DMD")
			&& ReadChunkHeader(record, tag, size, "HEAD")
			&& ReadValue(record, major) && ReadValue(record, minor);
		// codegen-only: this order of the two conditions; known only from the bytes
		if (!((major < 1 || (major == 1 && minor <= 5)) && ok))
			return false;

		ok = ReadChunkHeader(record, tag, size, "VERT") && ReadValue(record, count);
		if (!ok)
			return false;
		model.meshes.resize(count);
		bool oldVertexFormat = major == 1 && minor <= 3;
		for (i = 0; ok && i < count; i++)
		{
			cS3DMesh *mesh = new cS3DMesh;
			model.meshes[i] = mesh;

			uint16_t flags;
			uint16_t vertexCount;
			ok = ok && ReadValue(record, flags) && ReadValue(record, vertexCount);
			if (oldVertexFormat)
			{
				uint16_t format;
				uint16_t vertexSize;
				ok = ok && ReadValue(record, format);
				mesh->format = format;
				ok = ok && ReadValue(record, vertexSize);
				mesh->vertexSize = vertexSize;
			}
			else
			{
				uint32_t format;
				ok = ok && ReadValue(record, format);
				mesh->format = format;
				mesh->vertexSize = GDVertexFormatStride(format);
			}
			uint32_t vertexTotal = vertexCount;   // codegen-only: a wider copy; known only from the bytes
			mesh->vertexCount = vertexTotal;
			mesh->data.resize(mesh->vertexSize * vertexTotal);
			ok = ok && record->GetFieldVoid(mesh->data.begin(), mesh->data.size());
			mesh->ComputeBounds();
		}
		ok = ok && ReadChunkHeader(record, tag, size, "INDX") && ReadValue(record, count);
		if (!ok)
			return false;
		model.indexLists.resize(count);
		for (i = 0; ok && i < count; i++)
		{
			uint16_t flags;
			uint16_t stride;
			uint16_t indexCount;
			ok = ok && ReadValue(record, flags) && ReadValue(record, stride) && ReadValue(record, indexCount);
			if (stride == sizeof(uint16_t))
			{
				if (indexCount == 0)
					model.indexLists[i] = 0;
				else
				{
					cS3DIndexList *list = new cS3DIndexList;
					model.indexLists[i] = list;
					list->indices.resize(indexCount);
					ok = ok && record->GetFieldVoid(list->indices.begin(), indexCount * sizeof(uint16_t));
				}
			}
		}
		ok = ok && ReadChunkHeader(record, tag, size, "PRIM") && ReadValue(record, count);
		if (!ok)
			return false;
		model.primitiveLists.resize(count);
		for (i = 0; ok && i < count; i++)
		{
			cS3DPrimitiveList *list = new cS3DPrimitiveList;
			model.primitiveLists[i] = list;

			uint16_t primitiveCount;
			ok = ok && ReadValue(record, primitiveCount);
			if (!ok)
				return false;
			list->primitives.resize(primitiveCount);
			if (primitiveCount > 0)
				ok = ok && record->GetFieldVoid(list->primitives.begin(), primitiveCount * sizeof(sPrimitive));
		}
		ok = ok && ReadChunkHeader(record, tag, size, "MATS") && ReadValue(record, count);
		if (!ok)
			return false;
		model.materials.resize(count);
		tMaterialFactoryRef factory;
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(0x1ac0e11b, 0xfac0e21a, reinterpret_cast<void **>(&factory.object));
		for (i = 0; ok && i < count; i++)
		{
			sMaterialDescription description;
			uint8_t textureCount;
			ok = ok && ReadValue(record, description.flags)
				&& ReadValue(record, description.alphaFunc) && ReadValue(record, description.depthFunc)
				&& ReadValue(record, description.sourceBlend) && ReadValue(record, description.destBlend)
				&& ReadValue(record, description.alphaThreshold) && ReadValue(record, description.materialClass)
				&& ReadValue(record, textureCount)   // this byte is read and discarded
				&& ReadValue(record, textureCount);
			description.textureCount = textureCount;
			bool hasTexture = false;
			for (uint32_t j = 0; j < textureCount; j++)
			{
				sTextureDescription &texture = description.textures[j];
				ok = ok && ReadValue(record, texture.instance);
				hasTexture = texture.instance != 0;   // only the last texture counts (as in the original)
				ok = ok && ReadValue(record, texture.wrapU) && ReadValue(record, texture.wrapV);
				if (major > 1 || (major == 1 && minor > 4))
					ok = ok && ReadValue(record, texture.magFilter) && ReadValue(record, texture.minFilter);
				else
				{
					texture.magFilter = 0;
					texture.minFilter = 0;
				}
				uint8_t nameLength;
				char name[256];
				ok = ok && ReadValue(record, texture.animRate) && ReadValue(record, texture.animMode)
					&& ReadValue(record, nameLength) && ReadChars(record, name, nameLength);
				texture.name.FromChar(name);
			}
			if (!hasTexture)
				description.textureCount = 0;
			factory->CreateMaterial(description, model.materials[i].Receive());
		}
		if (!ok)
			return false;

		uint16_t animMode;
		ok = ReadChunkHeader(record, tag, size, "ANIM")
			&& ReadValue(record, model.frameCount) && ReadValue(record, model.frameRate)
			&& ReadValue(record, animMode);
		model.animMode = static_cast<uint8_t>(animMode);
		uint32_t animFlags;
		ok = ok && ReadValue(record, animFlags);
		model.animFlags = static_cast<uint8_t>(animFlags);
		ok = ok && ReadValue(record, model.displacement) && ReadValue(record, model.partCount);
		if (!ok)
			return false;
		model.animParts.reserve(model.partCount);
		for (i = 0; ok && i < model.partCount; i++)
		{
			sAnimPart part;
			part.frames = new sFrameRef[model.frameCount];

			uint8_t nameLength;
			char name[256];
			ok = ok && ReadValue(record, nameLength) && ReadValue(record, part.flags)
				&& ReadChars(record, name, nameLength);
			part.name.FromChar(name);
			ok = ok && record->GetFieldVoid(part.frames, model.frameCount * sizeof(sFrameRef));
			if (ok)   // on a failed read part.frames is not freed (as in the original)
			{
				// a part that refers to a missing list is dropped
				int meshCount = model.meshes.size();
				int indexListCount = model.indexLists.size();
				int primitiveListCount = model.primitiveLists.size();
				int materialCount = model.materials.size();
				for (int frame = 0; frame < model.frameCount; frame++)
				{
					const sFrameRef &ref = part.frames[frame];
					if (ref.mesh < 0 || ref.mesh >= meshCount || ref.indices < 0 || ref.indices >= indexListCount
						|| ref.primitives < 0 || ref.primitives >= primitiveListCount
						|| ref.material < 0 || ref.material >= materialCount)
					{
						ok = false;
						break;
					}
				}
				if (ok)
					model.animParts.push_back(part);
				else
				{
					delete[] part.frames;
					ok = true;
				}
			}
		}
		if (!ok)
			return false;
		model.partCount = model.animParts.size();

		if (major > 1 || (major == 1 && minor >= 1))
		{
			ok = ReadChunkHeader(record, tag, size, "PROP") && ReadValue(record, count);
			if (ok && count)
			{
				model.groupCount = count;
				sPropertyGroup *groups = new sPropertyGroup[count];
				model.groups = groups;
				for (i = 0; ok && i < count; i++)
				{
					int16_t mesh;
					int16_t frame;
					ok = ok && ReadValue(record, mesh);
					groups[i].mesh = mesh;
					ok = ok && ReadValue(record, frame);
					groups[i].frame = frame;
					if (!ok)
						return false;

					uint8_t length;
					char text[256];
					ok = ReadValue(record, length) && ReadChars(record, text, length);
					groups[i].name.FromChar(text);
					ok = ok && ReadValue(record, length) && ReadChars(record, text, length);
					groups[i].value.FromChar(text);
				}
				if (count)   // codegen-only: tested again; known only from the bytes
					std::sort(groups, groups + count);
			}
			else
			{
				model.groupCount = 0;
				model.groups = 0;
			}
		}

		if (major > 1 || (major == 1 && minor >= 2))
		{
			ok = ok && ReadChunkHeader(record, tag, size, "REGP") && ReadValue(record, count);
			if (!ok)
				return false;
			for (i = 0; ok && i < count; i++)
			{
				uint8_t nameLength;
				char text[256];
				ok = ok && ReadValue(record, nameLength) && ReadChars(record, text, nameLength);
				cRZString name;
				name.FromChar(text);
				name.MakeLower();

				uint16_t pointCount;
				ok = ok && ReadValue(record, pointCount);
				model.registrationPoints.insert(
					std::pair<const cRZString, std::vector<sRegistrationPoint> >(name, std::vector<sRegistrationPoint>()));
				std::vector<sRegistrationPoint> &points = model.registrationPoints.find(name)->second;
				for (uint32_t j = 0; j < pointCount; j++)
				{
					sRegistrationPoint point;
					ok = ok && ReadValue(record, point.translation[0]) && ReadValue(record, point.translation[1])
						&& ReadValue(record, point.translation[2]) && ReadValue(record, point.orientation[0])
						&& ReadValue(record, point.orientation[1]) && ReadValue(record, point.orientation[2])
						&& ReadValue(record, point.orientation[3]);
					points.push_back(point);
				}
			}
		}
		return ok;
	}
	return false;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
