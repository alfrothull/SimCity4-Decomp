#include <string.h>
#include "cIGZLua5Thread.h"
#include <vector>
#include <algorithm>
#include <hash_map>
#include "cRZAutoRefCount.h"
#include "cFPUGuard.h"
#include "cIGZLua5.h"

struct sLuaGlobal;
struct lua_State { char pad_0xad0[0x10]; sLuaGlobal *l_G; char pad_0x14[0x2e - 0x14]; unsigned short nCcalls; };
struct sLuaGlobal { char pad[0x50]; lua_State *mainthread; };
extern "C" {
int lua_gettop(lua_State *L);
void lua_settop(lua_State *L, int idx);
const char *lua_tostring(lua_State *L, int idx);
}

// scoped switch of the x87 precision control (name inferred)

typedef void (*LuaErrFn)(cIGZLua5Thread *self, int status, const char *msg);

// host object of the Lua state (name inferred): AddRef/Release and a error callback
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
#define STATE (*(lua_State **)((char *)this - 0xc))
struct cLuaThreadApi
{
	virtual void a0();
	cLuaThreads mgr;
	LuaErrFn fn;
	bool ResumeThread(int id, int nargs, int *outN);
};
#pragma code_seg(".text$008B8B30")
bool cLuaThreadApi::ResumeThread(int id, int nargs, int *outN)
{
	cFPUGuard guard;
	int base = lua_gettop(STATE) - nargs;
	int r = mgr.Resume(STATE, id, nargs);
	if (r && fn)
	{
		lua_State *t = mgr.GetState(id);
		cIGZLua5Thread *h = t ? LuaHostOf(t) : 0;
		const char *m = lua_tostring(STATE, -1);
		if (!m)
			m = (const char *)0xac8db8;
		fn(h, r, m);
	}
	int n = lua_gettop(STATE) - base;
	if (!outN)
		lua_settop(STATE, -1 - n);
	else
		*outN = n;
	return r == 0;
}
#pragma code_seg()
