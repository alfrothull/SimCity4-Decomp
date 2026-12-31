#ifndef SC4_CIGZREGISTRY_H
#define SC4_CIGZREGISTRY_H
// cIGZRegistry (IID 0xA237613C): 8 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZString;

class cIGZRegistry : public cIGZUnknown
{
public:
	typedef void (*EnumCallback)(const cIGZString &key, const cIGZString &value, void *pContext);

	virtual bool Register(const cIGZString &name) = 0;   // slot 3
	virtual bool Unregister(const cIGZString &name) = 0;
	virtual bool Lookup(char *root, const cIGZString &key, cIGZString &valueOut) = 0;
	virtual bool MakeRegistryName(char *root, const cIGZString &category, const cIGZString &key, cIGZString &nameOut) = 0;
	virtual bool EnumCategory(char *root, EnumCallback pCallback, void *pContext) = 0;
};

#endif
