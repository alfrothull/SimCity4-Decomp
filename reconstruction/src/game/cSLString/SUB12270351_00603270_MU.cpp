// flags: /O2 /G6
#include "cGZPersistResourceKey.h"
#include "cRZAutoRefCount.h"
#include "cIGZPersistResourceManager.h"
#include "cISCResExemplar.h"

class cRZString;
class cISCPropertyHolder;

extern cIGZPersistResourceManager *gpResourceManager_00603270;   // 0x00B43CA8

bool GetLocalizedString_00603270(cRZString &text, cISCPropertyHolder *properties, unsigned long property, bool flag);   // 0x00603220

#pragma code_seg(".text$00603270")
bool GetLocalizedString_00603270(cRZString &text, unsigned long group, unsigned long instance, unsigned long property, bool flag)
{
	cIGZPersistResourceManager *manager = gpResourceManager_00603270;
	cGZPersistResourceKey key(0x6534284a, group, instance);
	cRZAutoRefCount<cISCResExemplar> exemplar;
	if (manager->GetPrivateResource(key, 0xa52160f5, exemplar.AsPPVoid(), 0, 0))
		return GetLocalizedString_00603270(text, exemplar->AsISCPropertyHolder(), property, flag);
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
