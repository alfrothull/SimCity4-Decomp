#ifndef SC4_CISC4OCCUPANTMANAGER_H
#define SC4_CISC4OCCUPANTMANAGER_H
// cISC4OccupantManager: 49 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18 is not the one of gzcom-dll: the program returns something else, or nothing.
// Open: the function in slot 19 may return nothing; the result here is the one of gzcom-dll.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <list>
#include "gzcom.h"

class cISC4Occupant;
class cISC4OccupantFilter;
template <class T> struct SC4Point;
class sOccupants;

class cISC4OccupantManager : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool SetCitySize(float fX, float fZ) = 0;
	virtual void GetOccupantManagerCellSizes(float &fX, float &fZ) = 0;
	virtual void GetWorldCellCount(int32_t &nX, int32_t &nZ) = 0;
	virtual void GetOccupantManagerCellCount(int32_t &nX, int32_t &nZ) = 0;
	virtual void GetOccupantManagerCellBounds(int32_t &nTL, int32_t &nTR, int32_t &nBL, int32_t &nBR) = 0;
	virtual void WorldCellToOccupantManagerCell(int32_t nX, int32_t nZ, int32_t &nManagerX, int32_t &nManagerZ) = 0;   // slot 10
	virtual void OccupantManagerCellToWorldCell(int32_t nX, int32_t nZ, int32_t &nWorldX, int32_t &nWorldZ) = 0;
	virtual void WorldCellToStandardCityCell(int32_t nX, int32_t nZ, int32_t &nCityX, int32_t &nCityZ) = 0;
	virtual void StandardCityCellToWorldCell(int32_t nX, int32_t nZ, int32_t &nWorldX, int32_t &nWorldZ) = 0;
	virtual void WorldCellToPosition(int32_t nX, int32_t nZ, float &fX, float &fZ) = 0;
	virtual void PositionToWorldCell(float fX, float fZ, int32_t &nX, int32_t &nZ) = 0;
	virtual void OccupantManagerCellToPosition(int32_t nX, int32_t nZ, float &fX, float &fZ) = 0;
	virtual void PositionToOccupantManagerCell(float fX, float fZ, int32_t &nX, int32_t &nZ) = 0;
	virtual void StandardCityCellToPosition(int32_t nX, int32_t nZ, float &fX, float &fZ) = 0;
	virtual bool PositionToStandardCityCell(float fX, float fZ, int32_t &nX, int32_t &nZ) = 0;
	virtual bool InsertOccupant(cISC4Occupant *pOccupant, uint32_t dwMsgData) = 0;   // slot 20
	virtual bool RemoveOccupant(cISC4Occupant *, bool bShutOccupantDown, uint32_t dwMsgData) = 0;
	virtual bool RemoveOccupants(int32_t dwUnknown, bool bShutOccupantsDown, uint32_t dwMsgData) = 0;   // slot 23
	virtual bool RemoveOccupants(cISC4OccupantFilter *pFilter, bool bShutOccupantsDown, uint32_t dwMsgData) = 0;   // slot 22
	virtual bool MoveOccupant(cISC4Occupant *pOccupant, bool bUnknown) = 0;
	virtual bool IsCellEmpty(int32_t nX, int32_t nZ) = 0;
	virtual int32_t GetBoundingCells(int32_t nUnknown1, int32_t nUnknown2, int32_t *nUnknown3[2], int32_t &nUnknown4) = 0;
	virtual bool FindOccupant(cISC4Occupant *pOccupant, bool bUnknown, int32_t *nX, int32_t *nZ) = 0;
	virtual bool GetFirstOccupantByPosition(cISC4Occupant *&ppOccupant, float fX, float fZ, uint32_t dwUnknown) = 0;   // slot 29
	virtual bool GetFirstOccupantByPosition(cISC4Occupant *&ppOccupant, float fX, float fZ, cISC4OccupantFilter *pFilter) = 0;   // slot 28
	virtual bool GetFirstOccupant(cISC4Occupant *&ppOccupant, int32_t nX, int32_t nZ, uint32_t dwUnknown) = 0;   // slot 31
	virtual bool GetFirstOccupant(cISC4Occupant *&ppOccupant, int32_t nX, int32_t nZ, cISC4OccupantFilter *pFilter) = 0;   // slot 30
	virtual bool GetFirstOccupantByStandardCityCell(cISC4Occupant *&ppOccupant, int32_t nX, int32_t nZ, uint32_t dwUnknown) = 0;   // slot 33
	virtual bool GetFirstOccupantByStandardCityCell(cISC4Occupant *&ppOccupant, int32_t nX, int32_t nZ, cISC4OccupantFilter *pFilter) = 0;   // slot 32
	virtual bool GetFirstOccupantByStandardCityCells(cISC4Occupant *&ppOccupant, const SC4Point<int32_t> const *northWestCell, SC4Point<int32_t> *southEastCell, uint32_t dwUnknown) = 0;   // slot 35
	virtual bool GetFirstOccupantByStandardCityCells(cISC4Occupant *&ppOccupant, const SC4Point<int32_t> const *northWestCell, SC4Point<int32_t> *southEastCell, cISC4OccupantFilter *pFilter) = 0;   // slot 34
	virtual bool GetOccupantsByBBox(std::list<cISC4Occupant *> &sOccupants, const float *fXCells, const float *fZCells, uint32_t dwType, uint32_t dwUnknown) = 0;   // slot 37
	virtual bool GetOccupantsByBBox(std::list<cISC4Occupant *> &sOccupants, const float *fXCells, const float *fZCells, cISC4OccupantFilter *pFilter, uint32_t dwUnknown) = 0;   // slot 36
	virtual bool GetOccupantsByOccupantManagerCells(std::list<cISC4Occupant *> &sOccupants, const int32_t *fXCells, const int32_t *fZCells, uint32_t dwType, uint32_t dwUnknown) = 0;   // slot 39
	virtual bool GetOccupantsByOccupantManagerCells(std::list<cISC4Occupant *> &sOccupants, const int32_t *fXCells, const int32_t *fZCells, cISC4OccupantFilter *pFilter, uint32_t dwUnknown) = 0;   // slot 38
	virtual bool GetOccupantsByStandardCityCells(std::list<cISC4Occupant *> &sOccupants, const SC4Point<int32_t> const *northWestCell, SC4Point<int32_t> *southEastCell, uint32_t dwType, uint32_t dwUnknown) = 0;   // slot 41
	virtual bool GetOccupantsByStandardCityCells(std::list<cISC4Occupant *> &sOccupants, const SC4Point<int32_t> const *northWestCell, SC4Point<int32_t> *southEastCell, cISC4OccupantFilter *pFilter, uint32_t dwUnknown) = 0;   // slot 40
	virtual bool IterateOccupantsByBBox(bool(*pfIterator)(cISC4Occupant *, void *), void *pData, const float *pfUnknown1, const float *pfUnknown2, uint32_t dwUnknown) = 0;   // slot 43
	virtual bool IterateOccupantsByBBox(bool(*pfIterator)(cISC4Occupant *, void *), void *pData, const float *pfUnknown1, const float *pfUnknown2, cISC4OccupantFilter *pFilter) = 0;   // slot 42
	virtual bool IterateOccupants(bool(*pfIterator)(cISC4Occupant *, void *), void *pData, const int32_t *pnUnknown1, const int32_t *pnUnknown2, uint32_t dwUnknown) = 0;   // slot 45
	virtual bool IterateOccupants(bool(*pfIterator)(cISC4Occupant *, void *), void *pData, const int32_t *pnUnknown1, const int32_t *pnUnknown2, cISC4OccupantFilter *pFilter) = 0;   // slot 44
	virtual bool IterateOccupantsByStandardCityCell(bool(*pfIterator)(cISC4Occupant *, void *), void *pData, const int32_t *pnUnknown1, const int32_t *pnUnknown2, uint32_t dwUnknown) = 0;   // slot 47
	virtual bool IterateOccupantsByStandardCityCell(bool(*pfIterator)(cISC4Occupant *, void *), void *pData, const int32_t *pnUnknown1, const int32_t *pnUnknown2, cISC4OccupantFilter *pFilter) = 0;   // slot 46
	virtual bool ReleaseOccupantList(std::list<cISC4Occupant *> &sList) = 0;
};

#endif
