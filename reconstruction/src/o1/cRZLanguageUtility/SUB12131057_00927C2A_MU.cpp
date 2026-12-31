// flags: o1
#include "cIGZLanguageManager.h"
#include "gzcom.h"
struct cRZLanguageManager_00927C2A_00927C2A : cIGZLanguageManager
{
	bool QueryInterface(uint32_t iid, void **outPtr);
	uint32_t AddRef();
	uint32_t Release();
};
#pragma code_seg(".text$00927C2A")
bool cRZLanguageManager_00927C2A_00927C2A::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0x1054B7D5)
	{
		*outPtr = static_cast<cIGZLanguageManager *>(this);
		AddRef();
		return true;
	}
	else if (iid == 1)
	{
		*outPtr = static_cast<cIGZUnknown *>(this);
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora
