// cSC4EffectsResource_005A51E0::Read (vtable 0x00AA0AC0, slot 7): loads every table of the effects resource, in the order in which
// Write (0x005A3FC0) stores them. The names of the tables follow the Add functions of cSC4EffectsCollection (vtable
// 0x00A9F040), which has the same tables 4 bytes lower: 0x0058AB10 AddDynamicParticleDescription (+0x44), 0x0058B3A0
// AddShakeDescription (+0x84), 0x0058BFF0 AddLightDescription (+0xa4), 0x00588810 SetCameraParams (+0xd0),
// 0x0058B580 AddEffectBinding (+0xf0), 0x0058C0E0 AddMessageTrigger (+0xfc).
#include <vector>
#include <string>
#include "cS3DVector3.h"
#include "cRZAutoRefCount.h"
#include "cIGZIStream.h"

// The game copies characters and floats element by element where the build's STLport calls memmove: the copy constructor of
// vector<float> that the original uses (0x00464760, called in 0x00587920) runs the loop at 0x00464530. Without the float line
// the fill values of the two tables with vector members keep their destructors here (41 rows); without the char line the copy of
// the name in the insert is a memmove (22 rows).
namespace _STL
{
template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } };
template <> struct _OKToMemCpy<float, float> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } };
}
#define SC4_MODEL_RZSTRING_NV
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#include "models/RZString.h"
#include <hash_map>

// Smart pointer of the game with the copy constructor and the copy assignment that vector::erase and vector::insert expand
// (0x00586B00, 0x005A46E0).

// The game's vector takes the fill value of resize() by reference, the build's by value.
template <class T> class cGameVector_005A51E0 : public std::vector<T>
{
public:
	void resize(size_type count, const T &value)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), value);
	}
	void resize(size_type count) { resize(count, T()); }
};

class cSC4ParticlesDescription_005A51E0                                     // 0x208 bytes
{
public:
	cSC4ParticlesDescription_005A51E0();                                    // 0x005B1660
	void AddRef();                                              // 0x005AF940
	void Release();                                             // 0x005B1C80
	void ReadVersion1(cIGZIStream &stream);                     // 0x005B0B50

private:
	unsigned char pad_0x000[0x204];
	int mRefCount;                                              // +0x204
};
cIGZIStream &operator>>(cIGZIStream &stream, cSC4ParticlesDescription_005A51E0 &description);   // 0x005B1DC0

struct cSC4DecalDescription_005A51E0                                     // 0x64 bytes
{
	cSC4DecalDescription_005A51E0();                                     // 0x00582FE0
	int field_0x00, field_0x04;
	bool field_0x08, field_0x09;
	float field_0x0c;
	std::vector<float> field_0x10, field_0x1c, field_0x28;
	std::vector<cS3DVector3> field_0x34;
	std::vector<float> field_0x40;
	int field_0x4c, field_0x50, field_0x54;
	float field_0x58, field_0x5c, field_0x60;
};
cIGZIStream &operator>>(cIGZIStream &stream, cSC4DecalDescription_005A51E0 &description);    // 0x005A4B50
cIGZIStream &operator>>(cIGZIStream &stream, std::vector<float> &curve);            // 0x005DB4B0
// 0x005811F0, visible body: declared alone 0.132 (the caller packs its locals because cl knows that the address of the string
// is not kept). In the original the buffer is a static local of this function; written so, its atexit destructor (0x00A7B690)
// gets the compiler's name _$E2, which the build already has at 0x00A7F310. So guard, buffer and destructor are named here,
// as in the integrated source of 0x005811F0.
extern cRZString DAT_00b22bc4_005A51E0;
extern unsigned DAT_00b22bd8_005A51E0;
void __cdecl Dtor_00A7B690_005A51E0();
extern "C" int __cdecl atexit(void (__cdecl *)());
inline cIGZIStream &operator>>(cIGZIStream &stream, std::string &text)
{
	if (!(DAT_00b22bd8_005A51E0 & 1))
	{
		DAT_00b22bd8_005A51E0 |= 1;
		new (&DAT_00b22bc4_005A51E0) cRZString;
		atexit(Dtor_00A7B690_005A51E0);
	}
	stream.GetGZStr(DAT_00b22bc4_005A51E0);
	text = DAT_00b22bc4_005A51E0;
	return stream;
}
struct cSC4ShakeDescription_005A51E0                                        // 0x28 bytes
{
	float field_0x00, field_0x04;
	std::vector<float> field_0x08, field_0x14;
	float field_0x20;
	int field_0x24;                                             // a byte in the file
};
inline cIGZIStream &operator>>(cIGZIStream &stream, cSC4ShakeDescription_005A51E0 &description)
{
	stream.GetFloat32(description.field_0x00);
	stream.GetFloat32(description.field_0x04);
	stream >> description.field_0x08;
	stream >> description.field_0x14;
	stream.GetFloat32(description.field_0x20);
	uint8_t value;
	stream.GetUint8(value);
	description.field_0x24 = value;
	return stream;
}

