#include <string.h>
#include "cIGZLua5Thread.h"
#include "cRZAutoRefCount.h"
#include "cFPUGuard.h"

extern "C" {
int lua_gettop(lua_State *L);
void lua_settop(lua_State *L, int idx);
void lua_pushvalue(lua_State *L, int idx);
void lua_replace(lua_State *L, int idx);
int lua_type(lua_State *L, int idx);
int lua_isnumber(lua_State *L, int idx);
double lua_tonumber(lua_State *L, int idx);
const char *lua_tostring(lua_State *L, int idx);
void lua_pushnil(lua_State *L);
void lua_pushnumber(lua_State *L, double n);
void lua_pushstring(lua_State *L, const char *s);
void lua_pushcclosure(lua_State *L, lua_CFunction fn, int n);
void lua_rawget(lua_State *L, int idx);
void lua_rawgeti(lua_State *L, int idx, int n);
void lua_newtable(lua_State *L);
int lua_getmetatable(lua_State *L, int objindex);
void lua_rawset(lua_State *L, int idx);
int lua_setmetatable(lua_State *L, int objindex);
int lua_next(lua_State *L, int idx);
int luaL_ref(lua_State *L, int t);
void luaL_unref(lua_State *L, int t, int ref);
}

// scoped switch of the x87 precision control (name inferred)

extern "C" {
int lua_pcall(lua_State *L, int nargs, int nresults, int errfunc);
}

// ---- SC4's Lua 4 style "tag" compatibility functions (names from the
// registered Lua names). Each C function runs under the FPU precision guard.
extern int gTagCounter;        // 0x00B5C438
extern const char *gMetaIndex;     // 0x00B16000
extern const char *gMetaNewIndex;  // 0x00B16004
extern const char *gMetaGc;        // 0x00B16008
extern const char *gMetaAdd;       // 0x00B16014
extern const char *gMetaSub;       // 0x00B16018
extern const char *gMetaMul;       // 0x00B1601C
extern const char *gMetaDiv;       // 0x00B16020
extern const char *gMetaPow;       // 0x00B16024
extern const char *gMetaUnm;       // 0x00B16028
extern const char *gMetaLe;        // 0x00B16030
extern const char *gMetaConcat;    // 0x00B16034
extern const char *gMetaFunction;  // 0x00B16038
extern const char *gTagScript;     // 0x00B15FFC

#pragma code_seg(".text$008BE930")
int TagNewTag(lua_State *L)
{
	cFPUGuard guard;
	lua_settop(L, 0);
	++gTagCounter;
	lua_pushnumber(L, (double)gTagCounter);
	return 1;
}

#pragma code_seg(".text$008BE990")
int TagTag(lua_State *L)
{
	cFPUGuard guard;
	lua_settop(L, 1);
	if (!lua_getmetatable(L, -1) || (lua_pushnumber(L, 187693250.0), lua_rawget(L, -2), lua_replace(L, -2), !lua_isnumber(L, -1)))
	{
		lua_settop(L, 0);
		lua_pushnumber(L, -1.0);
	}
	return 1;
}

#pragma code_seg(".text$008BEA30")
int TagGlobals(lua_State *L)
{
	cFPUGuard guard;
	lua_pushvalue(L, -10001);
	return 1;
}

#pragma code_seg(".text$008BEA80")
static void TagGetTable(lua_State *L)
{
	cFPUGuard guard;
	lua_pushnumber(L, 1262289877.0);
	lua_rawget(L, -10000);
	if (lua_type(L, -1) != 5)
	{
		lua_settop(L, -2);
		lua_newtable(L);
		lua_pushnumber(L, 1262289877.0);
		lua_pushvalue(L, -2);
		lua_rawset(L, -10000);
	}
}

#pragma code_seg(".text$008BEB10")
static const char *TagEventName(const char *name)
{
	if (name)
	{
		if (!strcmp(name, "index"))
			return gMetaIndex;
		if (!strcmp(name, "gettable"))
			return gMetaIndex;
		if (!strcmp(name, "newindex"))
			return gMetaNewIndex;
		if (!strcmp(name, "settable"))
			return gMetaNewIndex;
		if (!strcmp(name, "gc"))
			return gMetaGc;
		if (!strcmp(name, "add"))
			return gMetaAdd;
		if (!strcmp(name, "sub"))
			return gMetaSub;
		if (!strcmp(name, "mul"))
			return gMetaMul;
		if (!strcmp(name, "div"))
			return gMetaDiv;
		if (!strcmp(name, "pow"))
			return gMetaPow;
		if (!strcmp(name, "unm"))
			return gMetaUnm;
		if (!strcmp(name, "le"))
			return gMetaLe;
		if (!strcmp(name, "concat"))
			return gMetaConcat;
		if (!strcmp(name, "function"))
			return gMetaFunction;
	}
	return 0;
}

