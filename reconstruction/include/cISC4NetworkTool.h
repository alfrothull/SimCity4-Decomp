#ifndef SC4_CISC4NETWORKTOOL_H
#define SC4_CISC4NETWORKTOOL_H
// cISC4NetworkTool: 51 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 6, 7, 9, 14, 18, 33, 46 is not the one of gzcom-dll: the program returns something else, or nothing.
#include <vector>
#include "gzcom.h"

class cIGZString;
class cISC4NetworkOccupant;
class cISC4NetworkToolUI;
struct NeighborConnectionInfo;
template <class T> struct SC4Point;
template <class T> struct SC4Rect;
class tPlacementParams;

class cISC4NetworkTool : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual void Reset() = 0;
	virtual uint8_t GetUITool(cISC4NetworkToolUI **outUi) = 0;
	virtual bool PlaceNetworkOccupants(uint32_t startX, uint32_t startZ, uint32_t endX, uint32_t endZ, uint32_t networkMask, cISC4NetworkTool *toolCallback, bool bUseWorldCache, int32_t networkType) = 0;
	virtual void PlaceNetworkOccupantById(int32_t x, int32_t z, uint32_t occupantId, bool bSelect, int32_t networkType) = 0;
	virtual bool OccupantExists(uint32_t x, uint32_t z, uint32_t networkMask, uint32_t &outOccupantId) = 0;
	virtual void UpdateOnZoneChange(SC4Rect<int32_t> rect, uint32_t unknown2) = 0;   // slot 10
	virtual void ForceReload() = 0;
	virtual void SetTraceFinal(bool enable) = 0;
	virtual void ClearFailureReason() = 0;
	virtual uint8_t GetFailureState() const = 0;
	virtual void GetFailureReasonString(cIGZString &outStr) const = 0;
	virtual void ClearCellPreviews() = 0;
	virtual void ClearOccupantHighlights() = 0;
	virtual bool DrawNetworkLine(const SC4Point<uint32_t> &start, const SC4Point<uint32_t> &end, bool useWorldCache, int32_t networkType) = 0;
	virtual void PlaceAllSegments(bool commit, bool previewOnly, bool allowDemolition, int32_t networkType) = 0;
	virtual int32_t GetCostOfSolution() const = 0;   // slot 20
	virtual void EnablePreviewUpdate(bool enable) = 0;
	virtual void SetAnchorPoints(const std::vector<SC4Point<uint32_t> > &points) = 0;
	virtual void GetDraggedCells(std::vector<SC4Point<uint32_t> > &outCells) const = 0;
	virtual void SetValidStepCount(uint32_t count) = 0;
	virtual uint32_t GetValidStepCount() const = 0;
	virtual uint32_t GetStraightStepCount() const = 0;
	virtual uint32_t GetTotalStepCount() const = 0;
	virtual bool IsRegularStep(uint32_t stepIndex) const = 0;
	virtual void GetLastValidPoint(SC4Point<uint32_t> &outPoint) const = 0;
	virtual bool GetPossibleBridges(std::vector<int32_t> &outBridgeInstanceIds) const = 0;   // slot 30
	virtual int32_t GetPreferredBridge() const = 0;
	virtual void SetPreferredBridge(int32_t bridgeId) = 0;
	virtual float GetBridgeAltitudeOverride() = 0;
	virtual void SetBridgeAltitudeOverride(float altitude) = 0;
	virtual void GetBridgeName(cIGZString &outStr, int32_t bridgeInstanceId) const = 0;
	virtual int32_t GetMajorBridge() const = 0;
	virtual bool GetMajorBridgeAltitude(float &outAltitude) const = 0;
	virtual bool GetMajorBridgeReferenceAltitude(float &outAltitude) const = 0;
	virtual bool IsMajorBridgeLandBridge() const = 0;
	virtual bool GetBridgeBitmapKey(int32_t bridgeId, uint32_t &outGroup, uint32_t &outInstance) const = 0;   // slot 40
	virtual bool GetPossibleNeighborConnection(NeighborConnectionInfo &outInfo) const = 0;
	virtual uint32_t ViewInputControlId() const = 0;
	virtual uint32_t CursorId() const = 0;
	virtual uint32_t DirectionalCursorBase() const = 0;
	virtual void PenWidth(int32_t &outWidthX, int32_t &outWidthZ) const = 0;
	virtual bool StopPickAtWater() const = 0;
	virtual uint32_t GetToolViewId() const = 0;
	virtual void GetPlacementParams(tPlacementParams &outParams) const = 0;
	virtual void QueryUserForPotentialIntersections() = 0;
	virtual void DestroyOccupantsAndResolve(const std::vector<cISC4NetworkOccupant *> &occupants) = 0;   // slot 50
};

#endif
