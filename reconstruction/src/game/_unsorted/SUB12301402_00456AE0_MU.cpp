// Callback of cSC4App::LoadRegistry (004584A0) for each entry of the "DBSegmentDirectoryFiles" section: registers the
// entry as a directory of database segment files.
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"
#include "cIGZFramework.h"
#include "cIGZRegistry.h"

cIGZFramework *RZGetFramework();  // 0x008793EC

class cRegistryPtr_00456AE0   // system-service pointer to cIGZRegistry
{
public:
	cRegistryPtr_00456AE0() : p(0)
	{
		cIGZFramework *fw = RZGetFramework();
		if (fw)
			fw->GetSystemService(0x25076B9E, 0xA237613C, (void **)&p);
	}
	~cRegistryPtr_00456AE0();   // 0x00456A60
	cIGZRegistry *operator->() const { return p; }
	cIGZRegistry *p;
};

#pragma code_seg(".text$00456AE0")
void RegisterDBSegmentDirectoryCallback_00456AE0(cRZString *key, cRZString *value, void *)
{
	cRegistryPtr_00456AE0 reg;
	cRZString name;
	if (!reg->MakeRegistryName("CN_DBSDF", reinterpret_cast<const cIGZString &>(*key), reinterpret_cast<const cIGZString &>(*value), reinterpret_cast<cIGZString &>(name)))
		return;
	// this test is in the original, although nothing follows it: only with three ways out, each with its own destructor of
	// name, does cl keep the vtable address in a register (00456B43)
	if (!reg->Register(name))
		return;
}
#pragma code_seg()
