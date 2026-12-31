#include "cGZPersistResourceKey.h"
struct IFace { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void Add(const cGZPersistResourceKey*); };
struct LotMgr { static void AddLotConfigurationStatic(const unsigned *key, IFace *p); };
#pragma code_seg(".text$00489990")
void LotMgr::AddLotConfigurationStatic(const unsigned *key, IFace *p)
{
	if (key[1] == 0xa8fbd372) p->Add((const cGZPersistResourceKey*)key);
}

#pragma code_seg()
