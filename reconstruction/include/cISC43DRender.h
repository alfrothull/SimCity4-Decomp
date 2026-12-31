#ifndef SC4_CISC43DRENDER_H
#define SC4_CISC43DRENDER_H
// cISC43DRender: 75 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 5, 11, 12, 13, 17, 24, 25, 26, 45, 46 is not the one of gzcom-dll: the program returns something else, or nothing.
// Open: the function in slots 51, 55, 57, 58 may return nothing; the result here is the one of gzcom-dll.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZBuffer;
class cIGZGDriver;
class cIGZGraphicSystem2;
class cIGZString;
class cIS3DModelInstance;
class cISC4LightingManager;
class cISC4OccupantFilter;
class cISC4ViewObject3D;
struct cRZRect;
class cS3DBoundingBox;
class cS3DCamera;
struct cS3DVector2;
class cSC4CameraControl;
class cSC4ShakeDescription;
class SC43DGridElement;

class cISC43DRender : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual void SetMapScaleFactor(int32_t) = 0;
	virtual bool SetGraphicSystem(cIGZGraphicSystem2 *) = 0;
	virtual bool SetGDriver(cIGZGDriver *) = 0;
	virtual void *GetViewUtilities() = 0;
	virtual cISC4LightingManager *GetLightingManager() = 0;
	virtual void *GetDrawContext() = 0;   // slot 10
	virtual void GetViewportSize(uint32_t &nX, uint32_t &nZ) = 0;
	virtual void SetViewportSize(uint32_t nX, uint32_t nZ) = 0;
	virtual void SetSubpixelImageBias(float, float) = 0;
	virtual cS3DCamera *GetCamera() = 0;
	virtual bool SetCamera(cS3DCamera *pCamera) = 0;
	virtual cSC4CameraControl *GetCameraControl() = 0;
	virtual void SetCameraControl(cSC4CameraControl *pControl) = 0;
	virtual void *GetProjectionMatrixEntries() = 0;
	virtual void *GetViewMatrixEntities() = 0;
	virtual bool ForceFullRedraw() = 0;   // slot 20
	virtual bool Draw() = 0;
	virtual bool TakeSnapshot(cIGZBuffer **, bool) = 0;   // slot 23
	virtual bool TakeSnapshot(cIGZString &, bool) = 0;   // slot 22
	virtual void Set3DCameraView() = 0;
	virtual void Set2DCameraView() = 0;
	virtual void SetUICameraView() = 0;
	virtual bool IsModelInserted(cIS3DModelInstance *pModel) = 0;
	virtual bool InsertModel(cIS3DModelInstance *pModel) = 0;
	virtual bool RemoveModel(cIS3DModelInstance *pModel) = 0;
	virtual bool MoveModel(cIS3DModelInstance *pModel) = 0;   // slot 30
	virtual bool ChangeModel(cIS3DModelInstance *pModel, int32_t) = 0;
	virtual bool AddViewObject(cISC4ViewObject3D *, int32_t, uint32_t) = 0;
	virtual bool RemoveViewObject(cISC4ViewObject3D *) = 0;
	virtual bool FindViewObject(cISC4ViewObject3D *) = 0;
	virtual bool SetZoom(int32_t nZoomLevel) = 0;
	virtual bool ZoomIn() = 0;
	virtual bool ZoomOut() = 0;
	virtual bool SetRotation(int32_t nRotation) = 0;
	virtual bool RotateLeft() = 0;
	virtual bool RotateRight() = 0;   // slot 40
	virtual bool SetZoomAndRotation(int32_t nZoom, int32_t nRotation) = 0;
	virtual bool StartScreenShake(float fIntensityX, float fIntensityZ) = 0;   // slot 43
	virtual bool StartScreenShake(const cSC4ShakeDescription &, const cS3DVector2 *) = 0;   // slot 42
	virtual bool StopScreenShake(uint32_t nFadeTime) = 0;
	virtual void GetShakeOffsets(float &fX, float &fZ) = 0;
	virtual void SetViewportClearColor(const float *) = 0;
	virtual bool ClearViewport(bool) = 0;
	virtual bool ClearViewportWithSolidColor(const float *, bool, bool) = 0;
	virtual bool DrawViewportRectangle(const cRZRect &, const float *, bool, bool) = 0;
	virtual bool DrawTexturedViewportRectangle(const cRZRect &, uint32_t, float, bool, bool) = 0;   // slot 50
	virtual bool EnableBackgroundPicture(bool bEnable) = 0;
	virtual uint32_t GetBackgroundPicture(bool *bEnabled) = 0;
	virtual bool SetBackgroundPicture(cIGZBuffer *, bool) = 0;   // slot 54
	virtual bool SetBackgroundPicture(uint32_t, int32_t, int32_t, bool) = 0;   // slot 53
	virtual bool EnableTransparentBackground(bool) = 0;
	virtual bool GetBackingStoreEnabled() = 0;
	virtual bool SetBackingStoreEnabled(bool bEnabled) = 0;
	virtual bool BorrowRenderSystem() = 0;
	virtual bool ReturnRenderSystem() = 0;
	virtual bool PickTerrain(const float *, const float *, float *, bool, bool) = 0;   // slot 61
	virtual bool PickTerrain(int32_t, int32_t, float *, bool, bool) = 0;   // slot 60
	virtual bool PickTerrainAlways(const float *, const float *, float *, bool) = 0;   // slot 63
	virtual bool PickTerrainAlways(int32_t, int32_t, float *, bool) = 0;   // slot 62
	virtual bool Pick(int32_t, int32_t, cISC4OccupantFilter *, cIS3DModelInstance *&) = 0;   // slot 65
	virtual bool Pick(int32_t, int32_t, const float *, const float *, cISC4OccupantFilter *, cIS3DModelInstance *&) = 0;   // slot 64
	virtual bool GetModelsInVolume(const cS3DBoundingBox &, cIS3DModelInstance **, uint32_t &) = 0;
	virtual bool IsModelVisible(cIS3DModelInstance *, int32_t nFrustumType) = 0;   // slot 68
	virtual bool IsModelVisible(SC43DGridElement *, int32_t nFrustumType) = 0;   // slot 67
	virtual bool GetViewFogEnabled() = 0;
	virtual bool SetViewFogEnabled(bool bEnabled) = 0;   // slot 70
	virtual bool GetLightingEnabled() = 0;
	virtual bool SetLightingEnabled(bool bEnabled) = 0;
	virtual bool GetStatsString1(cIGZString &sDataOut) = 0;
	virtual bool GetStatsString2(cIGZString &sDataOut) = 0;
};

#endif
