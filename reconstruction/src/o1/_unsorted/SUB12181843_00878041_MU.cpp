// flags: o1
// d17Snd_00878041 (names inferred): looks up the loader class for the file's
// extension, creates the loader through GZCOM and binds it to the track.
#include <string>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZCOM.h"

class cRZPathParts_00878041
{
public:
	cRZPathParts_00878041(const cRZString &path);   // 0x0091C2C5
	~cRZPathParts_00878041();                       // 0x0043AF80
	const cRZString &GetExtension();       // 0x0091C31F
	cRZString drive, directory, name, extension, full;
};

cIGZCOM *GZCOM();   // 0x0090DDF1

class cISndLoader_00878041 : public cIGZUnknown
{
public:
	virtual bool Open(const char *path) = 0;        // +0x0C
	virtual void vfn_0x10_00878041() = 0;
	virtual void vfn_0x14_00878041() = 0;
	virtual void vfn_0x18_00878041() = 0;
	virtual void Prepare() = 0;                     // +0x1C
};

class cISndCatalog_00878041 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00878041() = 0; virtual void vfn_0x10_00878041() = 0; virtual void vfn_0x14_00878041() = 0;
	virtual void vfn_0x18_00878041() = 0; virtual void vfn_0x1c_00878041() = 0; virtual void vfn_0x20_00878041() = 0;
	virtual void vfn_0x24_00878041() = 0; virtual void vfn_0x28_00878041() = 0; virtual void vfn_0x2c_00878041() = 0;
	virtual void vfn_0x30_00878041() = 0; virtual void vfn_0x34_00878041() = 0; virtual void vfn_0x38_00878041() = 0;
	virtual void vfn_0x3c_00878041() = 0; virtual void vfn_0x40_00878041() = 0; virtual void vfn_0x44_00878041() = 0;
	virtual void vfn_0x48_00878041() = 0; virtual void vfn_0x4c_00878041() = 0; virtual void vfn_0x50_00878041() = 0;
	virtual void vfn_0x54_00878041() = 0; virtual void vfn_0x58_00878041() = 0; virtual void vfn_0x5c_00878041() = 0;
	virtual bool FindClass(const cRZString &extension, uint32_t *clsid) = 0;   // +0x60
};

struct cSndLoaderRef_00878041
{
	void *p;
	cSndLoaderRef_00878041 &Assign(const cRZAutoRefCount<cISndLoader_00878041> &o);   // 0x00969FEA
};

class d17Snd_00878041
{
public:
	bool Lookup();
	char pad_0x00[0x18];
	cSndLoaderRef_00878041 loader;      // +0x18
	char pad_0x1c[0x34 - 0x1c];
	cRZString path;            // +0x34
	char pad_0x48[0xd0 - 0x48];
	cISndCatalog_00878041 *catalog;     // +0xD0
};

#pragma code_seg(".text$00878041")
bool d17Snd_00878041::Lookup()
{
	cRZPathParts_00878041 parts(path);
	cRZString ext(parts.GetExtension());
	ext.MakeUpper();
	uint32_t clsid;
	if (!catalog || catalog->FindClass(ext, &clsid))
	{
		cRZAutoRefCount<cISndLoader_00878041> newLoader;
		GZCOM()->GetClassObject(clsid, 0x3afd825f, newLoader.AsPPVoid());
		if (newLoader && newLoader->Open(path.c_str()))
		{
			newLoader->Prepare();
			loader.Assign(newLoader);
			return true;
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.5
