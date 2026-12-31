#include "cRZVariant.h"
#include "cIGZPersistResourceManager.h"

struct cGZPersistResourceKey { uint32_t type, group, instance; };

extern cIGZPersistResourceManager *DAT_00b43ca8_005FD920;

class cSCResProperty_005FD920 : public cIGZUnknown   // vtable 0x00AA6C10
{
public:
	virtual void vfn_0x0c_005FD920();
	virtual void vfn_0x10_005FD920(uint32_t);
	virtual cRZVariant &GetVariant();
	virtual cGZPersistResourceKey GetKey_005FD920();   // 0x005FD820

private:
	uint32_t refCount;
	cRZVariant variant;                       // +0x08, loaded on first use
};

#pragma code_seg(".text$005FD920")
cRZVariant &cSCResProperty_005FD920::GetVariant()
{
	if (variant.RefIGZUnknown() == 0)
	{
		cIGZPersistResourceManager *manager = DAT_00b43ca8_005FD920;
		cIGZUnknown *object;
		if (manager->GetResource(GetKey_005FD920(), 1, reinterpret_cast<void **>(&object), 0, 0))
		{
			variant.SetValUnknown(object);
			object->Release();
		}
	}
	return variant;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
