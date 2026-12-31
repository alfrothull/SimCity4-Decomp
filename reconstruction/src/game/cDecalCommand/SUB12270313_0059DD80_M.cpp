#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cS3DVector3.h"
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
#include "cRZAutoRefCount.h"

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

typedef std::vector<cRZString> ArgumentList;   // not const, as in the integrated sibling 0x005A0D40

struct cScriptBase1 { virtual void vfn_0x00(); };
struct cScriptBase2 { virtual void vfn_0x00(); };

class cSC4DecalDescription                               // members from the constructor 0x00582FE0
{
public:
	cSC4DecalDescription();                              // 0x00582FE0
	~cSC4DecalDescription();                             // 0x00583130
	cSC4DecalDescription &operator=(const cSC4DecalDescription &other);   // 0x005833F0

	uint32_t field_0x00;
	uint32_t field_0x04;
	uint8_t field_0x08;
	uint8_t field_0x09;
	float field_0x0c;
	std::vector<float> values_0x10;
	std::vector<float> values_0x1c;
	std::vector<float> values_0x28;
	std::vector<cS3DVector3> values_0x34;
	std::vector<float> values_0x40;
	uint32_t field_0x4c;
	uint32_t field_0x50;
	uint32_t field_0x54;
	float field_0x58;
	float field_0x5c;
	float field_0x60;
};

class cEffectLibrary
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual bool GetDecal(const char *name, cSC4DecalDescription &decal);   // +0x30
};

// The effect script loader (as in 0x0059DFE0): the decal being defined is kept here between commands.
class cEffectScriptLoader : public virtual cScriptBase1, public virtual cScriptBase2
{
public:
	virtual void vfn_loader_0x00();
	char pad_0x08[0x90 - 0x08];
	cEffectLibrary *library;                            // +0x90
	char pad_0x94[0x34c - 0x94];
	cRZString decalName;                                // +0x34c
	cSC4DecalDescription decal;                         // +0x360
};

class cDecalCommand
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void BeginBlock(cScriptBase2 *commands);    // +0x0c
	void Execute(ArgumentList &args, cEffectScriptLoader *loader);
};

#pragma code_seg(".text$0059DD80")
void cDecalCommand::Execute(ArgumentList &args, cEffectScriptLoader *loader)
{
	if (args.size() <= 1)
		throw cParseError("No name specified!");
	// char * iterators (the range constructor then calls 0x00408420, not the const char * copy 0x00407FA0); one
	// reference: the base conversion is tested once for both ends
	std::string &argument = args[1];
	std::string name(argument.begin(), argument.end());
	loader->decalName = name;
	loader->decal = cSC4DecalDescription();
	if (args.size() > 2 && !(args[2] == ":"))
		throw cParseError("Expecting ':'");
	if (args.size() > 3)
	{
		// loaded once: the original tests ecx and uses the same load as the object of the call
		cEffectLibrary *library = loader->library;
		if (library && !library->GetDecal(args[3].c_str(), loader->decal))
			throw cParseError("Unknown particle definition: %s", args[3].c_str());
	}
	BeginBlock(loader);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
