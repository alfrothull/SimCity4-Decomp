#ifndef SC4_CISC4LIGHTINGMANAGER_H
#define SC4_CISC4LIGHTINGMANAGER_H
// cISC4LightingManager: 29 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIS3DModelInstance;
class cISCPropertyHolder;
struct cRZRect;
class cS3DBoundingBox;
struct cS3DMatrix3;
class cS3DMatrix4;
struct cS3DTransform;
struct cS3DVector2;
struct cS3DVector3;

class cISC4LightingManager : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual float GetTimeOfDay() const = 0;
	virtual bool SetTimeOfDay(float time) = 0;
	virtual void SetLightingTint(const cS3DVector3 &, float) = 0;
	virtual void ResetLightingTint() = 0;
	virtual bool IsNight() const = 0;
	virtual void GetGlobalLight(cS3DVector3 &outLight) const = 0;   // slot 10
	virtual bool GetModelLight(cIS3DModelInstance *modelInstance, cS3DVector3 &outLight) const = 0;
	virtual void GetTerrainLighting(const cS3DVector3 &position, unsigned char &outR, unsigned char &outG, unsigned char &outB) const = 0;
	virtual void GetShadowDirection(cS3DVector3 &outDirection) const = 0;
	virtual void GetShadowParams(float &outUnknown, float &outShadowThreshold, cS3DVector3 &outColor) const = 0;
	virtual float GetShadowStrengthFromLocation(cS3DVector2 &location) const = 0;
	virtual void GetDecalShadowParams(cISCPropertyHolder *propertyHolder, uint32_t &outShadowTextureId, float &outShadowStrength, float &outShadowThreshold, float &outShadowSize, cS3DVector2 &outShadowOffset, cS3DVector3 &outShadowColor) const = 0;
	virtual bool CalcShadowProjection(int32_t pointCount, const cS3DVector3 *points, const cS3DVector2 *shadowUV, const cS3DTransform &objectTransform, cS3DMatrix4 &outMatrix) const = 0;
	virtual bool CalcShadowTerrainRect(int32_t pointCount, const cS3DVector3 *points, const cS3DBoundingBox &shadowBox, cRZRect &outRect) = 0;
	virtual cS3DVector3 GetColor() const = 0;   // slot 24
	virtual cS3DVector3 GetColor(const cS3DVector3 &normal) const = 0;   // slot 23
	virtual cS3DVector3 GetColor(const cS3DVector3 &normal, const cS3DVector3 &position) const = 0;   // slot 22
	virtual void GetColor(unsigned char &outR, unsigned char &outG, unsigned char &outB) const = 0;   // slot 21
	virtual void GetColor(const cS3DVector3 &normal, unsigned char &outR, unsigned char &outG, unsigned char &outB) const = 0;   // slot 20
	virtual void GetColor(const cS3DVector3 &position, const cS3DVector3 &normal, unsigned char &outR, unsigned char &outG, unsigned char &outB) const = 0;   // slot 19
	virtual void GetTerrainColor(const cS3DVector3 &position, const cS3DVector3 &normal, unsigned char &outR, unsigned char &outG, unsigned char &outB) const = 0;
	virtual void GetTerrainColorFloor(const cS3DVector3 &position, const cS3DVector3 &normal, unsigned char &outR, unsigned char &outG, unsigned char &outB) const = 0;
	virtual void GetVertexColors(int32_t vertexCount, const cS3DVector3 *vertexNormals, int32_t normalStride, unsigned char *outColors, int32_t colorStride, const cS3DMatrix3 &normalToLightFrame) const = 0;
	virtual void GetTerrainVertexColors(int32_t tileX, int32_t tileZ, int32_t vertexCount, const cS3DVector3 *vertexNormals, int32_t normalStride, unsigned char *outVertexColors, int32_t colorStride) const = 0;
};

#endif
