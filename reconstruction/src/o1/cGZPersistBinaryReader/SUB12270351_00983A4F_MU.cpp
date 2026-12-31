// flags: o1
// cGZPersistBinaryReader_00983A4F: reads serialized resources from a binary stream
// (vtable 0x00ADA340). Unlike Scion's interface, every read takes a leading
// argument it does not use (by its position, presumably the field name the
// text readers and writers use). The current stream is the top of a stack of
// per-resource records. Layout follows Scion; methods Scion's sources
// reproduce exactly are linked from Scion and only declared here.
#include <deque>
#include <stack>
#include <vector>
#include <string>
#include <stddef.h>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cGZPersistResourceKey.h"
#include "models/RZSysServPtr.h"
#include "cIGZCOM.h"
#include "cIGZIStream.h"
#include "cIGZPersistResource.h"

class cIGZPersistResource2_00983A4F;
class cIGZPersistReader_00983A4F;

cIGZCOM *GZCOM();   // 0x0090DDF1

class cIGZPersistSerializable2_00983A4F : public cIGZUnknown
{
public:
	virtual bool Read(cIGZPersistReader_00983A4F *reader) = 0;
};

struct cGZPersistTypeInfo_00983A4F
{
	cRZAutoRefCount<cIGZString> name;
	uint32_t clsid;
	uint32_t data;
};

class cIGZPersistReader_00983A4F : public cIGZUnknown
{
public:
	virtual void ReadRoot(cIGZPersistResource2_00983A4F *resource, cIGZIStream *stream) = 0;
	virtual bool ReadBool_00983A4F(char const *name) = 0;
	virtual int8_t ReadSint8_00983A4F(char const *name) = 0;
	virtual uint8_t ReadUint8_00983A4F(char const *name) = 0;
	virtual int16_t ReadSint16_00983A4F(char const *name) = 0;
	virtual uint16_t ReadUint16_00983A4F(char const *name) = 0;
	virtual int32_t ReadSint32_00983A4F(char const *name) = 0;
	virtual uint32_t ReadUint32_00983A4F(char const *name) = 0;
	virtual float ReadFloat32_00983A4F(char const *name) = 0;
	virtual double ReadFloat64_00983A4F(char const *name) = 0;
	virtual void ReadBoolArray_00983A4F(char const *name, bool *array, uint32_t length) = 0;
	virtual void ReadSint8Array_00983A4F(char const *name, int8_t *array, uint32_t length) = 0;
	virtual void ReadUint8Array_00983A4F(char const *name, uint8_t *array, uint32_t length) = 0;
	virtual void ReadSint16Array_00983A4F(char const *name, int16_t *array, uint32_t length) = 0;
	virtual void ReadUint16Array_00983A4F(char const *name, uint16_t *array, uint32_t length) = 0;
	virtual void ReadSint32Array_00983A4F(char const *name, int32_t *array, uint32_t length) = 0;
	virtual void ReadUint32Array_00983A4F(char const *name, uint32_t *array, uint32_t length) = 0;
	virtual void ReadFloat32Array_00983A4F(char const *name, float *array, uint32_t length) = 0;
	virtual void ReadFloat64Array_00983A4F(char const *name, double *array, uint32_t length) = 0;
	virtual void ReadString_00983A4F(char const *name, cIGZString *str) = 0;
	virtual void SkipBytes_00983A4F(char const *name, uint32_t length) = 0;
	virtual void ReadObject_00983A4F(char const *name, uint32_t iid, void **out) = 0;
	virtual void ReadObjectRef_00983A4F(char const *name, uint32_t iid, void **out) = 0;
	virtual cGZPersistTypeInfo_00983A4F ReadTypeInfo_00983A4F() = 0;
	virtual cIGZIStream *InputStream_00983A4F() = 0;
};

class cIGZPersistSerializableReferent_00983A4F : public cIGZPersistSerializable2_00983A4F
{
};

class cIGZPersistResource2_00983A4F : public cIGZPersistSerializableReferent_00983A4F
{
public:
	virtual void Slot4_00983A4F() = 0;
	virtual void Slot5_00983A4F() = 0;
	virtual void Slot6_00983A4F() = 0;
	virtual void Slot7_00983A4F() = 0;
	virtual cIGZPersistResource *Resource() = 0;   // +0x20 (inferred)
};

// (inferred) the resource manager, as far as ReadRoot() uses it
class cIGZPersistResourceManager139_00983A4F : public cIGZUnknown
{
public:
	virtual bool GetResource(const cGZPersistResourceKey &key, uint32_t riid, void **ppv, uint32_t unknown1, cIGZUnknown *unknown2) = 0;
	virtual void S4() = 0;
	virtual void S5_00983A4F() = 0;
	virtual void S6_00983A4F() = 0;
	virtual void S7_00983A4F() = 0;
	virtual bool RegisterResource(const cGZPersistResourceKey &key, cIGZPersistResource &resource) = 0;
	virtual bool UnregisterResource(const cGZPersistResourceKey &key) = 0;
	virtual bool HasRegisteredResource(const cGZPersistResourceKey &key) = 0;
};


// one entry of the stack of resources being read
struct cResInfo139_00983A4F
{
	std::vector<cRZAutoRefCount<cIGZPersistResource2_00983A4F> > deps;                  // +0x00
	std::vector<cRZAutoRefCount<cIGZPersistSerializableReferent_00983A4F> > objs;       // +0x0C
	cRZAutoRefCount<cIGZIStream> stream;                                       // +0x18
	cResInfo139_00983A4F(cIGZIStream *s);   // 0x009831C8
};

