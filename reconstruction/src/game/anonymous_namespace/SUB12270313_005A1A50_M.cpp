#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cS3DVector3.h"
#include "cS3DVector2.h"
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

struct cS3DBox3 {
    cS3DVector3 min;
    cS3DVector3 max;
    cS3DBox3(const cS3DVector3 &lo, const cS3DVector3 &hi) : min(lo), max(hi) {}
};

// Elements of the vectors at 0x108 and 0x1b8, from their read functions 0x005B0930 and 0x005B09D0.
struct sEntry_005B0930 {
    float field_0x00;
    cS3DVector3 vector_0x04;
    cS3DVector3 vector_0x10;
};
struct sEntry_005B09D0 {
    cS3DVector3 vector_0x00;
    cS3DVector3 vector_0x0c;
    float field_0x18;
    float field_0x1c;
};

struct sParticleModelEntry {
    uint32_t field_0x00;                   // size not known
};

// As in 0x005B0FE0, its constructor.
class cSC4ParticlesDescriptionBase {
public:
    cSC4ParticlesDescriptionBase();        // 0x005B0FE0
    ~cSC4ParticlesDescriptionBase();       // 0x0059ECB0

    uint32_t field_0x00;
    uint32_t field_0x04;
    uint32_t field_0x08;
    cS3DVector2 range_0x0c;
    float field_0x14;
    uint32_t field_0x18;
    float field_0x1c;
    cS3DVector2 range_0x20;
    cS3DVector2 range_0x28;
    cS3DBox3 box_0x30;
    cS3DVector2 range_0x48;
    cS3DBox3 bounds;                       // +0x50
    float field_0x68;
    float field_0x6c;
    float field_0x70;
    float field_0x74;
    float field_0x78;
    cS3DVector3 vector_0x7c;
    // the vectors are the members that the destructor 0x0059ECB0 frees
    std::vector<float> values_0x88;
    std::vector<cS3DVector3> values_0x94;
    std::vector<float> values_0xa0;
    std::vector<float> values_0xac;
    std::vector<float> values_0xb8;
    std::vector<float> values_0xc4;
    uint32_t field_0xd0;
    bool field_0xd4;
    bool field_0xd5;
    float field_0xd8;
    float field_0xdc;
    cS3DVector3 vector_0xe0;
    float field_0xec;
    float field_0xf0;
    cS3DVector3 vector_0xf4;
    float field_0x100;
    float field_0x104;
    std::vector<sEntry_005B0930> values_0x108;
    float field_0x114;
    cS3DVector2 range_0x118;
    cS3DVector3 vector_0x120;
    std::vector<float> values_0x12c;
    float field_0x138;
    float field_0x13c;
    float field_0x140;
    float field_0x144;
    float field_0x148;
    float field_0x14c;
    float field_0x150;
    float field_0x154;
    cS3DVector2 range_0x158;
    std::string name;                      // +0x160
    uint16_t field_0x16c;
    uint16_t field_0x16e;
    float field_0x170;
    cS3DVector2 range_0x174;
    cS3DVector2 range_0x17c;
    float field_0x184;
    float field_0x188;
    cS3DVector3 vector_0x18c;
    float field_0x198;
    float field_0x19c;
    float field_0x1a0;
    std::vector<float> values_0x1a4;
    float field_0x1b0;
    uint32_t field_0x1b4;
    std::vector<sEntry_005B09D0> values_0x1b8;
    float field_0x1c4;
    uint32_t field_0x1c8;
    std::vector<sParticleModelEntry> values_0x1cc;
    float field_0x1d8;
    float field_0x1dc;
    std::vector<uint32_t> values_0x1e0;
    float field_0x1ec;
    float field_0x1f0;
    std::vector<float> values_0x1f4;
    float field_0x200;
};

class cSC4ParticlesDescription : public cSC4ParticlesDescriptionBase {
public:
    cSC4ParticlesDescription();            // 0x005B1660
    cSC4ParticlesDescription &operator=(const cSC4ParticlesDescription &other);   // 0x005B1CB0

    uint32_t refCount;                     // +0x204
};

class cEffectLibrary
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual bool GetParticles(const char *name, cSC4ParticlesDescription &particles);   // +0x20
};

// The effect script loader (as in 0x0059DFE0): the particle system being defined is kept here between commands.
class cEffectScriptLoader : public virtual cScriptBase1, public virtual cScriptBase2
{
public:
	virtual void vfn_loader_0x00();
	char pad_0x08[0x90 - 0x08];
	cEffectLibrary *library;                            // +0x90
	char pad_0x94[0xdc - 0x94];
	cRZString particlesName;                            // +0xdc
	cSC4ParticlesDescription particles;                 // +0xf0
	char pad_0x2f8[0x494 - 0x2f8];
	float field_0x494;                                  // +0x494
	float field_0x498;                                  // +0x498
};

class cParticlesCommand
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void BeginBlock(cScriptBase2 *commands);    // +0x0c
	void Execute(ArgumentList &args, cEffectScriptLoader *loader);
};

#pragma code_seg(".text$005A1A50")
void cParticlesCommand::Execute(ArgumentList &args, cEffectScriptLoader *loader)
{
	if (args.size() <= 1)
		throw cParseError("No name specified!");
	// char * iterators (the range constructor then calls 0x00408420, not the const char * copy 0x00407FA0); one
	// reference: the base conversion is tested once for both ends
	std::string &argument = args[1];
	std::string name(argument.begin(), argument.end());
	loader->particlesName = name;
	loader->particles = cSC4ParticlesDescription();
	if (args.size() > 2 && !(args[2] == ":"))
		throw cParseError("Expecting ':'");
	if (args.size() > 3)
	{
		if (loader->library && !loader->library->GetParticles(args[3].c_str(), loader->particles))
			throw cParseError("Unknown particle definition: %s", args[3].c_str());
	}
	if (!loader->particles.values_0x1b8.empty())
		loader->field_0x494 = loader->particles.values_0x1b8.back().field_0x1c;
	else
		loader->field_0x494 = 0.0f;
	loader->field_0x498 = 1.0f;
	BeginBlock(loader);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
