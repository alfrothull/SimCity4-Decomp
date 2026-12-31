// Source: the game's thread wrapper around Lua 5.0. It calls the public lua_* and luaL_* functions; the internal field
// names l_G, nCcalls and mainthread come from the integrated project file LuaThreads.cpp.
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

struct sLuaGlobal;
struct lua_State { char pad0[0x10]; sLuaGlobal *l_G; char pad1[0x2e - 0x14]; unsigned short nCcalls; };
struct sLuaGlobal { char pad[0x50]; lua_State *mainthread; };
extern "C" {
int lua_gettop(lua_State *L);
void lua_settop(lua_State *L, int idx);
void lua_insert(lua_State *L, int idx);
void lua_xmove(lua_State *from, lua_State *to, int n);
int lua_type(lua_State *L, int idx);
int lua_iscfunction(lua_State *L, int idx);
double lua_tonumber(lua_State *L, int idx);
const char *lua_tostring(lua_State *L, int idx);
void lua_pushnumber(lua_State *L, double n);
void lua_pushstring(lua_State *L, const char *s);
void lua_pushcclosure(lua_State *L, lua_CFunction fn, int n);
void lua_pushboolean(lua_State *L, int b);
}

// scoped switch of the x87 precision control (name inferred)

typedef void (*LuaErrFn)(cIGZLua5Thread *self, int status, const char *msg);

extern "C" {
// host object of the Lua state (name inferred): AddRef/Release and a error callback
const char *lua_pushfstring(lua_State *L, const char *fmt, ...);
int lua_getstack(lua_State *L, int level, void *ar);
int luaL_typerror(lua_State *L, int narg, const char *tname);
int luaL_error(lua_State *L, const char *fmt, ...);
int lua_resume(lua_State *L, int narg);
void luaL_checktype(lua_State *L, int narg, int t);
}

struct sLuaThread
{
	lua_State *state;
	lua_State *parent;
	std::vector<lua_State *> children;
	unsigned flags;
	int cls;
	sLuaThread() {}
	sLuaThread(lua_State *s, lua_State *p, unsigned f) : state(s), parent(p), flags(f), cls(0) {}
	bool operator==(const sLuaThread &o) const { return state == o.state; }
};

class cLuaThreads   // (name inferred) the coroutine registry of the main Lua state
{
public:
	cLuaThreads();
	~cLuaThreads();
	int Status(int id);
	bool IsValid(int id);
	bool Init(cIGZLua5 *h, lua_State *L);
	bool Shutdown();
	int Create(lua_State *L, unsigned flags, int cls);
	bool Kill(lua_State *killer, int id);
	int Resume(lua_State *L, int id, int nargs);
	int GetParentId(int id);
	int GetClass(int id);
	lua_State *GetState(int id);
	std::hash_map<int, sLuaThread> map;
	cRZAutoRefCount<cIGZLua5> host;
	int nextId;
};

class cLuaMainBase
{
public:
	virtual void M0();
	int x;
};

class cLuaMain : public cLuaMainBase, public cIGZLua5Thread   // (name inferred)
{
public:
	int tag;
	lua_State *L;
	cRZAutoRefCount<cIGZLua5> obj;
	int aux;
	int pad;
	cLuaThreads mgr;   // +0x20
};

__forceinline cIGZLua5Thread *&LuaHostOf(lua_State *L) { return ((cIGZLua5Thread **)L)[-1]; }

__forceinline cLuaThreads *LuaThreadsOf(lua_State *L)
{
	lua_State *mt = L->l_G->mainthread;
	cIGZLua5Thread **pp = (cIGZLua5Thread **)mt - 1;
	cLuaMain *m = static_cast<cLuaMain *>(*pp);
	return &m->mgr;
}

#pragma code_seg(".text$008BC430")
int ThreadArg(lua_State *L)
{
	int id = -1;
	if (lua_gettop(L) > 0)
	{
		if (lua_type(L, -1) != 3)
			luaL_typerror(L, 1, "numeric thread ID");
		id = (int)lua_tonumber(L, -1);
	}
	else
	{
		cIGZLua5Thread *host = LuaHostOf(L);
		if (host)
			id = host->GetID();
	}
	return id;
}

#pragma code_seg(".text$008BC490")
int LuaThreadSelf(lua_State *L)
{
	cFPUGuard guard;
	cIGZLua5Thread *host = LuaHostOf(L);
	int id = -1;
	if (host)
		id = host->GetID();
	lua_pushnumber(L, (double)id);
	return 1;
}

