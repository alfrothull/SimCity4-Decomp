#ifndef SC4_CIS3DTEXTUREBINDINGFACTORY_H
#define SC4_CIS3DTEXTUREBINDINGFACTORY_H
// cIS3DTextureBindingFactory (IID 0xFAC0E219): 19 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

struct cGZPersistResourceKey;
class cIGZGDriver;
class cIGZString;
class cS3DTextureBinding;
class cS3DTextureBindingInfo;
class cS3DTextureBufferInfo;

class cIS3DTextureBindingFactory : public cIGZUnknown
{
public:
	virtual bool SetGDriver(cIGZGDriver *pDriver) = 0;   // slot 3
	virtual bool GetBinding(const cGZPersistResourceKey &key, cS3DTextureBinding **ppBinding) = 0;   // slot 6
	virtual bool GetBinding(uint32_t iid, cS3DTextureBinding **ppBinding) = 0;   // slot 5
	virtual bool GetBinding(cS3DTextureBufferInfo *pInfo, cS3DTextureBinding **ppBinding) = 0;   // slot 4
	virtual void SetBindingImageData(cS3DTextureBinding *pBinding, cS3DTextureBufferInfo *pInfo) = 0;
	virtual void GetBindingInfo(cS3DTextureBinding *pBinding, cS3DTextureBindingInfo *pInfo) = 0;
	virtual void SetLodOffset(uint32_t offset) = 0;
	virtual void SetInternalTextureBitDepth(uint32_t bitDepth) = 0;   // slot 10
	virtual uint32_t GetResGroup() = 0;
	virtual void SetResGroup(uint32_t resGroup) = 0;
	virtual uint32_t GetFreePoolMax() = 0;
	virtual void SetFreePoolMax(uint32_t freePoolMax) = 0;
	virtual void FlushFreePool() = 0;
	virtual void FlushAll() = 0;
	virtual void GetStatsString(cIGZString &string) = 0;
	virtual void FreeBinding(cS3DTextureBinding *pTextureBinding) = 0;
};

#endif