#pragma code_seg(".text$008BEC80")
int TagGetTagMethod(lua_State *L0)
{
	lua_State *L = L0;
	cFPUGuard guard;
	lua_settop(L, 2);
	if (lua_type(L, -1) != 0)
	{
		const char *event = lua_tostring(L, -1);
		int tag = (int)lua_tonumber(L, -2);
		TagGetTable(L);
		lua_pushnumber(L, (double)tag);
		lua_rawget(L, -2);
		const char *mm;
		if (lua_type(L, -1) == 5 && (mm = TagEventName(event)) != 0)
		{
			lua_pushstring(L, mm);
			lua_rawget(L, -2);
		}
		else
			lua_pushnil(L);
	}
	return 1;
}

#pragma code_seg(".text$008BED40")
static void TagGetMeta(lua_State *L, int tag)
{
	cFPUGuard guard;
	TagGetTable(L);
	int top = lua_gettop(L);
	double key = tag;
	lua_pushnumber(L, key);
	lua_rawget(L, top);
	if (lua_type(L, -1) != 5)
	{
		lua_settop(L, -2);
		lua_newtable(L);
		lua_pushnumber(L, key);
		lua_pushvalue(L, -2);
		lua_rawset(L, top);
		lua_pushnumber(L, 187693250.0);
		lua_pushnumber(L, key);
		lua_rawset(L, -3);
	}
	lua_replace(L, -2);
}

#pragma code_seg(".text$008BEE20")
int TagSetTag(lua_State *L)
{
	cFPUGuard guard;
	lua_settop(L, 2);
	int tag = (int)lua_tonumber(L, -1);
	lua_settop(L, -2);
	TagGetMeta(L, tag);
	lua_setmetatable(L, -2);
	return 1;
}

#pragma code_seg(".text$008BEE90")
void TagCallSetTag(lua_State *L, int tag)
{
	cFPUGuard guard;
	lua_pushcclosure(L, TagSetTag, 0);
	lua_pushvalue(L, -2);
	lua_pushnumber(L, (double)tag);
	lua_pcall(L, 2, 0, 0);
}

#pragma code_seg(".text$008BEF00")
int TagSetTagMethod(lua_State *L)
{
	cFPUGuard guard;
	lua_settop(L, 3);
	TagGetMeta(L, (int)lua_tonumber(L, -3));
	const char *mm = TagEventName(lua_tostring(L, -3));
	if (mm)
	{
		lua_pushstring(L, mm);
		lua_rawget(L, -2);
	}
	else
		lua_pushnil(L);
	int ref = luaL_ref(L, -10000);
	lua_pushstring(L, mm);
	lua_pushvalue(L, -3);
	lua_rawset(L, -3);
	lua_settop(L, 0);
	lua_rawgeti(L, -10000, ref);
	luaL_unref(L, -10000, ref);
	return 1;
}

class cLuaProvider   // (name inferred) hands out the Lua wrapper through slot 3
{
public:
	virtual bool QueryInterface(uint32_t iid, void **ppv);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZLua5Thread *GetLua();
};

int TagGetTagMethod(lua_State *L);       // 0x008BEC80 (near miss, in f21_luatag_nm.cpp)
int TagCopyTagMethods(lua_State *L);     // 0x008BEFE0 (near miss)
#pragma code_seg(".text$008BEFE0")
int TagCopyTagMethods(lua_State *L0)
{
	cFPUGuard guard;
	lua_State *L = L0;
	lua_settop(L, 2);
	int to = (int)lua_tonumber(L, -2);
	TagGetMeta(L, (int)lua_tonumber(L, -1));
	int top1 = lua_gettop(L);
	TagGetMeta(L, to);
	int top2 = lua_gettop(L);
	if (lua_type(L, -1) == 5 && lua_type(L, -1) == 5)
	{
		lua_pushnil(L);
		while (lua_next(L, top1))
		{
			if (lua_type(L, -2) == 4)
			{
				lua_pushvalue(L, -2);
				lua_pushvalue(L, -2);
				lua_rawset(L, top2);
			}
			lua_settop(L, -2);
		}
	}
	lua_settop(L, 0);
	lua_pushnumber(L, (double)to);
	return 1;
}

#pragma code_seg(".text$008BF160")
bool TagInstall(cLuaProvider *provider)
{
	cFPUGuard guard;
	cIGZLua5Thread *lua = provider->GetLua();
	if (lua)
		lua->AddRef();
	if (!lua->DoString(gTagScript))
	{
		lua->Register(TagTag, "tag");
		lua->Register(TagSetTag, "settag");
		lua->Register(TagSetTagMethod, "settagmethod");
		lua->Register(TagGetTagMethod, "gettagmethod");
		lua->Register(TagNewTag, "newtag");
		lua->Register(TagCopyTagMethods, "copytagmethods");
		lua->Register(TagGlobals, "globals");
		lua->Release();
		return true;
	}
	lua->Release();
	return false;
}
#pragma code_seg()
