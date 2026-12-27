// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
// cIGZString: the GZCOM string interface (method order as in Scion; MSVC lays
// out each overload group in reverse).
#include "gzcom.h"

// codegen-only: a copy of cIGZString.h with novtable added, because the original constructors store only
// the cRZString vtable (no interface vtable store before it).
class __declspec(novtable) cIGZString : public cIGZUnknown
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString &operator=(const cIGZString &other) = 0;
	virtual void Copy(const cIGZString &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Append(const cIGZString &src) = 0;
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual void Sprintf(const char *format, ...) = 0;
};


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

// cRZString as in include/cRZString.h, with the std::string constructor inline, as this function expands it.
class cRZString : public cIGZString, public std::string
{
public:
	cRZString();
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1)
		: std::string(src, position, count), refCount(0) {}   // inline (ix1, 26 Nov): out-of-line COMDAT copy at 0x408BE0
	// (inline, with an inline operator=: the original's temporaries built
	// from const char * drop the destructor's vptr store, which only an
	// inline body lets cl do; the game-code copies at 0x408480 and
	// 0x4D7ED0 are out-of-line copies of these)
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src) : std::string(src), refCount(0) {}   // out-of-line copy at 0x00408B90
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src) : std::string(src.Data(), src.Strlen()), refCount(0) {}
	virtual ~cRZString() {}

	void MakeLower();

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};
#include <vector>

typedef std::vector<cRZString> ArgumentList_0059E2F0;   // not const, as in the integrated sibling 0x005A0D40

extern std::vector<int> gArgumentIndices_0059E2F0;   // 0x00B22D2C
void FindNonSwitchIndices_0059E2F0(std::vector<int> *indices, ArgumentList_0059E2F0 &args, int count);   // 0x0067A660

struct cParseError_0059E2F0                                      // vptr, code, cRZString
{
	char data[0x1c];
	cParseError_0059E2F0(const char *format, ...);               // 0x0067A250
};
__declspec(noreturn) void __stdcall ThrowException_0059E2F0(void *object, const void *throwInfo);   // 0x009EF84F
extern const char gParseErrorThrowInfo_0059E2F0[];               // 0x00B024F4

struct cS3DVector3_0059E2F0
{
	float x, y, z;
	cS3DVector3_0059E2F0();
	cS3DVector3_0059E2F0(const cS3DVector3_0059E2F0 &other) : x(other.x), y(other.y), z(other.z) {}
};

struct cLightDescription_0059E2F0
{
	std::vector<cS3DVector3_0059E2F0> colors;                    // +0x00 (12-byte elements, name not known)
	std::vector<float> strengths;                       // +0x0c (name not known)
	float period;                                       // +0x18 (name not known)

	cLightDescription_0059E2F0() : period(2.0f) {}
};

class cLightLibrary_0059E2F0
{
public:
	virtual void vfn_0x00_0059E2F0(); virtual void vfn_0x04_0059E2F0(); virtual void vfn_0x08_0059E2F0(); virtual void vfn_0x0c_0059E2F0();
	virtual void vfn_0x10_0059E2F0(); virtual void vfn_0x14_0059E2F0(); virtual void vfn_0x18_0059E2F0(); virtual void vfn_0x1c_0059E2F0();
	virtual void vfn_0x20_0059E2F0(); virtual void vfn_0x24_0059E2F0(); virtual void vfn_0x28_0059E2F0(); virtual void vfn_0x2c_0059E2F0();
	virtual void vfn_0x30_0059E2F0(); virtual void vfn_0x34_0059E2F0(); virtual void vfn_0x38_0059E2F0(); virtual void vfn_0x3c_0059E2F0();
	virtual bool GetLight(const char *name, cLightDescription_0059E2F0 &light);   // +0x40
};

struct cScriptBase1_0059E2F0 { virtual void vfn_0x00_0059E2F0(); };
struct cScriptBase2_0059E2F0 { virtual void vfn_0x00_0059E2F0(); };

// The effect script loader (as in 0x0059E600): the light being defined is kept here between commands.
class cEffectScriptLoader_0059E2F0 : public virtual cScriptBase1_0059E2F0, public virtual cScriptBase2_0059E2F0
{
public:
	virtual void vfn_loader_0x00_0059E2F0();
	char pad_0x08[0x90 - 0x08];
	cLightLibrary_0059E2F0 *lights;                              // +0x90
	char pad_0x94[0x400 - 0x94];
	cRZString lightName;                                // +0x400
	cLightDescription_0059E2F0 light;                            // +0x414
};

class cLightCommand_0059E2F0
{
public:
	virtual void vfn_0x00_0059E2F0();
	virtual void vfn_0x04_0059E2F0();
	virtual void vfn_0x08_0059E2F0();
	virtual void BeginBlock_0059E2F0(cScriptBase2_0059E2F0 *commands);    // +0x0c
	void Execute(ArgumentList_0059E2F0 &args, cEffectScriptLoader_0059E2F0 *loader);
};

#pragma code_seg(".text$0059E2F0")
void cLightCommand_0059E2F0::Execute(ArgumentList_0059E2F0 &args, cEffectScriptLoader_0059E2F0 *loader)
{
	FindNonSwitchIndices_0059E2F0(&gArgumentIndices_0059E2F0, args, 1);
	// char * iterators (the range constructor then calls 0x00408420, not the const char * copy 0x00407FA0); one
	// reference: the index is evaluated and the base conversion tested once for both ends
	std::string &argument = args[gArgumentIndices_0059E2F0[0]];
	std::string name(argument.begin(), argument.end());
	loader->lightName = name;
	loader->light = cLightDescription_0059E2F0();
	if (gArgumentIndices_0059E2F0.size() > 1 && !(args[gArgumentIndices_0059E2F0[1]] == ":"))
	{
		cParseError_0059E2F0 error("Expecting ':'");
		ThrowException_0059E2F0(&error, gParseErrorThrowInfo_0059E2F0);
	}
	if (gArgumentIndices_0059E2F0.size() > 2)
	{
		// loaded once, for the test and the call
		cLightLibrary_0059E2F0 *lights = loader->lights;
		if (lights && !lights->GetLight(args[gArgumentIndices_0059E2F0[2]].c_str(), loader->light))
		{
			cParseError_0059E2F0 error("Unknown light definition: %s", args[gArgumentIndices_0059E2F0[2]].c_str());
			ThrowException_0059E2F0(&error, gParseErrorThrowInfo_0059E2F0);
		}
	}
	BeginBlock_0059E2F0(loader);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