struct cSC4LightDescription_005A51E0                                        // 0x1c bytes
{
	std::vector<cS3DVector3> field_0x00;
	std::vector<float> field_0x0c;
	float field_0x18_005A51E0;
	cSC4LightDescription_005A51E0() : field_0x18_005A51E0(2.0f) {}
};
cIGZIStream &operator>>(cIGZIStream &stream, cSC4LightDescription_005A51E0 &description);       // 0x005AB860

// Common base of the component descriptions. Its functions are declared without `= 0` so that the classes below, of which
// only the constructor is used here, do not have to repeat them.
class cISC4ComponentDescription_005A51E0
{
public:
	virtual uint32_t GetVersion_005A51E0();
	virtual void *Clone_005A51E0();
	virtual void Read(cIGZIStream &stream);                     // +0x08
	virtual void Write(void *stream);
	virtual uint32_t AddRef();                                  // +0x10
	virtual uint32_t Release();                                 // +0x14
};
class cSC4BrushDescription_005A51E0 : public cISC4ComponentDescription_005A51E0
{
public:
	cSC4BrushDescription_005A51E0();                                     // 0x005812F0
private:
	unsigned char pad_0x04[0x34 - 4];
};
class cSC4AttractorDescription_005A51E0 : public cISC4ComponentDescription_005A51E0
{
public:
	cSC4AttractorDescription_005A51E0();                                 // 0x00580F10
private:
	unsigned char pad_0x04[0x1c - 4];
};
// the other four are named after their constructors
class cDescription_005BC9D0_005A51E0 : public cISC4ComponentDescription_005A51E0
{
public:
	cDescription_005BC9D0_005A51E0();
private:
	unsigned char pad_0x04[0x50 - 4];
};
class cDescription_005BDF10_005A51E0 : public cISC4ComponentDescription_005A51E0
{
public:
	cDescription_005BDF10_005A51E0();
private:
	unsigned char pad_0x04[0x1c - 4];
};
class cDescription_005BE300_005A51E0 : public cISC4ComponentDescription_005A51E0
{
public:
	cDescription_005BE300_005A51E0();
private:
	unsigned char pad_0x04[0x1c - 4];
};
class cDescription_00581C10_005A51E0 : public cISC4ComponentDescription_005A51E0
{
public:
	cDescription_00581C10_005A51E0();
private:
	unsigned char pad_0x04[0x18 - 4];
};

class cSC4DynamicParticleDescription_005A51E0                                     // 0x40 bytes
{
public:
	cSC4DynamicParticleDescription_005A51E0();                                    // 0x005836A0
	virtual void vfn_0x00_005A51E0();
	virtual void Release();                                     // +0x04
	virtual void AddRef();                                      // +0x08

private:
	unsigned char pad_0x04[0x3c];
};
cIGZIStream &operator>>(cIGZIStream &stream, cSC4DynamicParticleDescription_005A51E0 &description);   // 0x005837C0

