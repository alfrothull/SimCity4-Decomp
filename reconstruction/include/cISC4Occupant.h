#ifndef SC4_CISC4OCCUPANT_H
#define SC4_CISC4OCCUPANT_H
// cISC4Occupant (IID 0x26BB767E): 34 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 7, 8, 9, 10, 21, 28 is not the one of gzcom-dll: the program returns something else, or nothing.
// Open: the function in slots 11, 26, 30 may return nothing; the result here is the one of gzcom-dll.
#include <set>
#include "gzcom.h"

class cISC43DPlaceableObject;
class cISCPropertyHolder;
struct cS3DVector3;
template <class T> struct SC4Rect;

class cISC4Occupant : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool IsInitialized() = 0;
	virtual cISCPropertyHolder *AsPropertyHolder() = 0;
	virtual uint32_t GetType() = 0;
	virtual void GetPosition(cS3DVector3 *pVector) = 0;
	virtual void SetPosition(const cS3DVector3 *pVector) = 0;
	virtual void GetBoundingBox(cS3DVector3 *pTopLeftVec, cS3DVector3 *pBottomRightVec) = 0;   // slot 10
	virtual bool GetBoundingCityCells(SC4Rect<int32_t> &sRect) = 0;
	virtual uint32_t SetRemovalFlags(uint32_t dwFlags) = 0;
	virtual uint32_t UnsetRemovalFlags(uint32_t dwFlags) = 0;
	virtual bool CanRemove(uint32_t dwFlags) = 0;
	virtual bool PostOccupantMessage(uint32_t dwMessageID, uint32_t dwData) = 0;
	virtual uint32_t GetHighlight() = 0;
	virtual bool SetHighlight(uint32_t dwHighlight, bool bSendMessageNow) = 0;
	virtual uint8_t SetVisibility(bool bVisible, bool bSendMessage) = 0;
	virtual cISC43DPlaceableObject *GetPlaceableObject() = 0;
	virtual cISC43DPlaceableObject *GetOrCreatePlaceableObject() = 0;   // slot 20
	virtual void SetPlaceableObject(cISC43DPlaceableObject *pObject) = 0;
	virtual bool IsOccupantGroup(uint32_t dwGroup) = 0;
	virtual bool AddOccupantGroup(uint32_t dwGroup) = 0;
	virtual bool GetOccupantGroups(std::set<uint32_t> &sGroups) = 0;
	virtual bool GetOccupantManagerBBox(uint8_t *cBoxArray) = 0;
	virtual bool SetOccupantManagerBBox(uint8_t *cBoxArray) = 0;
	virtual bool GetLotTag(uint32_t &dwLotTag) = 0;
	virtual void SetLotTag(uint32_t dwLotTag) = 0;
	virtual uint32_t SetFlag(uint32_t dwFlags) = 0;
	virtual cISC4Occupant *SetAllFlags(uint32_t dwFlags) = 0;   // slot 30
	virtual uint32_t ClearFlag(uint32_t dwFlags) = 0;
	virtual bool IsFlagSet(uint32_t dwFlags) = 0;
	virtual uint32_t GetFlags() = 0;
};

#endif
