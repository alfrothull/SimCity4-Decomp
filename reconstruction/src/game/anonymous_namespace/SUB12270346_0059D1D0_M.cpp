//@@block 0059E600
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cS3DVector3.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector2.h"
#include "cISTETerrain.h"
// codegen-only: the string copy constructor stays out of line (0x00408A20) in this whole unit: its only callers
// are 0x0059DB00-0x005A1920; written as in the integrated sibling 0x005A0D40 (not byte-verified here)
namespace std
{
	template <> inline __declspec(noinline)
	basic_string<char, char_traits<char>, allocator<char> >::basic_string(const basic_string<char, char_traits<char>, allocator<char> > &source)
		: _String_base<char, allocator<char> >(source.get_allocator())
	{
		_M_range_initialize(source._M_start, source._M_finish);
	}
}
#include "cRZString.h"

#include <vector>

class cIGZExceptionBase
{
public:
	cIGZExceptionBase(const cIGZExceptionBase &other);   // 0x00596740
	virtual const char *What() const;                    // 0x00517F70
};
namespace nSCRes
{
class cParseError : public cIGZExceptionBase             // vtable 0x00AA0328
{
public:
	cParseError(const char *format, ...);                // 0x0067A250
	cParseError(const cParseError &other);               // 0x0059BD70
	~cParseError();                                      // 0x005998C0
	int code;                                            // +0x04
	cRZString message;                                   // +0x08
};
}
using nSCRes::cParseError;

// Value of a vector component that has not been set (as in 0x005B2B50): passed as an argument, its bits are copied
// into a temporary first (asm 0x0059D22B, 0x0059D250).
union tUnsetComponent
{
	int bits;
	float value;
};
extern tUnsetComponent DAT_00b22cc0;

inline float UnsetValue()
{
	union { int bits; float value; } unset;
	unset.bits = DAT_00b22cc0.bits;
	return unset.value;
}

struct cS3DMatrix3
{
	cS3DVector3 rows[3];
	// codegen-only: __forceinline because plain inline leaves a call here; the original expands it (asm 0x005DA772)
	__forceinline cS3DMatrix3() {}
	cS3DMatrix3 &operator=(const cS3DMatrix3 &other) { rows[0] = other.rows[0]; rows[1] = other.rows[1]; rows[2] = other.rows[2]; return *this; }
	void SetColumn(int i, const cS3DVector3 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
	void SetIdentity()
	{
		SetColumn(0, cS3DVector3(1.0f, 0.0f, 0.0f));
		SetColumn(1, cS3DVector3(0.0f, 1.0f, 0.0f));
		SetColumn(2, cS3DVector3(0.0f, 0.0f, 1.0f));
	}
};

struct cS3DTransform
{
	enum { kTranslated = 1, kScaled = 2, kRotated = 4 };

	unsigned char changeCount;     // +0x00
	unsigned char changeFlags;     // +0x01
	cS3DMatrix3 rotation;          // +0x04
	cS3DVector3 position;          // +0x28
	float scale;                   // +0x34

	// codegen-only: __forceinline here and on Reset() because plain inline leaves each of them a call in this function;
	// the original expands both (asm 0x0059D481, 0x0059D4F9)
	__forceinline cS3DTransform() : changeCount(0), changeFlags(0), scale(1.0f) { rotation.SetIdentity(); position.Set(0.0f, 0.0f, 0.0f); }
	__forceinline void Reset()
	{
		if (changeFlags)
		{
			rotation.SetIdentity();
			scale = 1.0f;
			position.Set(0.0f, 0.0f, 0.0f);
			changeFlags = 0;
			++changeCount;
		}
	}
	void SetRotation(const cS3DMatrix3 &newRotation)
	{
		rotation = newRotation;
		changeFlags |= kRotated;
		++changeCount;
	}
	void SetPosition(const cS3DVector3 &newPosition)
	{
		position = newPosition;
		changeFlags |= kTranslated;
		++changeCount;
	}
	void SetScale(float newScale)
	{
		scale = newScale;
		if (newScale == 1.0f)
			changeFlags &= ~kScaled;
		else
			changeFlags |= kScaled;
		++changeCount;
	}
};

class cISC4Effect
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void SetTransform(const cS3DTransform &transform);                       // +0x1c
	virtual void SetSourceTransform(const cS3DTransform &transform);                 // +0x20
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void SetVectorParameter(int id, const cS3DVector3 *values, int count);   // +0x2c
	virtual void SetFloatParameter(int id, const float *values, int count);          // +0x30
};