struct tEffectPart_005A51E0                                              // 0x6c bytes
{
	std::string name;
	uint32_t field_0x0c[0x18];
};
struct tEffectSubset_005A51E0                                            // 0x18 bytes
{
	int id;
	std::string name;
	int first;
	int last;
};
struct cSC4EffectDescription_005A51E0                                       // 0x38 bytes
{
	cSC4EffectDescription_005A51E0() : field_0x00(0), field_0x04(1) { field_0x20 = 0; }
	void ReadVersion1(cIGZIStream &stream);                     // 0x005ABFD0
	int field_0x00;
	int field_0x04;
	std::vector<tEffectPart_005A51E0> parts;                             // +0x08
	std::vector<tEffectSubset_005A51E0> subsets;                         // +0x14
	int field_0x20;
	int field_0x24;
	int field_0x28;
	std::string name;                                           // +0x2c
};
cIGZIStream &operator>>(cIGZIStream &stream, cSC4EffectDescription_005A51E0 &description);      // 0x005ABF50

struct cSC4CameraParams_005A51E0                                        // 0x1c bytes
{
	std::vector<float> field_0x00;
	float field_0x0c, field_0x10, field_0x14, field_0x18_005A51E0;
};
cIGZIStream &operator>>(cIGZIStream &stream, cSC4CameraParams_005A51E0 &description);       // 0x005AB2F0

struct tIDPair_005A51E0
{
	uint32_t first, second;
	tIDPair_005A51E0() : first(0), second(0) {}
};
struct tEffectBinding_005A51E0                                               // 0x14 bytes
{
	std::string name;
	tIDPair_005A51E0 ids;                                                // +0x0c, copied as one member in 0x0058A4C0
};
struct cSC4MessageTriggerDescription_005A51E0                                                 // 0x10 bytes
{
	int id;
	std::string name;
	cSC4MessageTriggerDescription_005A51E0() : id(0) {}
};
cIGZIStream &operator>>(cIGZIStream &stream, cSC4MessageTriggerDescription_005A51E0 &entry);                      // 0x005AB760

typedef std::hash_multimap<std::string, int> tNameTable_005A51E0;
template <class T> struct tDescriptionTable_005A51E0                     // 0x20 bytes
{
	tNameTable_005A51E0 names;
	cGameVector_005A51E0<T> descriptions;                                // +0x14
};

// codegen-only: __forceinline; as a plain inline function cl calls it, the original has the code in place six times
template <class T> __forceinline void ReadComponents_005A51E0(cIGZIStream &stream, cGameVector_005A51E0<cRZAutoRefCount<cISC4ComponentDescription_005A51E0> > &descriptions)
{
	uint32_t count;
	stream.GetUint32(count);
	descriptions.resize(count);
	for (uint32_t i = 0; i < descriptions.size(); ++i)
	{
		descriptions[i] = new T;
		descriptions[i]->Read(stream);
	}
}

class cSC4EffectsResource_005A51E0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void SetName_005A51E0(const char *name);
	virtual const char *Name() const;
	virtual bool AddToCollection_005A51E0(void *collection);
	virtual bool Write(void *stream);                           // 0x005A3FC0
	virtual bool Read(cIGZIStream &stream);                     // +0x1c

private:
	int field_0x04;
	tDescriptionTable_005A51E0<cSC4EffectDescription_005A51E0> mEffects;                               // +0x08
	tDescriptionTable_005A51E0<cRZAutoRefCount<cSC4ParticlesDescription_005A51E0> > mParticles;        // +0x28
	tDescriptionTable_005A51E0<cRZAutoRefCount<cSC4DynamicParticleDescription_005A51E0> > mDynamicParticles;       // +0x48
	tDescriptionTable_005A51E0<cSC4DecalDescription_005A51E0> mDecals;                              // +0x68
	tDescriptionTable_005A51E0<cSC4ShakeDescription_005A51E0> mShakes;                             // +0x88
	tDescriptionTable_005A51E0<cSC4LightDescription_005A51E0> mLights;                             // +0xa8
	std::vector<tDescriptionTable_005A51E0<cRZAutoRefCount<cISC4ComponentDescription_005A51E0> > > mComponents;   // +0xc8
	uint8_t mHasCameraParams;                                                   // +0xd4
	cSC4CameraParams_005A51E0 mCameraParams;                                          // +0xd8
	cGameVector_005A51E0<tEffectBinding_005A51E0> mEffectBindings;                                          // +0xf4
	cGameVector_005A51E0<cSC4MessageTriggerDescription_005A51E0> mMessageTriggers;                                              // +0x100
};

