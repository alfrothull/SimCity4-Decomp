#include <stddef.h>
#include <string.h>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cFPUGuard.h"

struct lua_State;
extern "C" {
int lua_getgccount(lua_State *L);
int lua_getgcthreshold(lua_State *L);
void lua_setgcthreshold(lua_State *L, int newthreshold);
}

// scoped switch of the x87 precision control (name inferred)

class cSCLua;

typedef int (*LuaAuxFn)(cSCLua *self, int a, const char *b);
int DefaultAuxFn8B9360(cSCLua *self, int a, const char *b);   // 0x008B9360

// secondary interface of the Lua object (vtable 0x00AC8F80 family): L lives 0xC bytes before it
class cLuaAux
{
public:
	virtual void A0(); virtual void A1(); virtual void A2(); virtual void A3();
	virtual void A4(); virtual void A5(); virtual void A6(); virtual void A7();
	virtual void A8();
	virtual int GetGCCount();                         // slot 9? 0x008B8C20
	virtual int GetGCThreshold();                     // 0x008B8C60
	virtual void SetGCThreshold(int n);               // 0x008B8CA0
	virtual void SetCallback(LuaAuxFn fn, bool dflt); // 0x008B96D0
	int pad04;
	int pad08;
	int pad0C;
	int pad10;
	int pad14;
	int pad18;
	int pad1C;
	LuaAuxFn callback;   // +0x20 from the start of this subobject...
	lua_State *State() { return *(lua_State **)((char *)this - 0xC); }
};

#pragma code_seg(".text$008B8C20")
int cLuaAux::GetGCCount()
{
	cFPUGuard g;
	return lua_getgccount(State());
}

#pragma code_seg(".text$008B8C60")
int cLuaAux::GetGCThreshold()
{
	cFPUGuard g;
	return lua_getgcthreshold(State());
}

#pragma code_seg(".text$008B8CA0")
void cLuaAux::SetGCThreshold(int n)
{
	cFPUGuard g;
	lua_setgcthreshold(State(), n);
}

#pragma code_seg(".text$008B96D0")
void cLuaAux::SetCallback(LuaAuxFn fn, bool dflt)
{
	callback = fn;
	if (!fn && dflt)
		callback = DefaultAuxFn8B9360;
}

#pragma code_seg()
