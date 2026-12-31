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

class cLuaIface   // (name inferred) the thread-management interface of the main Lua object, at +0x1C
{
public:
	int CreateThread(cIGZLua5Thread **out, unsigned flags, int cls);
	cIGZLua5Thread *GetThreadHost(int id);
	bool KillThread(int id);
	void *vptr;
	cLuaThreads mgr;
};

__forceinline lua_State *IfaceState(cLuaIface *p) { return ((lua_State **)p)[-3]; }

#pragma code_seg(".text$008B8A00")
int cLuaIface::CreateThread(cIGZLua5Thread **out, unsigned flags, int cls)
{
	cFPUGuard guard;
	*out = 0;
	int id = mgr.Create(((lua_State **)this)[-3], flags, cls);
	if (id != -1)
	{
		cIGZLua5Thread *h = LuaHostOf(mgr.GetState(id));
		*out = h;
		h->AddRef();
	}
	return id;
}

#pragma code_seg(".text$008B8A80")
cIGZLua5Thread *cLuaIface::GetThreadHost(int id)
{
	cFPUGuard guard;
	lua_State *s = mgr.GetState(id);
	if (s)
		return LuaHostOf(s);
	return 0;
}

#pragma code_seg(".text$008B8AE0")
bool cLuaIface::KillThread(int id)
{
	cFPUGuard guard;
	bool r = mgr.Kill(((lua_State **)this)[-3], id);
	return r;
}
#pragma code_seg()
