#ifndef SC4_CISC4PROPMANAGER_H
#define SC4_CISC4PROPMANAGER_H
// cISC4PropManager: 40 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <list>
#include <vector>
#include "gzcom.h"
#include "cISC4PropOccupant.h"

struct cGZPersistResourceKey;
class cIGZString;
class cISC4Lot;
class cISC4Occupant;
struct cS3DVector3;
template <class T> struct SC4Rect;

class cISC4PropManager : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual void GetAllPropTypes(std::vector<uint32_t> &param_1) = 0;
	virtual void GetAllPropFamilyTypes(std::vector<uint32_t> &param_1) = 0;
	virtual bool GetPropKeyFromType(uint32_t propID, cGZPersistResourceKey &key) = 0;
	virtual bool IsPropTypeValid(uint32_t propID) = 0;
	virtual uint32_t GetPropTypesByFamily(std::vector<uint32_t> &vector, uint32_t propFamily) = 0;
	virtual bool IsPropInFamily(uint32_t propID, uint32_t familyType) = 0;   // slot 10
	virtual bool IsPropFamilyTypeValid(uint32_t propFamily) = 0;
	virtual cIGZString *GetPropName(uint32_t propID) const = 0;
	virtual cISC4PropOccupant::PropProfile &GetPropProfile(uint32_t propID) const = 0;
	virtual cISC4PropOccupant::PropProfile *GetPropProfilePtr(uint32_t propID) const = 0;
	virtual bool CreateProp(uint32_t param_1, cISC4PropOccupant *&prop) = 0;
	virtual bool CreateGenericProp(const cGZPersistResourceKey &key, cISC4PropOccupant *&prop) = 0;
	virtual bool GetCityProps(std::list<cISC4Occupant *> &list, const SC4Rect<int32_t> &rect) = 0;   // slot 18
	virtual bool GetCityProps(std::list<cISC4Occupant *> &list, const SC4Rect<float> &rect) = 0;   // slot 17
	virtual bool AddCityProp(uint32_t propID, const cS3DVector3 &position, int32_t orientation) = 0;   // slot 20
	virtual bool AddCityProp(cISC4Occupant *pOccupant) = 0;   // slot 19
	virtual bool RemoveCityProps(const SC4Rect<int32_t> &rect) = 0;   // slot 22
	virtual bool RemoveCityProps(const SC4Rect<float> &rect) = 0;   // slot 21
	virtual bool GetLotProps(std::list<cISC4Occupant *> &list, cISC4Lot *pLot) = 0;   // slot 24
	virtual bool GetLotProps(std::list<cISC4Occupant *> &list, int32_t x, int32_t z) = 0;   // slot 23
	virtual cISC4Occupant *AddLotProp(uint32_t propID, const cS3DVector3 &position, int32_t orientation) = 0;   // slot 26
	virtual bool AddLotProp(cISC4Lot *pLot, cISC4Occupant *pOccupant) = 0;   // slot 25
	virtual bool RemoveLotProps(cISC4Lot *pLot) = 0;   // slot 28
	virtual bool RemoveLotProps(int32_t x, int32_t z) = 0;   // slot 27
	virtual bool RemovePropA(cISC4Occupant *pOccupant) = 0;
	virtual bool GetStreetProps(std::list<cISC4Occupant *> &list, int32_t x, int32_t z) = 0;   // slot 31
	virtual bool GetStreetProps(std::list<cISC4Occupant *> &list, const SC4Rect<int32_t> &rect) = 0;   // slot 30
	virtual cISC4Occupant *AddStreetProp(uint32_t propID, const cS3DVector3 &position, int32_t orientation) = 0;
	virtual void RemoveStreetPropsFromTile(int32_t x, int32_t z) = 0;
	virtual bool GetBuildingProps(std::list<cISC4Occupant *> &list, cISC4Occupant *pBuildingOccupant) = 0;   // slot 35
	virtual bool GetBuildingProps(std::list<cISC4Occupant *> &list, int32_t x, int32_t z) = 0;   // slot 34
	virtual bool AddBuildingProp(cISC4Occupant *pBuildingOccupant, cISC4Occupant *pPropOccupant) = 0;
	virtual bool RemoveBuildingProps(cISC4Occupant *pBuildingOccupant) = 0;   // slot 38
	virtual bool RemoveBuildingProps(int32_t x, int32_t z) = 0;   // slot 37
	virtual bool RemoveBuildingProp(cISC4Occupant *pBuildingOccupant, cISC4Occupant *pPropOccupant) = 0;
};

#endif
