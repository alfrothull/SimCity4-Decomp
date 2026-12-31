#ifndef SC4_CISC4LOTMANAGER_H
#define SC4_CISC4LOTMANAGER_H
// cISC4LotManager: 28 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 11 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <list>
#include "gzcom.h"

class cISC4Lot;
class cISC4LotConfiguration;
class cISC4Occupant;
template <class T> class cISC4SimGrid;
struct cS3DVector3;
template <class T> struct SC4Rect;
class sLotCells;
class sRect;

class cISC4LotManager : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cISC4Lot *GetLot(int32_t nCellX, int32_t nCellZ, bool bUnknown) = 0;   // slot 6
	virtual cISC4Lot *GetLot(const cS3DVector3 &sPoint) = 0;   // slot 5
	virtual bool GetLotsInCellRect(std::list<cISC4Lot *> &sLotList, int32_t nTopLeftCellX, int32_t nTopLeftCellZ, int32_t nBottomRightCellX, int32_t nBottomRightCellZ, bool bUnknown) = 0;
	virtual bool GetLotsSurroundingLot(const cISC4Lot *pLot, std::list<cISC4Lot *> &sList, int32_t nFlags) = 0;   // slot 9
	virtual bool GetLotsSurroundingLot(int32_t nCellX, int32_t nCellZ, std::list<cISC4Lot *> &sList, int32_t nFlags) = 0;   // slot 8
	virtual bool GetLotsSurroundingRect(const SC4Rect<int32_t> &sRect, std::list<cISC4Lot *> &sList, int32_t nFlags) = 0;   // slot 10
	virtual void GetVerticesAtEdgeOfLot(const SC4Rect<int32_t> &sLotCells, int32_t nFlags, SC4Rect<int32_t> &sVertices) = 0;
	virtual bool GetNeighborCellsAtEdgeOfLot(const SC4Rect<int32_t> &sLotCells, int32_t nFlags, SC4Rect<int32_t> &sCells) = 0;
	virtual cISC4Lot *GetRandomLot() = 0;
	virtual cISC4Lot *GetOccupantLot(cISC4Occupant *pOccupant) = 0;
	virtual void *GetSafeLotIterator() = 0;
	virtual int32_t GetLotCount() = 0;
	virtual int32_t GetLotSavvyTerrainVertexAltitude(int32_t nPointX, int32_t nPointY, cISC4Lot *pLot, bool &bSucceeded) = 0;
	virtual int32_t GetLotSavvyTerrainAltitude(float fPointX, float fPointY, bool &bSucceeded) = 0;
	virtual int32_t GetLotSavvyCellAltitude(int32_t nCellX, int32_t nCellZ, bool &bSucceeded) = 0;
	virtual int32_t CanCreateLot(int32_t nTopLeftCellX, int32_t nTopLeftCellZ, int32_t nLotWidth, int32_t nLotHeight, bool bZoneNotNeeded, bool bIgnoreConfig, cISC4LotConfiguration *pConfig) = 0;   // slot 20
	virtual int32_t CanCreatePloppedLot(SC4Rect<int32_t> sBounds, int32_t nUnknown, cISC4LotConfiguration *pConfig) = 0;
	virtual bool CreateLotIfPossible(int32_t nTopLeftCellX, int32_t nTopLeftCellZ, int32_t nLotWidth, int32_t nLotHeight, int32_t nFacing, cISC4Lot **ppLot, bool bZoneNotNeeded, bool bIgnoreConfig, cISC4LotConfiguration *pConfig) = 0;   // 0x00730A80 pops 36 bytes: gzcom-dll lacks the pointer to the new lot
	virtual bool CreateLot(int32_t nTopLeftCellX, int32_t nTopLeftCellZ, int32_t nLotWidth, int32_t nLotHeight, int32_t nFacing, cISC4Lot *&pLot) = 0;
	virtual bool DeleteLot(cISC4Lot *pLot) = 0;
	virtual bool DeleteLots(int32_t nTopLeftCellX, int32_t nTopLeftCellZ, int32_t nBottomRightCellX, int32_t nBottomRightCellZ) = 0;
	virtual bool GetLotVertexAltitudeAdjustmentRange(int32_t nCellX, int32_t nCellZ, float &fRangeX, float &fRangeY) = 0;
	virtual cISC4SimGrid<short> *GetMaximumCapacityGrid() = 0;
};

#endif