#pragma code_seg(".text$005A51E0")
bool cSC4EffectsResource_005A51E0::Read(cIGZIStream &stream)
{
	uint16_t tableVersion = 0;
	uint16_t version = 0;
	uint32_t count;
	uint32_t i;

	stream.GetUint16(version);
	if (version < 3 || version > 4)
		return false;

	stream.GetUint16(tableVersion);
	stream.GetUint32(count);
	mParticles.descriptions.resize(count);
	for (i = 0; i < mParticles.descriptions.size(); ++i)
	{
		mParticles.descriptions[i] = new cSC4ParticlesDescription_005A51E0;
		if (tableVersion == 1)
			mParticles.descriptions[i]->ReadVersion1(stream);
		else
			stream >> *mParticles.descriptions[i];
	}

	stream.GetUint16(tableVersion);
	stream.GetUint32(count);
	mDecals.descriptions.resize(count);
	for (i = 0; i < mDecals.descriptions.size(); ++i)
		stream >> mDecals.descriptions[i];

	stream.GetUint16(tableVersion);
	stream.GetUint32(count);
	mShakes.descriptions.resize(count);
	for (i = 0; i < mShakes.descriptions.size(); ++i)
		stream >> mShakes.descriptions[i];

	stream.GetUint16(tableVersion);
	stream.GetUint32(count);
	mLights.descriptions.resize(count);
	for (i = 0; i < mLights.descriptions.size(); ++i)
		stream >> mLights.descriptions[i];

	ReadComponents_005A51E0<cSC4BrushDescription_005A51E0>(stream, mComponents[0].descriptions);
	ReadComponents_005A51E0<cSC4AttractorDescription_005A51E0>(stream, mComponents[1].descriptions);
	ReadComponents_005A51E0<cDescription_005BC9D0_005A51E0>(stream, mComponents[2].descriptions);
	ReadComponents_005A51E0<cDescription_005BDF10_005A51E0>(stream, mComponents[3].descriptions);
	ReadComponents_005A51E0<cDescription_005BE300_005A51E0>(stream, mComponents[4].descriptions);
	ReadComponents_005A51E0<cDescription_00581C10_005A51E0>(stream, mComponents[5].descriptions);

	if (version == 4)
	{
		stream.GetUint16(tableVersion);
		stream.GetUint32(count);
		mDynamicParticles.descriptions.resize(count);
		for (i = 0; i < mDynamicParticles.descriptions.size(); ++i)
		{
			mDynamicParticles.descriptions[i] = new cSC4DynamicParticleDescription_005A51E0;
			stream >> *mDynamicParticles.descriptions[i];
		}
	}

	stream.GetUint16(tableVersion);
	stream.GetUint32(count);
	mEffects.descriptions.resize(count);
	for (i = 0; i < mEffects.descriptions.size(); ++i)
	{
		if (tableVersion == 1)
			mEffects.descriptions[i].ReadVersion1(stream);
		else
			stream >> mEffects.descriptions[i];
	}

	for (;;)
	{
		std::string name;
		stream >> name;
		uint32_t index;
		stream.GetUint32(index);
		if (name == "end" && index == uint32_t(-1))
			break;
		mEffects.names.insert(tNameTable_005A51E0::value_type(name, index));
	}

	stream.GetUint8(mHasCameraParams);
	if (mHasCameraParams)
		stream >> mCameraParams;

	stream.GetUint32(count);
	mEffectBindings.resize(count);
	for (i = 0; i < mEffectBindings.size(); ++i)
	{
		stream >> mEffectBindings[i].name;
		stream.GetUint32(mEffectBindings[i].ids.first);
		stream.GetUint32(mEffectBindings[i].ids.second);
	}

	stream.GetUint16(tableVersion);
	stream.GetUint32(count);
	mMessageTriggers.resize(count);
	for (i = 0; i < mMessageTriggers.size(); ++i)
		stream >> mMessageTriggers[i];
	return true;
}
#pragma code_seg()


// submitted: noratheexplora; model Claude Opus 5.6
