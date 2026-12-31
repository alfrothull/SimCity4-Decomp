#ifndef SC4_CISC4DISPATCHMANAGER_H
#define SC4_CISC4DISPATCHMANAGER_H
// cISC4DispatchManager: 23 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cISC4Automaton;
class cISC4DispatchSource;
class cISC4PylonOccupant;
class cISC4ViewObject3D;

class cISC4DispatchManager : public cIGZUnknown
{
public:
	class DispatchInfo;

	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool CanDispatch(int32_t type, float param_2, float param_3) = 0;
	virtual uint32_t Dispatch(int32_t type, float param_2, float param_3) = 0;
	virtual bool RevokeDispatchByID(uint32_t id) = 0;
	virtual bool RevokeDispatchByPylon(cISC4PylonOccupant *pPylon) = 0;
	virtual bool RevokeAllDispatches(int32_t type) = 0;
	virtual bool GetDispatchInfo(int32_t type, DispatchInfo &param_2) = 0;   // slot 10
	virtual uint32_t GetDispatchCount(int32_t type) = 0;
	virtual uint32_t GetDispatchIDArray(int32_t type, uint32_t *buffer, uint32_t &bufferSize) = 0;
	virtual void RegisterDispatchSource(cISC4DispatchSource *pSource) = 0;
	virtual void UnregisterDispatchSource(cISC4DispatchSource *pSource) = 0;
	virtual cISC4DispatchSource *GetDispatchSource(int32_t type) = 0;
	virtual bool BeginDispatchTool(int32_t type) = 0;
	virtual bool EndDispatchTool(int32_t type) = 0;
	virtual cISC4PylonOccupant *GetActivePylon() = 0;
	virtual void SetActivePylon(cISC4PylonOccupant *pPylon) = 0;
	virtual cISC4Automaton *GetAutomatonFromPylon(cISC4PylonOccupant *pPylon) = 0;   // slot 20
	virtual uint32_t GetAvailablePylonCount(int32_t type) = 0;
	virtual cISC4ViewObject3D *GetDispatchVehicleView() = 0;
};

#endif
