#include <string.h>
#include "cIGZLua5Thread.h"
#include <vector>
#include <algorithm>
#include <hash_map>
#include "cRZAutoRefCount.h"
#include "cFPUGuard.h"

struct sLuaGlobal;
struct lua_State { char pad_0xad0[0x10]; sLuaGlobal *l_G; char pad_0x14[0x2e - 0x14]; unsigned short nCcalls; };
struct sLuaGlobal { char pad_0xad[0x50]; lua_State *mainthread; };

// scoped switch of the x87 precision control (name inferred)

typedef void (*LuaErrFn)(cIGZLua5Thread *self, int status, const char *msg);

// host object of the Lua state (name inferred): AddRef/Release and a error callback
class cIGZLua5
{
public:
	virtual bool QueryInterface(uint32_t iid, void **ppv);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZLua5Thread *CreateLua();
	virtual bool OpenLibs(unsigned flags);
	virtual bool CloseLibs();
	virtual int CreateThread(cIGZLua5Thread **out, unsigned flags, int cls);
	virtual bool KillThread(int id);
	virtual int H8(int a, int b, int *c);
	virtual cIGZLua5Thread *GetThreadHost(int id);
	virtual void H10(); virtual void H11(); virtual void H12();
	virtual void SetErrorHandler(LuaErrFn fn, bool dflt);
	virtual LuaErrFn GetErrorHandler();   // slot 14
};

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
extern "C" {
void lua_close(lua_State *L);
}
class cGZLua5ThreadPart : public cIGZLua5Thread   // cGZLua5Thread from its interface at +8 on (name inferred)
{
public:
	int tag;
	lua_State *L;
	cRZAutoRefCount<cIGZLua5> obj;
	int aux;
};

class cLuaMainBase
{
public:
	virtual void M0();
	int x;
};
class cLuaMain : public cLuaMainBase, public cGZLua5ThreadPart, public cIGZLua5
{
public:
	virtual bool OpenLibs(unsigned flags);
	virtual bool CloseLibs();
	cLuaThreads mgr;
};
#pragma code_seg(".text$008B89B0")
bool cLuaMain::CloseLibs()
{
	cFPUGuard guard;
	lua_State *l = L;
	if (l) {
		mgr.Shutdown();
		lua_close(l);
	}
	return true;
}
#pragma code_seg()
