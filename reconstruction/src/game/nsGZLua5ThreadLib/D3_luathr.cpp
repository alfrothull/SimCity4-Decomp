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

int LuaThreadResume(lua_State *L);   // 0x008BD170
int LuaThreadKill(lua_State *L);     // 0x008BD4B0
int LuaThreadCreate(lua_State *L);   // 0x008BD2C0
int LuaThreadWrap(lua_State *L);     // 0x008BD460
int LuaThreadValid(lua_State *L);    // 0x008BC740
int LuaThreadSelf(lua_State *L);     // 0x008BC490
int LuaThreadStatus(lua_State *L);   // 0x008BC850
int LuaThreadClass(lua_State *L);    // 0x008BC7D0
int LuaThreadParent(lua_State *L);   // 0x008BC8E0
struct cLuaHolderD3 { virtual void s0(); virtual void s1(); virtual void s2(); virtual cIGZLua5Thread *GetLua(); };

#pragma code_seg(".text$008BD6A0")
bool OpenCoroutineLib(cLuaHolderD3 *h)
{
	cFPUGuard guard;
	cIGZLua5Thread *s = h->GetLua();
	int top = s->GetTop();
	bool ok = false;
	s->GetGlobal("coroutine");
	if (s->Type(-1) == 5)
	{
		s->PushString("resume");
		s->PushCClosure(LuaThreadResume, 0);
		s->RawSet(-3);
		s->PushString("create");
		s->PushCClosure(LuaThreadCreate, 0);
		s->RawSet(-3);
		s->PushString("wrap");
		s->PushCClosure(LuaThreadWrap, 0);
		s->RawSet(-3);
		s->PushString("destroy");
		s->PushCClosure(LuaThreadKill, 0);
		s->RawSet(-3);
		s->PushString("valid");
		s->PushCClosure(LuaThreadValid, 0);
		s->RawSet(-3);
		s->PushString("id");
		s->PushCClosure(LuaThreadSelf, 0);
		s->RawSet(-3);
		s->PushString("status");
		s->PushCClosure(LuaThreadStatus, 0);
		s->RawSet(-3);
		s->PushString("class");
		s->PushCClosure(LuaThreadClass, 0);
		s->RawSet(-3);
		s->PushString("parent");
		s->PushCClosure(LuaThreadParent, 0);
		s->RawSet(-3);
		ok = true;
	}
	s->SetTop(top);
	return ok;
}
#pragma code_seg()
