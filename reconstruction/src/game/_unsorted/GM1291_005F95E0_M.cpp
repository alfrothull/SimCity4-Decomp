//@@block 005F95E0
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"
struct cISCProperty
{
	virtual void s0();
	int value;     // +4
};
extern cIGZPersistResourceManager *DAT_00b43ca8;
#pragma code_seg(".text$005F95E0")
int *SC4GetExemplarProperty(uint32_t group, uint32_t instance, uint32_t id)
{
	cIGZPersistResourceManager *rm = DAT_00b43ca8;
	cGZPersistResourceKey key(0x6534284a, group, instance);
	cRZAutoRefCount<cISCResExemplar> ex;
	if (rm->GetResource(key, 0xa52160f5, (void **)&ex.p, 0, 0))
	{
		cISCProperty *prop = ex->AsISCPropertyHolder()->GetProperty(id);
		if (prop)
			return &prop->value;
	}
	return 0;
}
#pragma code_seg()


