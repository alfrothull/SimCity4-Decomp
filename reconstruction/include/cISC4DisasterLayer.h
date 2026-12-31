#ifndef SC4_CISC4DISASTERLAYER_H
#define SC4_CISC4DISASTERLAYER_H
// cISC4DisasterLayer: 19 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cISC4DisasterInstance;
class cISC4DisasterManager;
class cISC4Occupant;

class cISC4DisasterLayer : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool EnableDisasters(bool bToggle) = 0;
	virtual bool DisastersEnabled() = 0;
	virtual cISC4DisasterManager *GetDisasterManager(uint32_t dwDisasterType) = 0;
	virtual bool DisasterHasBegun(cISC4DisasterInstance *pDisaster) = 0;
	virtual bool DisasterHasEnded() = 0;
	virtual bool IsADisasterOngoing() = 0;   // slot 10
	virtual bool GoToNextDisaster() = 0;
	virtual bool GetMostRecentDisasterLocation(cISC4DisasterInstance *pDisaster, int32_t &nX, int32_t &nY) = 0;
	virtual bool RegisterDisasterLocation(cISC4DisasterInstance *pDisaster, int32_t nX, int32_t nY, cISC4Occupant *pOccupant, int32_t nUnknown, bool bTeleportCam) = 0;
	virtual bool UnregisterDisasterLocations(cISC4DisasterInstance *pDisaster) = 0;
	virtual bool UnregisterDisasterLocationByOccupant(cISC4DisasterInstance *pDisaster, cISC4Occupant *pOccupant) = 0;
	virtual int32_t GetDisasterLocationCount() = 0;
	virtual bool GetDisasterLocationByIndex(int32_t nIndex, cISC4DisasterInstance **ppDisaster, int32_t &nX, int32_t &nY) = 0;
	virtual int32_t GetDisasterCost() = 0;
};

#endif
