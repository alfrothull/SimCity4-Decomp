#ifndef SC4_CIGZAPP_H
#define SC4_CIGZAPP_H
// cIGZApp: 15 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZFrameWork;
class cIGZSystemService;

class cIGZApp : public cIGZUnknown
{
public:
	virtual cIGZSystemService *AsIGZSystemService() = 0;   // slot 3
	virtual bool AddApplicationService(cIGZSystemService *pService) = 0;
	virtual const char *ModuleName() = 0;
	virtual bool PreFrameWorkInit() = 0;
	virtual bool PostFrameWorkInit() = 0;
	virtual bool GZRun() = 0;
	virtual bool PreFrameWorkShutdown() = 0;
	virtual cIGZFrameWork *FrameWork() = 0;   // slot 10
	virtual void AddDynamicLibrariesHere() = 0;
	virtual void AddCOMDirectorsHere() = 0;
	virtual void AddApplicationServicesHere() = 0;
	virtual bool LoadRegistry() = 0;
};

#endif
