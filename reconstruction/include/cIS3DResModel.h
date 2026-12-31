#ifndef SC4_CIS3DRESMODEL_H
#define SC4_CIS3DRESMODEL_H
// cIS3DResModel (IID 0x9AD0E7E3): 9 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIS3DMeshAndMaterial;
class cIS3DModelInstance;
class cIS3DModelInstanceAnimated;
class cS3DAnimInfo;
class cS3DBoundingBox;
class cS3DModelData;

class cIS3DResModel : public cIGZUnknown
{
public:
	virtual const cS3DAnimInfo *GetAnimInfo() const = 0;   // slot 3
	virtual bool GetModelInstance(uint32_t, cIS3DModelInstance **) = 0;   // slot 5
	virtual bool GetModelInstance(uint32_t, cIS3DModelInstanceAnimated **) = 0;   // slot 4
	virtual bool GetMeshAndMaterial(uint32_t, cIS3DMeshAndMaterial **) = 0;
	virtual void GetModelBounds(cS3DBoundingBox &) const = 0;
	virtual bool GetModelFrame(uint32_t, cS3DModelData *) const = 0;
};

#endif
