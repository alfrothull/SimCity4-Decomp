// Callback for the entries of the ini section "DBSegmentDirectoryFiles" (cRZIniFile::EnumEntries): registers the
// name made of "CN_DBSDF", the key and the value with the GZ registry
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"

class cIGZRegistry : public cIGZUnknown
{
public:
	virtual bool Register(const cIGZString &spec) = 0;
	virtual bool Unregister(const cIGZString &spec) = 0;
	virtual bool Lookup(const char *category, const cIGZString *name, cIGZString *out) = 0;
	virtual bool MakeRegistryName(const char *category, const cIGZString *key, const cIGZString *value, cIGZString *out) = 0;
};

class cIGZFramework : public cIGZUnknown
{
public:
	virtual bool AddSystemService(void *service) = 0;
	virtual bool RemoveSystemService(void *service) = 0;
	virtual bool GetSystemService(uint32_t srvid, uint32_t iid, void **out) = 0;
};
cIGZFramework *RZGetFramework();  // 0x008793EC

class cRegistryPtr   // system-service pointer to cIGZRegistry
{
public:
	cRegistryPtr() : p(0)
	{
		cIGZFramework *fw = RZGetFramework();
		if (fw)
			fw->GetSystemService(0x25076B9E, 0xA237613C, (void **)&p);
	}
	~cRegistryPtr();   // 0x00456A60
	cIGZRegistry *operator->() const { return p; }
	cIGZRegistry *p;
};

// Makes the name of category, key and value and registers it.
// codegen-only: the result of Register() is tested and returned although the caller ignores it; known only from the bytes
__forceinline bool RegisterName(cRegistryPtr &registry, const char *category, const cIGZString *key, const cIGZString *value)
{
	cRZString name;
	if (!registry->MakeRegistryName(category, key, value, &name))
		return false;
	if (!registry->Register(name))
		return false;
	return true;
}

#pragma code_seg(".text$00456AE0")
void RegisterDBSDF(const cIGZString *key, const cIGZString *value, void * /*context*/)
{
	cRegistryPtr registry;
	RegisterName(registry, "CN_DBSDF", key, value);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
