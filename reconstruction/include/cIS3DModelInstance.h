#ifndef SC4_CIS3DMODELINSTANCE_H
#define SC4_CIS3DMODELINSTANCE_H
// cIS3DModelInstance (IID 0x26A68449): 19 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZUnknown;
class cIS3DResModel;
class cS3DBoundingBox;
struct cS3DTransform;
class cSC4PickContext;
class SC4DrawAttributes;
class SC4DrawContext;

class cIS3DModelInstance : public cIGZUnknown
{
public:
	virtual cIGZUnknown *GetOwner() = 0;   // slot 3
	virtual void SetOwner(cIGZUnknown *) = 0;
	virtual void *GetCustomData() = 0;
	virtual void SetCustomData(void *) = 0;
	virtual void GetBounds(cS3DBoundingBox &) = 0;
	virtual void GetWorldBounds(cS3DBoundingBox &) = 0;
	virtual void GetTransform(cS3DTransform &) = 0;
	virtual void SetTransform(const cS3DTransform &) = 0;   // slot 10
	virtual bool Pick(cSC4PickContext *) = 0;
	virtual bool Draw(SC4DrawContext *, bool) = 0;
	virtual int16_t GetProperties() = 0;
	virtual void SetProperties(int16_t) = 0;
	virtual SC4DrawAttributes GetDrawAttributes() const = 0;
	virtual void SetDrawAttributes(SC4DrawAttributes &) = 0;
	virtual void GetSortValue(uint32_t &) const = 0;
	virtual cIS3DResModel *GetResModel() const = 0;
};

#endif
