#ifndef SC4_CISC4NETWORKMANAGER_H
#define SC4_CISC4NETWORKMANAGER_H
// cISC4NetworkManager: 24 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include <list>
#include "gzcom.h"

class cISC4Lot;
class cISC4NetworkOccupant;
class cISC4NetworkTool;
class cISC4Occupant;
class cISC4OccupantFilter;
class cISC4OccupantManager;
template <class T> struct SC4Point;

class cISC4NetworkManager : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cISC4NetworkTool *GetNetworkTool(int32_t nNetworkType, bool bCreateUnique) = 0;
	virtual bool DestroyNetworkOccupants(const std::list<cISC4Occupant *> &sOccupants) = 0;
	virtual void QueueRemovals(bool bShouldQueue) = 0;
	virtual bool RemoveOrReplaceOccupant(cISC4NetworkTool *pTool, cISC4Occupant *pOccupant, bool &bUnknownOut) = 0;
	virtual bool IsOccupantSubwayStation(cISC4Occupant *pOccupant) = 0;
	virtual bool FindPipeOccupant(void *pPipeTool, int32_t nUnknown, void *ppPipeOccupant) = 0;   // slot 10
	virtual bool FindPipeConnectionOccupant(void *pPipeTool, int32_t nUnknown, void *ppPipeConnOccupant) = 0;
	virtual bool GetAllIntersectionPieces(cISC4NetworkOccupant *pOccupant, std::list<cISC4Occupant *> &sList, cISC4OccupantManager *pManager, cISC4NetworkOccupant *pUnknown) = 0;
	virtual uint32_t MapPreviewTexture(uint32_t dwUnknown1, uint8_t &cUnknown) = 0;
	virtual uint32_t MapShadowTexture(uint32_t dwUnknown1, uint8_t &cUnknown, uint32_t dwUnknown2, uint32_t dwUnknown3) = 0;
	virtual uint32_t MapPath(uint32_t dwUnknown1) = 0;
	virtual bool RegisterConstructionCrew(void *pConstructionCrew) = 0;
	virtual bool UnregisterConstructionCrew(void *pConstructionCrew) = 0;
	virtual cISC4OccupantFilter *GetWaterOccupantFilter() = 0;
	virtual cISC4OccupantFilter *GetSubwayOccupantFilter() = 0;
	virtual bool CreateConnectionNode(cISC4Occupant *&pOccupant, int32_t nNetworkType, const SC4Point<int32_t> &sPoint, uint32_t dwUnknown1, uint32_t dwUnknown2, uint32_t dwUnknown3, uint8_t cUnknown) = 0;   // slot 20
	virtual bool AutoconnectLotNodes(cISC4Lot *pLot, const std::list<cISC4Occupant *> &sNodes) = 0;
	virtual const char *GetEnglishNetworkName(int32_t nNetworkType) = 0;
	virtual bool AddToRetrofitList(cISC4NetworkOccupant *pOccupant) = 0;
};

#endif
