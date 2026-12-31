#ifndef SC4_CISC4VIEW3DWIN_H
#define SC4_CISC4VIEW3DWIN_H
// cISC4View3DWin (IID 0xFA47B3F9): 61 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 8, 9, 10, 14, 15, 16, 17, 20, 45, 46, 53, 54 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZCommandParameterSet;
class cIGZString;
class cIGZUnknown;
class cIGZWin;
class cIGZWinKeyAccelerator;
class cISC43DRender;
class cISC4Occupant;
class cISC4ViewInputControl;
class cISC4ViewManager;
struct cS3DVector3;
class cSC4ViewFilterInformation;
class cSC4ViewLevelInformation;

class cISC4View3DWin : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
	virtual cISC43DRender *GetRenderer() = 0;
	virtual cIGZUnknown *GetModelMaker() = 0;
	virtual cISC4ViewManager *GetViewManager() = 0;
	virtual bool ProcessCommand(uint32_t dwCommandID, cIGZCommandParameterSet &, cIGZCommandParameterSet &) = 0;
	virtual bool SetZoom(int32_t nZoomLevel) = 0;
	virtual bool ZoomIn() = 0;
	virtual bool ZoomOut() = 0;   // slot 10
	virtual bool SetZoomLimits(int32_t nLower, int32_t nUpper) = 0;
	virtual bool CanZoomIn() = 0;
	virtual bool CanZoomOut() = 0;
	virtual bool SetRotation(int32_t nOrientation) = 0;
	virtual bool RotateLeft() = 0;
	virtual bool RotateRight() = 0;
	virtual bool SetZoomAndRotation(int32_t nZoom, int32_t nRotation) = 0;
	virtual bool GetCurrentViewFilterInfo(cSC4ViewFilterInformation &sInfo) = 0;
	virtual bool SetCurrentViewFilterInfo(cSC4ViewFilterInformation &sInfo) = 0;
	virtual void GetCurrentViewLevelInfo(cSC4ViewLevelInformation &sInfo) = 0;   // slot 20
	virtual bool SetCurrentViewLevelInfo(cSC4ViewLevelInformation &sInfo) = 0;
	virtual int32_t GetCurrentViewLevel() = 0;
	virtual bool SetCurrentViewLevel(uint32_t nLevel) = 0;
	virtual cISC4ViewInputControl *GetCurrentViewInputControl() = 0;
	virtual bool SetCurrentViewInputControl(cISC4ViewInputControl *pControl, int32_t sOperation) = 0;
	virtual bool RemoveCurrentViewInputControl(bool suppressPreviousControlRestore) = 0;
	virtual bool RemoveAllViewInputControls(bool suppressPreviousControlRestore) = 0;
	virtual bool AddPersistentViewInputControl(cISC4ViewInputControl *pControl) = 0;
	virtual bool RemovePersistentViewInputControl(cISC4ViewInputControl *pControl) = 0;
	virtual bool RemoveAllPersistentViewInputControls() = 0;   // slot 30
	virtual cIGZWinKeyAccelerator *GetKeyAccelerator() = 0;
	virtual bool SetKeyAccelerator(cIGZWinKeyAccelerator *pAccelerator) = 0;
	virtual void SetScrolling(bool bScrolling, float angle, float speed) = 0;
	virtual bool ScrollStop() = 0;
	virtual bool KillKeyboardScrolling() = 0;
	virtual bool PickTerrain(int32_t screenX, int32_t screenZ, float *pWorldCoordsOut, bool bUnknownFlag) = 0;
	virtual bool PickOccupant(int32_t screenX, int32_t screenZ, cISC4Occupant *&pOccupantOut) = 0;
	virtual void DisplayTerrainPickDebugString(int32_t, int32_t) = 0;
	virtual bool GetTerrainQueryEnabled() = 0;
	virtual bool SetCursorText(uint32_t cursorId, uint32_t priority, const cIGZString *title, const cIGZString *body, int32_t icon) = 0;   // slot 40
	virtual bool ClearCursorText(uint32_t cursorId) = 0;
	virtual bool SetCostIndicator(uint32_t) = 0;   // slot 43
	virtual bool SetCostIndicator(uint32_t, uint32_t) = 0;   // slot 42
	virtual bool ClearCostIndicator(bool) = 0;
	virtual void SetErrorReportString(const char *) = 0;
	virtual uint8_t GetGlobalEffectTriggerState(uint32_t) = 0;
	virtual int32_t AssertGlobalEffectTrigger(uint32_t) = 0;
	virtual int32_t RetractGlobalEffectTrigger(uint32_t) = 0;
	virtual int32_t GetCoverageHelper() = 0;
	virtual bool SetCursorTextPosition3D(const cS3DVector3 &) = 0;   // slot 50
	virtual uint32_t GetLastSelectedBuilding() = 0;
	virtual uint32_t GetLastSelectedLot() = 0;
	virtual void SetLastSelectedBuilding(uint32_t) = 0;
	virtual void SetLastSelectedLot(uint32_t) = 0;
	virtual bool MinimizeUI(bool) = 0;
	virtual bool ShowMissionStatusPanel(uint32_t) = 0;
	virtual bool HideMissionStatusPanel() = 0;
	virtual bool UpdateMissionStatusPanel() = 0;
	virtual bool CloseSecondaryMenu() = 0;
	virtual void CloseTertiaryMenu() = 0;   // slot 60
};

#endif
