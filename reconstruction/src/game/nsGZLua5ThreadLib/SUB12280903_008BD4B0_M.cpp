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
void lua_pushboolean(lua_State *L, int b);
int lua_yield(lua_State *L, int nresults);
}

// scoped switch of the x87 precision control (name inferred)

typedef void (*LuaErrFn)(cIGZLua5Thread *self, int status, const char *msg);

extern "C" {
// host object of the Lua state (name inferred): AddRef/Release and a error callback
const char *lua_pushfstring(lua_State *L, const char *fmt, ...);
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
	bool Kill(lua_State *killer, int id);
	int Create(lua_State *L, unsigned flags, int cls);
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

int ThreadArg(lua_State *L);   // 0x008BC430
int LuaThreadKill(lua_State *L);     // 0x008BD4B0

#pragma code_seg(".text$008BD4B0")
int LuaThreadKill(lua_State *L)
{
	cFPUGuard guard;
	cLuaThreads *m = LuaThreadsOf(L);
	int selfId = LuaHostOf(L)->GetID();
	lua_gettop(L);
	int nret = 1;
	int id = ThreadArg(L);
	bool killed = false;
	if (id > 0 && m && m->IsValid(id))
	{
		killed = m->Kill(L, id);
		lua_pushboolean(L, !!killed);
		if (!killed)
		{
			lua_pushfstring(L, "Lua thread %d can only be killed by itlself or its parent.", id);
			nret = 2;
		}
	}
	else
	{
		nret = 2;
		lua_pushboolean(L, 0);
		if (id)
			lua_pushfstring(L, "Bad Lua thread ID: %d", id);
		else
			lua_pushfstring(L, "Destruction of the main Lua thread is disallowed.");
	}
	if (killed && selfId == id && L->nCcalls == 0)
		return lua_yield(L, 1);
	return nret;
}

#pragma code_seg()
// submitted: alfrothull; model Claude Opus 5.6
