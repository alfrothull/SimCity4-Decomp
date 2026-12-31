#ifndef SC4_CISC4PYLONOCCUPANT_H
#define SC4_CISC4PYLONOCCUPANT_H
// cISC4PylonOccupant: 21 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZString;
class cIGZUnknown;
class cISC4Occupant;

class cISC4PylonOccupant : public cIGZUnknown
{
public:
	virtual cISC4Occupant *AsOccupant() = 0;   // slot 3
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual void SetUIState(uint32_t value) = 0;
	virtual uint32_t GetUIState() = 0;
	virtual void SetBitmapInfo(uint32_t textureIID, const cIGZString &mysimBitmapPath) = 0;
	virtual void SetDispatchType(int32_t value) = 0;
	virtual int32_t GetDispatchType() = 0;   // slot 10
	virtual void SetDispatchState(uint32_t value) = 0;
	virtual uint32_t GetDispatchState() = 0;
	virtual void SetCallNumber(uint16_t value) = 0;
	virtual uint16_t GetCallNumber() = 0;
	virtual void SetDragState(bool dragState) = 0;
	virtual bool GetDragState() = 0;
	virtual void SetSourceOccupant(cISC4Occupant *pOccupant) = 0;
	virtual cISC4Occupant *GetSourceOccupant() = 0;
	virtual void SetPylonOwner(cIGZUnknown *pOwner) = 0;
	virtual cIGZUnknown *GetPylonOwner() = 0;   // slot 20
};

#endif
