// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice_0040D330 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice_0040D330 interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice_0040D330, +4 cRZUnknown (vtable
// 0xA8089C), +0xC cIGZSerializable_0040D330 (vtable 0xA80884), members from +0x10.
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// ---- cSC4Advisor_0040D330 (Mac: cSC4Advisor_0040D330, 0x40D380-0x411000) and its derived_0040D330 class
// cSC4AdvisorBase (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor_0040D330 (0xA811B0), +0xC cIGZSerializable_0040D330
// (0xA81194), +0x10 cIGZMessageTarget_0040D330 (0xA81184), members from +0x14.
#include <map>
#include <list>
#include "cISCLua.h"

// Table reader (Mac-less; names inferred): +0 lua stack top, +4 stack index, +8 Lua wrapper,
// +0xC valid flag, +0x10 a cRZString_0040D330 holding the last string read.
struct sLuaStr_0040D330
{
	const void *vptr;
	std::string str;
	uint32_t refCount;
};

class cLuaTableReader_0040D330
{
public:
	cLuaTableReader_0040D330(cISCLua *lua, const char *globalName, int index);   // 0x004084E0
	__forceinline ~cLuaTableReader_0040D330() {}
	int GetInt(int index);                    // 0x0040D330
	int mTop;
	int mTable;
	cISCLua *mLua;
	bool mValid;
	sLuaStr_0040D330 mString;
};

#pragma code_seg(".text$0040D330")
int cLuaTableReader_0040D330::GetInt(int index)
{
	if (mValid)
	{
		mLua->PushNumber((double)index);
		mLua->GetTable(-2);
		int value = mLua->ToSint32(-1);
		mLua->Pop(1);
		return value;
	}
	return 0;
}





#pragma code_seg()
