// The write function 0x005BCA60 gives the member types: ids and counts go through one writer, floats through another,
// +0x40 through the vector writer 0x005DA520.
#include "cRZRefCount.h"

extern int DAT_00b22e48_005BC9D0;   // bit pattern of an unset vector component in this source file

inline float UnsetValue_005BC9D0()
{
	union { int bits; float value; } unset;
	unset.bits = DAT_00b22e48_005BC9D0;
	return unset.value;
}

struct cS3DVector2_005BC9D0
{
	float x, y;
	explicit cS3DVector2_005BC9D0(const float &v) : x(v), y(v) {}
};

class cResourceBase_005BC9D0   // abstract interface at +0x00
{
public:
	virtual unsigned int GetVersion_005BC9D0() = 0;
	virtual void *Clone_005BC9D0() = 0;
	virtual void Read(void *stream) = 0;
	virtual void Write(void *stream) = 0;
	virtual unsigned int AddRef() = 0;
	virtual unsigned int Release() = 0;
};

struct cGZPersistResourceKey
{
	unsigned int type, group, instance;
	cGZPersistResourceKey() : type(0), group(0), instance(0) {}
};
class cDescription_005BC9D0 : public cResourceBase_005BC9D0, public cRZRefCount
{
public:
	cDescription_005BC9D0();   // 0x005BC9D0
	virtual unsigned int GetVersion_005BC9D0();
	virtual void *Clone_005BC9D0();
	virtual void Read(void *stream);
	virtual void Write(void *stream);
	virtual unsigned int AddRef();
	virtual unsigned int Release();

private:
	cGZPersistResourceKey key_0x0c;
	unsigned int field_0x18_005BC9D0;
	float field_0x1c_005BC9D0, field_0x20_005BC9D0;
	unsigned int field_0x24_005BC9D0, field_0x28_005BC9D0, field_0x2c_005BC9D0, field_0x30_005BC9D0, field_0x34_005BC9D0, field_0x38_005BC9D0;
	float field_0x3c_005BC9D0;
	cS3DVector2_005BC9D0 vector_0x40_005BC9D0;
	float field_0x48_005BC9D0, field_0x4c_005BC9D0;
};
#pragma code_seg(".text$005BC9D0")
cDescription_005BC9D0::cDescription_005BC9D0()
	: field_0x18_005BC9D0(1), field_0x1c_005BC9D0(0.0f), field_0x20_005BC9D0(0.0f), field_0x24_005BC9D0(0),
	  field_0x28_005BC9D0(0), field_0x2c_005BC9D0(0), field_0x30_005BC9D0(0), field_0x34_005BC9D0(0), field_0x38_005BC9D0(0), field_0x3c_005BC9D0(16.0f),
	  vector_0x40_005BC9D0(UnsetValue_005BC9D0()), field_0x48_005BC9D0(0.0f), field_0x4c_005BC9D0(0.0f)
{
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
