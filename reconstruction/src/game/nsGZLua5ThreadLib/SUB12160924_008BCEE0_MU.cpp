#include <string.h>
#include "cIGZLua5Thread.h"
#include <vector>
#include <algorithm>
#include <hash_map>
#include "cRZAutoRefCount.h"
#include "cIGZLua5.h"

struct sLuaGlobal_008BCEE0;
struct lua_State_008BCEE0 { char pad0[0x10]; sLuaGlobal_008BCEE0 *l_G; char pad1[0x2e - 0x14]; unsigned short nCcalls; };
struct sLuaGlobal_008BCEE0 { char pad[0x50]; lua_State_008BCEE0 *mainthread; };
extern "C" {
void lua_pushnil_008BCEE0(lua_State_008BCEE0 *L);
void lua_pushlightuserdata_008BCEE0(lua_State_008BCEE0 *L, void *p);
void lua_rawset_008BCEE0(lua_State_008BCEE0 *L, int idx);
}

typedef void (*LuaErrFn)(cIGZLua5Thread *self, int status, const char *msg);

// host object of the Lua state (name inferred): AddRef/Release and a error callback
struct sLuaThread_008BCEE0
{
	lua_State_008BCEE0 *state;
	lua_State_008BCEE0 *parent;
	std::vector<lua_State_008BCEE0 *> children;
	unsigned flags;
	int cls_008BCEE0;
	sLuaThread_008BCEE0() {}
	sLuaThread_008BCEE0(lua_State_008BCEE0 *s, lua_State_008BCEE0 *p, unsigned f) : state(s), parent(p), flags(f), cls_008BCEE0(0) {}
	bool operator==(const sLuaThread_008BCEE0 &o) const { return state == o.state; }
};

class cLuaThreads_008BCEE0   // (name inferred) the coroutine registry of the main Lua state
{
public:
	cLuaThreads_008BCEE0();
	~cLuaThreads_008BCEE0();
	int Status_008BCEE0(int id);
	bool IsValid(int id);
	bool Init(cIGZLua5 *h, lua_State_008BCEE0 *L);
	bool Shutdown();
	bool Kill(lua_State_008BCEE0 *killer, int id);
	int Resume_008BCEE0(lua_State_008BCEE0 *L, int id, int nargs);
	int GetParentId_008BCEE0(int id);
	int GetClass_008BCEE0(int id);
	lua_State_008BCEE0 *GetState_008BCEE0(int id);
	std::hash_map<int, sLuaThread_008BCEE0> map;
	cRZAutoRefCount<cIGZLua5> host;
	int nextId;
};

class cLuaMainBase_008BCEE0
{
public:
	virtual void M0_008BCEE0();
	int x;
};

class cLuaMain_008BCEE0 : public cLuaMainBase_008BCEE0, public cIGZLua5Thread   // (name inferred)
{
public:
	int tag;
	lua_State_008BCEE0 *L;
	cRZAutoRefCount<cIGZLua5> obj;
	int aux;
	int pad;
	cLuaThreads_008BCEE0 mgr;   // +0x20
};

__forceinline cIGZLua5Thread *&LuaHostOf_008BCEE0(lua_State_008BCEE0 *L) { return ((cIGZLua5Thread **)L)[-1]; }

__forceinline cLuaThreads_008BCEE0 *LuaThreadsOf_008BCEE0(lua_State_008BCEE0 *L)
{
	lua_State_008BCEE0 *mt = L->l_G->mainthread;
	cIGZLua5Thread **pp = (cIGZLua5Thread **)mt - 1;
	cLuaMain_008BCEE0 *m = static_cast<cLuaMain_008BCEE0 *>(*pp);
	return &m->mgr;
}

#pragma code_seg(".text$008BCEE0")
bool cLuaThreads_008BCEE0::Kill(lua_State_008BCEE0 *killer, int id)
{
	std::hash_map<int, sLuaThread_008BCEE0>::iterator it = map.find(id);
	if (it != map.end())
	{
		sLuaThread_008BCEE0 &t = it->second;
		bool isChild = (t.flags >> 4) & 1;
		if (!isChild || killer == t.state || t.parent == killer || !killer)
		{
			while (!t.children.empty())
			{
				cIGZLua5Thread *child = LuaHostOf_008BCEE0(t.children.back());
				if (child)
					Kill(t.state, child->GetID());
			}
			cIGZLua5Thread *host = LuaHostOf_008BCEE0(t.state);
			if (host && host->OnDestroy())
			{
				if (isChild)
				{
					cIGZLua5Thread *parentHost = LuaHostOf_008BCEE0(t.parent);
					if (parentHost)
					{
						std::hash_map<int, sLuaThread_008BCEE0>::iterator pit = map.find(parentHost->GetID());
						if (pit != map.end())
						{
														std::vector<lua_State_008BCEE0 *>::iterator last = pit->second.children.end();
							std::vector<lua_State_008BCEE0 *>::iterator f = std::find(pit->second.children.begin(), last, t.state);
							if (f != last)
							{
								pit->second.children[f - pit->second.children.begin()] = last[-1];
								pit->second.children.pop_back();
							}
						}
					}
				}
				lua_State_008BCEE0 *st = t.state;
				lua_pushlightuserdata_008BCEE0(st, st);
				lua_pushnil_008BCEE0(st);
				lua_rawset_008BCEE0(st, -10000);
				host->Release();
				LuaHostOf_008BCEE0(st) = 0;
				map.erase(id);
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg()


#pragma code_seg()

#pragma code_seg()
// submitted: noratheexplora