extern "C" void __cdecl RZStringSprintf_00983A4F(cRZString *string, const char *format, ...);   // 0x0090F574

// (its constructor is out of line in the original, 0x00983D46)
typedef std::stack<cResInfo139_00983A4F> cResStack139_00983A4F;

class cGZPersistBinaryReader_00983A4F : public cIGZPersistReader_00983A4F
{
public:
	cGZPersistBinaryReader_00983A4F();
	virtual ~cGZPersistBinaryReader_00983A4F();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void ReadRoot(cIGZPersistResource2_00983A4F *resource, cIGZIStream *stream);
	virtual bool ReadBool_00983A4F(char const *name);
	virtual int8_t ReadSint8_00983A4F(char const *name);
	virtual uint8_t ReadUint8_00983A4F(char const *name);
	virtual int16_t ReadSint16_00983A4F(char const *name);
	virtual uint16_t ReadUint16_00983A4F(char const *name);
	virtual int32_t ReadSint32_00983A4F(char const *name);
	virtual uint32_t ReadUint32_00983A4F(char const *name);
	virtual float ReadFloat32_00983A4F(char const *name);
	virtual double ReadFloat64_00983A4F(char const *name);
	virtual void ReadBoolArray_00983A4F(char const *name, bool *array, uint32_t length);
	virtual void ReadSint8Array_00983A4F(char const *name, int8_t *array, uint32_t length);
	virtual void ReadUint8Array_00983A4F(char const *name, uint8_t *array, uint32_t length);
	virtual void ReadSint16Array_00983A4F(char const *name, int16_t *array, uint32_t length);
	virtual void ReadUint16Array_00983A4F(char const *name, uint16_t *array, uint32_t length);
	virtual void ReadSint32Array_00983A4F(char const *name, int32_t *array, uint32_t length);
	virtual void ReadUint32Array_00983A4F(char const *name, uint32_t *array, uint32_t length);
	virtual void ReadFloat32Array_00983A4F(char const *name, float *array, uint32_t length);
	virtual void ReadFloat64Array_00983A4F(char const *name, double *array, uint32_t length);
	virtual void ReadString_00983A4F(char const *name, cIGZString *str);
	virtual void SkipBytes_00983A4F(char const *name, uint32_t length);
	virtual void ReadObject_00983A4F(char const *name, uint32_t iid, void **out);
	virtual void ReadObjectRef_00983A4F(char const *name, uint32_t iid, void **out);
	virtual cGZPersistTypeInfo_00983A4F ReadTypeInfo_00983A4F();
	virtual cIGZIStream *InputStream_00983A4F();

protected:
	int32_t refCount;                      // +0x04
	cResStack139_00983A4F resources;                // +0x08
};

#pragma code_seg(".text$00983A4F")
void cGZPersistBinaryReader_00983A4F::ReadRoot(cIGZPersistResource2_00983A4F *resource, cIGZIStream *stream)
{
	resources.push(cResInfo139_00983A4F(stream));
	cRZSysServPtrGame<cIGZPersistResourceManager139_00983A4F, 0x656B8EFC, 0x056B906E> mgr;
	bool registered = mgr->HasRegisteredResource(resource->Resource()->GetKey());
	if (!registered)
		mgr->RegisterResource(resource->Resource()->GetKey(), *resource->Resource());
	uint32_t count;
	InputStream_00983A4F()->GetUint32(count);
	for (uint32_t i = 0; i < count; i++)
	{
		cGZPersistResourceKey key(0, 0, 0);
		cIGZIStream *in = InputStream_00983A4F();
		in->GetUint32(key.group);
		in->GetUint32(key.instance);
		in->GetUint32(key.type);
		cRZAutoRefCount<cIGZPersistResource2_00983A4F> dep;
		if (key.type)
		{
			if (!mgr->GetResource(key, 0x9B11BF70, dep.AsPPVoid(), 0, 0))
			{
				cRZString message;
				RZStringSprintf_00983A4F(&message, "Cannot load dependent resource with group ID = %xu, instance ID = %xu, type = %xu\n", key.group, key.instance, key.type);
			}
		}
		else
		{
			cRZString message;
			RZStringSprintf_00983A4F(&message, "Null dependent resource with group ID = %xu, instance ID = %xu, type = %xu\n", key.group, key.instance, key.type);
		}
		resources.top().deps.push_back(dep);
	}
	uint32_t objectCount;
	InputStream_00983A4F()->GetUint32(objectCount);
	resources.top().objs.push_back(resource);
	uint32_t clsid;
	InputStream_00983A4F()->GetUint32(clsid);
	for (uint32_t j = 1; j < objectCount; j++)
	{
		InputStream_00983A4F()->GetUint32(clsid);
		if (clsid)
		{
			cRZAutoRefCount<cIGZPersistSerializableReferent_00983A4F> object;
			GZCOM()->GetClassObject(clsid, 0xBB11A53E, object.AsPPVoid());
			resources.top().objs.push_back(object);
		}
		else
			resources.top().objs.push_back(cRZAutoRefCount<cIGZPersistSerializableReferent_00983A4F>());
	}
	for (uint32_t k = 0; k < objectCount; k++)
	{
		if (resources.top().objs[k])
			resources.top().objs[k]->Read(this);
	}
	if (!registered)
		mgr->UnregisterResource(resource->Resource()->GetKey());
	resources.pop();
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
