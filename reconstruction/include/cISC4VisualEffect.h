#ifndef SC4_CISC4VISUALEFFECT_H
#define SC4_CISC4VISUALEFFECT_H
// cISC4VisualEffect: 18 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// Not compared with the program: no vtable of a class that implements it is known.
#include "gzcom.h"

class cISC4ComponentEffect;
class cISC4Occupant;
struct cS3DTransform;
struct cS3DVector3;

class cISC4VisualEffect : public cIGZUnknown
{
public:
	class tParamType;
	class tTransitionType;
	virtual void Start(int32_t type) = 0;   // slot 3
	virtual void Stop(int32_t type) = 0;
	virtual bool IsStarted() const = 0;
	virtual bool IsStopping() const = 0;
	virtual void SetEffectTransform(const cS3DTransform &transform) = 0;
	virtual void SetSourceTransform(const cS3DTransform &transform) = 0;
	virtual bool SetModelFromOccupant(cISC4Occupant *pOccupant) = 0;
	virtual void SetFinishNotifyMessage(uint32_t messageType, uint32_t messageData) = 0;   // slot 10
	virtual bool SetVectorParams(int32_t paramType, const cS3DVector3 *data, int32_t dataCount) = 0;
	virtual bool SetFloatParams(int32_t paramType, const float *data, int32_t dataCount) = 0;
	virtual bool SetVoidParams(int32_t paramType, void **data, int32_t dataCount) = 0;
	virtual void GetEffectTransform(cS3DTransform &transform) = 0;
	virtual void GetSourceTransform(cS3DTransform &transform) = 0;
	virtual bool AddComponentEffect(cISC4ComponentEffect *pEffect, cS3DTransform *pLocalTransform) = 0;
	virtual bool CheckEffectFlag(int32_t flag) const = 0;
};

#endif
