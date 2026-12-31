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
void lua_settop(lua_State *L, int idx);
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
extern "C" {
lua_State *lua_open(void);
int luaopen_base(lua_State *L);
int luaopen_io(lua_State *L);
int luaopen_string(lua_State *L);
int luaopen_math(lua_State *L);
int luaopen_debug(lua_State *L);
int luaopen_table(lua_State *L);
}
#define STATE (*(lua_State **)((char *)this - 0xc))
struct cLuaHostImpl : public cIGZLua5
{
	cLuaThreads mgr;
	LuaErrFn fn;
	bool OpenLibs(unsigned flags);
	cLuaHostImpl *Self() { char *m = (char *)this - 0x1c; return m ? this : 0; }
};
void RegisterThreadFns8BD6A0(cLuaHostImpl *p);
void RegisterTag8BF160(cLuaHostImpl *p);
#pragma code_seg(".text$008B8890")
bool cLuaHostImpl::OpenLibs(unsigned flags)
{
	cFPUGuard guard;
	if (STATE == 0)
	{
		lua_State *s = lua_open();
		if (s)
		{
			char *m = (char *)this - 0x1c;
			cIGZLua5 *h; if (m) h = this; else h = 0;
			if (mgr.Init(h, s))
			{
				luaopen_base(STATE);
				if (flags & 2)
					luaopen_io(STATE);
				if (flags & 4)
					luaopen_string(STATE);
				if (flags & 8)
					luaopen_math(STATE);
				if (flags & 0x10)
					luaopen_debug(STATE);
				if (flags & 0x20)
					luaopen_table(STATE);
				if (flags & 0x40)
					{ cLuaHostImpl *h2; if (m) h2 = this; else h2 = 0; RegisterTag8BF160(h2); }
				{ cLuaHostImpl *h3; if (m) h3 = this; else h3 = 0; RegisterThreadFns8BD6A0(h3); }
				lua_settop(STATE, 0);
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg()