class cISC4EffectManager
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual bool EffectExists(const char *name);                                     // +0x14
	virtual void vfn_0x18();
	virtual bool CreateEffect(const char *name, void **effect);                      // +0x1c
};

extern cISTETerrain *DAT_00b43cf4;

// The running effects test: the effects started from the console and whether each one is stopped hard.
class cEffectsTest
{
public:
	char pad_0x00[0x8c];
	cRZAutoRefCount<cISC4EffectManager> manager;          // +0x8c
	char pad_0x90[0x4bc - 0x90];
	std::vector<cRZAutoRefCount<cISC4Effect> > effects;   // +0x4bc
	std::vector<long> hardStops;                          // +0x4c8 (long: its push_back is the copy at 0x0059D6C0, not the int one at 0x007EBD30)
};

typedef std::vector<cRZString> ArgumentList;   // not const, as in the integrated sibling 0x005A0D40

extern std::vector<int> gArgumentIndices;   // 0x00B22D2C
void FindNonSwitchIndices(std::vector<int> *indices, ArgumentList &args, int count);   // 0x0067A660
bool HasSwitch(std::vector<int> *indices, ArgumentList &args, const char *name, int parameters);   // 0x0067A7D0
int CountArguments(const cRZString &argument);         // 0x0067A320
float ParseFloat(const cRZString &argument);           // 0x0067BBA0
cS3DVector2 ParseVector2(const cRZString &argument);   // 0x0067BF90
cS3DVector3 ParseVector3(const cRZString &argument);   // 0x0067C060

#pragma code_seg(".text$0059D1D0")
void __stdcall StartTestEffect(ArgumentList &args, cEffectsTest *test)
{
	FindNonSwitchIndices(&gArgumentIndices, args, 1);
	// char * iterators and one reference, as in the matched sibling 0x0059E600: the base conversion is tested once
	std::string &argument = args[gArgumentIndices[0]];
	std::string name(argument.begin(), argument.end());

	cS3DVector3 position(512.0f, 100.0f, 512.0f);
	cS3DVector3 translation(UnsetValue());
	float sourceScale = 1.0f;
	float scale = 1.0f;

	if (gArgumentIndices.size() > 1)
	{
		if (CountArguments(args[gArgumentIndices[1]]) == 3)
			position = ParseVector3(args[gArgumentIndices[1]]);
		else
		{
			cS3DVector2 place = ParseVector2(args[gArgumentIndices[1]]);
			position.Set(place.x, DAT_00b43cf4->GetAltitude(place.x, place.y) + 4.0f, place.y);
		}
	}
	if (HasSwitch(&gArgumentIndices, args, "sourceScale", 1))
		sourceScale = ParseFloat(args[gArgumentIndices[0]]);
	if (HasSwitch(&gArgumentIndices, args, "scale", 1))
		scale = ParseFloat(args[gArgumentIndices[0]]);
	if (HasSwitch(&gArgumentIndices, args, "trans", 1))
		translation = ParseVector3(args[gArgumentIndices[0]]);

	cRZAutoRefCount<cISC4Effect> effect;
	if (!test->manager->EffectExists(name.c_str()))
		throw cParseError("No such effect");
	if (test->manager->CreateEffect(name.c_str(), effect.AsPPVoid()))
	{
		test->effects.push_back(effect);

		cS3DTransform transform;
		transform.SetPosition(position);
		transform.SetScale(sourceScale);
		effect->SetSourceTransform(transform);
		transform.Reset();
		transform.SetPosition(translation);
		transform.SetScale(scale);
		effect->SetTransform(transform);

		if (HasSwitch(&gArgumentIndices, args, "speed", 1))
		{
			float speed = ParseFloat(args[gArgumentIndices[0]]);
			effect->SetFloatParameter(0, &speed, 1);
		}
		if (HasSwitch(&gArgumentIndices, args, "target", 1))
		{
			cS3DVector3 target = ParseVector3(args[gArgumentIndices[0]]);
			effect->SetVectorParameter(5, &target, 1);
		}
		if (HasSwitch(&gArgumentIndices, args, "hard", 0))
			test->hardStops.push_back(1);
		else
			test->hardStops.push_back(0);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
