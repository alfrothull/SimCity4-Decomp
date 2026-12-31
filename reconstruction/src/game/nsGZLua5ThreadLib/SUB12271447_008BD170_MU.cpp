// Source: the game's thread wrapper around Lua 5.0. It calls the public lua_* and luaL_* functions; the internal field
// names l_G, nCcalls and mainthread come from the integrated src/game/nsGZLua5ThreadLib/LuaThreads.cpp.
// Licence: MIT for Lua 5.0 (lua.org/license.html, lua.org/versions.html, and COPYRIGHT in ThirdParty/lua-5.0:
// "Copyright (C) 2003 Tecgraf, PUC-Rio"); its notice has to stay with substantial copies.
#include <string.h>
#include "cIGZLua5Thread.h"
#include <vector>
#include <algorithm>
#include <hash_map>
#include "cRZAutoRefCount.h"
#include "cFPUGuard.h"
#include "cIGZLua5.h"

struct sLuaGlobal_008BD170;
struct lua_State_008BD170 { char pad0[0x10]; sLuaGlobal_008BD170 *l_G; char pad1[0x2e - 0x14]; unsigned short nCcalls; };
struct sLuaGlobal_008BD170 { char pad[0x50]; lua_State_008BD170 *mainthread; };
extern "C" {
int lua_gettop_008BD170(lua_State_008BD170 *L);
void lua_insert_008BD170(lua_State_008BD170 *L, int idx);
double lua_tonumber_008BD170(lua_State_008BD170 *L, int idx);
void lua_pushboolean_008BD170(lua_State_008BD170 *L, int b);
}

// scoped switch of the x87 precision control (name inferred)

typedef void (*LuaErrFn)(cIGZLua5Thread *self, int status, const char *msg);

// host object of the Lua state (name inferred): AddRef/Release and a error callback
struct sLuaThread_008BD170
{
	lua_State_008BD170 *state;
	lua_State_008BD170 *parent;
	std::vector<lua_State_008BD170 *> children;
	unsigned flags;
	int cls_008BD170;
	sLuaThread_008BD170() {}
	sLuaThread_008BD170(lua_State_008BD170 *s, lua_State_008BD170 *p, unsigned f) : state(s), parent(p), flags(f), cls_008BD170(0) {}
	bool operator==(const sLuaThread_008BD170 &o) const { return state == o.state; }
};

class cLuaThreads_008BD170   // (name inferred) the coroutine registry of the main Lua state
{
public:
	cLuaThreads_008BD170();
	~cLuaThreads_008BD170();
	int Status_008BD170(int id);
	bool IsValid(int id);
	bool Init(cIGZLua5 *h, lua_State_008BD170 *L);
	bool Shutdown();
	bool Kill_008BD170(lua_State_008BD170 *killer, int id);
	int Resume(lua_State_008BD170 *L, int id, int nargs);
	int GetParentId_008BD170(int id);
	int GetClass_008BD170(int id);
	lua_State_008BD170 *GetState_008BD170(int id);
	std::hash_map<int, sLuaThread_008BD170> map;
	cRZAutoRefCount<cIGZLua5> host;
	int nextId;
};

class cLuaMainBase_008BD170
{
public:
	virtual void M0_008BD170();
	int x;
};

class cLuaMain_008BD170 : public cLuaMainBase_008BD170, public cIGZLua5Thread   // (name inferred)
{
public:
	int tag;
	lua_State_008BD170 *L;
	cRZAutoRefCount<cIGZLua5> obj;
	int aux;
	int pad;
	cLuaThreads_008BD170 mgr;   // +0x20
};

inline cLuaThreads_008BD170 *LuaThreadsOf_008BD170(lua_State_008BD170 *L)
{
	lua_State_008BD170 *mt = L->l_G->mainthread;
	cIGZLua5Thread **pp = (cIGZLua5Thread **)mt - 1;
	cLuaMain_008BD170 *m = static_cast<cLuaMain_008BD170 *>(*pp);
	return &m->mgr;
}
#pragma code_seg(".text$008BD170")
int LuaThreadResume_008BD170(lua_State_008BD170 *L)
{
	cFPUGuard guard;
	int top = lua_gettop_008BD170(L);
	cLuaThreads_008BD170 *m = LuaThreadsOf_008BD170(L);
	bool ok = false;
	if (top > 0 && m)
	{
		int id = (int)lua_tonumber_008BD170(L, 1);
		if (m->Resume(L, id, top - 1) == 0)
			ok = true;
	}
	int n;
	if (!ok)
	{
	lua_pushboolean_008BD170(L, 0);
	lua_insert_008BD170(L, -2);
	n = 2;
	}
	else
	{
	lua_pushboolean_008BD170(L, 1);
	n = lua_gettop_008BD170(L) - 1;
	lua_insert_008BD170(L, -n);
	}
	return n;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
