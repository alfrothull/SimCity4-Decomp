#ifndef SC4_CISTETERRAIN_H
#define SC4_CISTETERRAIN_H
// cISTETerrain: 91 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "cISTETerrainMap.h"

class cIGZPersistDBSegment;
class cISTETerrainView;
template <class T> struct SC4Point;
template <class T> struct SC4Rect;

class cISTETerrain : public cISTETerrainMap
{
public:
	class eHilightColorType;
	class tBrushParameters;
	class tUIElementsForBrush;

	virtual void DoPostCityInit() = 0;   // slot 40
	virtual bool SetTerrainType(int32_t unknown1) = 0;
	virtual int32_t TerrainType() = 0;
	virtual void CreateFlatAreas(bool unknown1) = 0;
	virtual bool CreateShoreCliffs(bool unknown1) = 0;
	virtual bool SetSeaLevel(float unknown1) = 0;
	virtual bool ChangeSeaLevel(bool unknown1) = 0;
	virtual float GetDefaultTerrainRaiseLowerAmount() const = 0;
	virtual void ChangeTerrainLevel(bool unknown1, float unknown2) = 0;
	virtual void SetAltitude(int32_t index, float unknown2) = 0;   // slot 50
	virtual void SetAltitudeAtVertex(int32_t x, int32_t z, float unknown3) = 0;
	virtual void SetAltitude(const SC4Rect<int32_t> &unknown1, float unknown2, bool unknown3, uint32_t unknown4) = 0;   // slot 49
	virtual void LockAltitude(const SC4Rect<int32_t> &unknown1, bool unknown2) = 0;
	virtual uint32_t NumberOfWaterVertices() const = 0;   // slot 54
	virtual uint32_t NumberOfWaterVertices(const SC4Rect<int32_t> &unknown1) = 0;   // slot 53
	virtual float GetSedimentValue(float x, float z) = 0;
	virtual void StartFlood() = 0;
	virtual bool ApplyBrush(uint32_t unknown1, tBrushParameters &unknown2) = 0;
	virtual bool GetBrushExemplarID(int32_t type, uint32_t &unknown2) = 0;
	virtual void BeginBrushScrub(uint32_t unknown1, uint32_t unknown2) = 0;   // 0x00747A30 pops 8 bytes
	virtual void EndBrushScrub(uint32_t unknown1, uint32_t unknown2) = 0;   // slot 60
	virtual float BrushRadius(uint32_t unknown1) const = 0;
	virtual int64_t GetCostPerBrushApplication(uint32_t unknown1) = 0;
	virtual bool GetUIElementsForBrush(uint32_t unknown1, tUIElementsForBrush &unknown2) const = 0;
	virtual void UpdateWaveProducers() = 0;
	virtual bool IsGoodWaveProducerLocation(float unknown1, float unknown2, float unknown3) const = 0;
	virtual cISTETerrainView *GetView() = 0;
	virtual void DoLighting(const SC4Rect<int32_t> &unknown1) = 0;
	virtual void RedisplayTerrain(bool unknown1, bool unknown2, const SC4Point<int32_t> &unknown3, const SC4Point<int32_t> &unknown4, uint32_t unknown5) = 0;   // slot 69
	virtual void RedisplayTerrain(bool unknown1, bool unknown2, const SC4Rect<int32_t> &unknown3, uint32_t unknown4) = 0;   // slot 68
	virtual bool IsTriangulationFlipped(uint32_t x, uint32_t z) = 0;   // slot 70
	virtual void HideTerrainCell(uint32_t x, uint32_t z, bool unknown3) = 0;
	virtual void HideEvenTriangle(uint32_t x, uint32_t z, bool unknown3) = 0;
	virtual void HideOddTriangle(uint32_t x, uint32_t z, bool unknown3) = 0;
	virtual bool IsEvenTriangleHidden(uint32_t x, uint32_t z) const = 0;
	virtual bool IsOddTriangleHidden(uint32_t x, uint32_t z) const = 0;
	virtual bool IsWholeCellHidden(uint32_t x, uint32_t z) const = 0;
	virtual bool IsPointHidden(float x, float z) const = 0;
	virtual void StartAccumulatingTextureUpdates() = 0;
	virtual void StopAccumulatingTextureUpdates() = 0;
	virtual bool IsAccumulatingTextureUpdates() = 0;   // slot 80
	virtual bool SetTerrainCellFlags(uint32_t cX, uint32_t cZ, uint32_t flags) = 0;
	virtual uint32_t GetTerrainCellFlags(uint32_t cX, uint32_t cZ) = 0;
	virtual bool GetWaterSurfaceDisplayState() = 0;
	virtual void SetWaterSurfaceDisplayState(bool unknown1) = 0;
	virtual bool GetPlumbingInfoDisplayState() = 0;
	virtual void SetPlumbingInfoDisplayState(bool unknown1) = 0;
	virtual void BeginLongTerrainOperation() = 0;
	virtual void EndLongTerrainOperation() = 0;
	virtual void ReconcileEdgesWithNeighboringCities(bool unknown1, bool unknown2, bool unknown3) = 0;
	virtual bool SaveObliterated(cIGZPersistDBSegment *unknown1) = 0;   // slot 90
};

#endif
