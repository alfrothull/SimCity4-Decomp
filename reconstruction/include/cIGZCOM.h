#ifndef SC4_CIGZCOM_H
#define SC4_CIGZCOM_H
// cIGZCOM: 14 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cGZCOMLibrary;
class cIGZCOMLibrary;
class cIGZFramework;
class cIGZString;
class cIGZSystemService;

class cIGZCOM : public cIGZUnknown
{
public:
	typedef bool(*GZCOMLibraryIterationFunction)(cGZCOMLibrary *, void *);

	virtual bool GetClassObject(uint32_t clsid, uint32_t iid, void **ppvObj) = 0;   // slot 3
	virtual cIGZFramework *FrameWork() = 0;
	virtual bool AddLibrary(const cIGZString &sPath) = 0;
	virtual void FreeUnusedLibraries() = 0;
	virtual bool CreateGuid(uint32_t *pGuid) = 0;
	virtual bool CreateGuids(uint32_t pGuidArray[], uint32_t nCount) = 0;
	virtual bool RealInit() = 0;
	virtual void RealShutdown() = 0;   // slot 10
	virtual cIGZSystemService *SetServiceRunning(bool bRunning) = 0;
	virtual uint32_t EnumerateLibraries(cIGZCOMLibrary *pLibraries[], uint32_t &nCount) = 0;   // slot 13
	virtual void EnumerateLibraries(GZCOMLibraryIterationFunction iterationFunction, void *pContext) = 0;   // slot 12
};

#endif