#pragma code_seg(".text$008BC500")
cLuaThreads *GetLuaThreads(lua_State *L)
{
	return LuaThreadsOf(L);
}

#pragma code_seg(".text$008BC540")
int cLuaThreads::Status(int id)
{
	std::hash_map<int, sLuaThread>::iterator it = map.find(id);
	if (it != map.end())
	{
		if (it->second.flags & 0x10000000)
			return 2;
		char ar[0x60];
		if (!lua_getstack(it->second.state, 0, ar) && !lua_gettop(it->second.state))
			return 0;
		return 1;
	}
	return -1;
}

#pragma code_seg(".text$008BC630")
int cLuaThreads::GetParentId(int id)
{
	std::hash_map<int, sLuaThread>::iterator it = map.find(id);
	if (it != map.end() && id != -1 && it->second.parent)
	{
		cIGZLua5Thread *host = LuaHostOf(it->second.parent);
		if (host)
		{
			id = host->GetID();
			if (map.find(id) != map.end())
				return host->GetID();
		}
	}
	return -1;
}

#pragma code_seg(".text$008BC6C0")
int cLuaThreads::GetClass(int id)
{
	std::hash_map<int, sLuaThread>::iterator it = map.find(id);
	if (it != map.end())
		return it->second.cls;
	return 0;
}

#pragma code_seg(".text$008BC700")
lua_State *cLuaThreads::GetState(int id)
{
	std::hash_map<int, sLuaThread>::iterator it = map.find(id);
	if (it != map.end())
		return it->second.state;
	return 0;
}

#pragma code_seg(".text$008BC740")
int LuaThreadValid(lua_State *L)
{
	cFPUGuard guard;
	int id = ThreadArg(L);
	cLuaThreads *m = LuaThreadsOf(L);
	bool ok = id != -1 && m && m->IsValid(id);
	lua_pushboolean(L, ok != 0);
	return 1;
}

#pragma code_seg(".text$008BC7D0")
int LuaThreadClass(lua_State *L)
{
	cFPUGuard guard;
	cLuaThreads *m = LuaThreadsOf(L);
	lua_pushnumber(L, (double)m->GetClass(ThreadArg(L)));
	return 1;
}

#pragma code_seg(".text$008BC850")
int LuaThreadStatus(lua_State *L)
{
	cFPUGuard guard;
	int id = ThreadArg(L);
	cLuaThreads *m = LuaThreadsOf(L);
	const char *s = "invalid";
	if (m)
	{
		switch (m->Status(id))
		{
		case 0:
			s = "dead";
			break;
		case 1:
			s = "suspended";
			break;
		case 2:
			s = "running";
			break;
		}
	}
	lua_pushstring(L, s);
	return 1;
}

#pragma code_seg(".text$008BC8E0")
int LuaThreadParent(lua_State *L)
{
	cFPUGuard guard;
	cLuaThreads *m = LuaThreadsOf(L);
	lua_pushnumber(L, (double)m->GetParentId(ThreadArg(L)));
	return 1;
}

#pragma code_seg(".text$008BCC20")
cLuaThreads::~cLuaThreads()
{
}

#pragma code_seg(".text$008BCC50")
bool cLuaThreads::Init(cIGZLua5 *h, lua_State *L)
{
	host = h;
	cIGZLua5Thread *s = host->AsIGZLua5Thread();
	if (s->OnCreate(h, L, nextId))
	{
		s->PushLightUserData(L);
		s->PushLightUserData(this);
		s->RawSet(-10000);
		((cIGZLua5Thread **)L)[-1] = s;
		sLuaThread t;
		t.flags = 0x10000000;
		t.state = L;
		t.parent = 0;
		t.cls = 0;
		s->AddRef();
		int id = nextId++;
		map[id] = t;
		return true;
	}
	return false;
}

#pragma code_seg(".text$008BD040")
int cLuaThreads::Resume(lua_State *L, int id, int nargs)
{
	std::hash_map<int, sLuaThread>::iterator it = map.find(id);
	if (it != map.end())
	{
		sLuaThread &t = it->second;
		lua_State *co = t.state;
		bool canKill = !(t.flags & 1);
		if (t.flags & 0x10000000)
		{
			lua_pushfstring(L, "Lua thread %d is already running.", id);
			return 1;
		}
		if ((t.flags & 0x100) && L != t.parent)
		{
			lua_pushfstring(L, "Lua thread %d is only resumable by its parent.", id);
			return 1;
		}
		lua_xmove(L, co, nargs);
		t.flags |= 0x10000000;
		int r = lua_resume(co, nargs);
		if (map.find(id) != map.end())
			t.flags &= ~0x10000000;
		int resultCount = lua_gettop(co);
		lua_xmove(co, L, resultCount);
		if (canKill && Status(id) == 0)
			Kill(co, id);
		return r;
	}
	lua_pushfstring(L, "Resuming Lua thread with invalid ID: %d.", id);
	return 1;
}

