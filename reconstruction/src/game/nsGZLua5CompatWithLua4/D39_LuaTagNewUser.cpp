// d39: lua tag-method helpers 0x8BEFE0 TagCopyTagMethods, 0x8BF100 TagNewUserTag (names inferred)
#include <stddef.h>
#include <string.h>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cFPUGuard.h"

struct lua_State;
extern "C" {
void *lua_touserdata(lua_State *L, int idx);
void *lua_newuserdata(lua_State *L, size_t sz);
}

// scoped switch of the x87 precision control (name inferred)

// ---- SC4's Lua 4 style "tag" compatibility functions (names from the
// registered Lua names). Each C function runs under the FPU precision guard.
void TagCallSetTag(lua_State *L, int tag);   // 0x008BEE90

#pragma code_seg(".text$008BF100")
void TagNewUserTag(lua_State *L, int value, int tag)
{
	cFPUGuard guard;
	if (tag == 0)
		tag = 0;
	lua_newuserdata(L, 4);
	*(int *)lua_touserdata(L, -1) = value;
	TagCallSetTag(L, tag);
}

#pragma code_seg()
