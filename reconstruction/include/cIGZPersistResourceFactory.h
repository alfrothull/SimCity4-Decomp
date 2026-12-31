#ifndef SC4_CIGZPERSISTRESOURCEFACTORY_H
#define SC4_CIGZPERSISTRESOURCEFACTORY_H
// cIGZPersistResourceFactory (IID 0xA56B8F17): 7 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZPersistDBRecord;
class cIGZPersistResource;
class cIGZUnknown;

class cIGZPersistResourceFactory : public cIGZUnknown
{
public:
	virtual bool CreateInstance(uint32_t type, uint32_t riid, void **ppvObj, uint32_t unknown1, cIGZUnknown *unknown2) = 0;   // slot 4
	virtual bool CreateInstance(cIGZPersistDBRecord &record, uint32_t riid, void **ppvObj, uint32_t unknown1, cIGZUnknown *unknown2) = 0;   // slot 3
	virtual bool Read(cIGZPersistResource &resource, cIGZPersistDBRecord &record) = 0;
	virtual bool Write(const cIGZPersistResource &resource, cIGZPersistDBRecord &record) = 0;
};

#endif