#pragma code_seg(".text$008BD600")
cLuaThreads::cLuaThreads() : map(1000), nextId(0)
{
}
#pragma code_seg(".text$008BD630")
bool cLuaThreads::Shutdown()
{
	host->AsIGZLua5Thread();
	while (!map.empty())
		Kill(0, map.begin()->first);
	host = 0;
	return true;
}

#pragma code_seg(".text$008BD240")
int LuaThreadWrapBody(lua_State *L)
{
	lua_pushnumber(L, (double)(int)lua_tonumber(L, -10002));
	lua_insert(L, 1);
	cLuaThreads *m = LuaThreadsOf(L);
	if (m)
		m->Resume(L, (int)lua_tonumber(L, 1), lua_gettop(L) - 1);
	return lua_gettop(L) - 1;
}

#pragma code_seg(".text$008BD2C0")
int LuaThreadCreate(lua_State *L)
{
	cFPUGuard guard;
	int id = -1;
	int top = lua_gettop(L);
	unsigned flags = 0;
	if (top > 0 && lua_type(L, 1) == 6 && !lua_iscfunction(L, 1))
	{
		if (top > 1)
		{
			luaL_checktype(L, 2, 4);
			const char *s = lua_tostring(L, 2);
			for (; *s; ++s)
			{
				switch (*s)
				{
				case 'L':
				case 'l':
					flags |= 1;
					break;
				case 'P':
				case 'p':
					flags |= 0x10;
					break;
				case 'R':
				case 'r':
					flags |= 0x100;
					break;
				}
			}
		}
		int cls = (int)(top > 2 ? lua_tonumber(L, 2) : 724046071.0);
		cLuaThreads *m = LuaThreadsOf(L);
		if (m)
		{
			lua_settop(L, -top);
			id = m->Create(L, flags, cls);
		}
	}
	else
		luaL_error(L, "Lua function is expected as the first parameter.");
	lua_pushnumber(L, (double)id);
	return 1;
}

#pragma code_seg(".text$008BD460")
int LuaThreadWrap(lua_State *L)
{
	cFPUGuard guard;
	LuaThreadCreate(L);
	lua_pushcclosure(L, LuaThreadWrapBody, 1);
	return 1;
}
#pragma code_seg()

typedef std::pair<const int, sLuaThread> tThreadPair;
template class std::hashtable<tThreadPair, int, std::hash<int>, std::_Select1st<tThreadPair>, std::equal_to<int>, std::allocator<tThreadPair> >;
template class std::hash_map<int, sLuaThread>;
template class std::vector<lua_State *>;
// @place 008BC960 ?_M_new_node@?$hashtable@U?$pair@$$CBHUsLuaThread@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUsLuaThread@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUsLuaThread@@@_STL@@@2@@_STL@@AAEPAU?$_Hashtable_node@U?$pair@$$CBHUsLuaThread@@@_STL@@@2@ABU?$pair@$$CBHUsLuaThread@@@2@@Z
// @place 008BC9B0 ?erase@?$hashtable@U?$pair@$$CBHUsLuaThread@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUsLuaThread@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUsLuaThread@@@_STL@@@2@@_STL@@QAEIABH@Z
// @place 008BCA80 ?clear@?$hashtable@U?$pair@$$CBHUsLuaThread@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUsLuaThread@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUsLuaThread@@@_STL@@@2@@_STL@@QAEXXZ
// @place 008BCAF0 ?_M_insert@?$hashtable@U?$pair@$$CBHUsLuaThread@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUsLuaThread@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUsLuaThread@@@_STL@@@2@@_STL@@QAEAAU?$pair@$$CBHUsLuaThread@@@2@ABU32@@Z
// @place 008BCB40 ??A?$hash_map@HUsLuaThread@@U?$hash@H@_STL@@U?$equal_to@H@3@V?$allocator@U?$pair@$$CBHUsLuaThread@@@_STL@@@3@@_STL@@QAEAAUsLuaThread@@ABH@Z
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/nsGZLua5ThreadLib/LuaThreads.cpp
// merge-vas: 008BD040
