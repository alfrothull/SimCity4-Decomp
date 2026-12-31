#ifndef SC4_CISC4DISASTERMANAGER_H
#define SC4_CISC4DISASTERMANAGER_H
// cISC4DisasterManager: 12 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// Open: the function in slot 3 may return nothing; the result here is the one of gzcom-dll.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <list>
#include "gzcom.h"

class cISC4DisasterInstance;

class cISC4DisasterManager : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual uint32_t GetID() = 0;
	virtual cISC4DisasterInstance *AttemptDisasterStart() = 0;   // slot 7
	virtual cISC4DisasterInstance *AttemptDisasterStart(int32_t nCellX, int32_t nCellZ) = 0;   // slot 6
	virtual bool AddInstanceToList(cISC4DisasterInstance *pInstance) = 0;
	virtual bool RemoveInstanceFromList(cISC4DisasterInstance *pInstance) = 0;
	virtual int32_t GetActiveInstanceCount() = 0;   // slot 10
	virtual const std::list<cISC4DisasterInstance *> *GetInstances() = 0;
};

#endif
