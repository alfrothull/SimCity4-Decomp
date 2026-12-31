#include "cISCLua.h"
#include "gzcom.h"
struct lua_State;
struct sLuaRef {
    cISCLua* p;
    sLuaRef(lua_State* L) : p(0)
    {
        cIGZUnknown* w = ((cIGZUnknown**)L)[-1];
        if (w)
            w->QueryInterface(0xEA10C4A2, (void**)&p);
    }
    ~sLuaRef() { if (p) p->Release(); }
    cISCLua* operator->() const { return p; }
};
extern const char kIdField[];                                  // 0xaa6704
int ApplyLuaString(cISCLua* lua, int id, const char* text);    // 0x5fbf50
// @place 005FC020 ?LuaSetText@@YAHPAUlua_State@@@Z
int LuaSetText(lua_State* L)
{
    sLuaRef lua(L);
    if (lua->GetTop() > 0 && lua->Type(-1) == 4) {
        int id = 0;
        lua->GetGlobal(kIdField);
        if (lua->IsNumber(-1))
            id = (int)lua->ToNumber(-1);
        lua->Pop(1);
        const char* s = lua->ToString(-1);
        if (s && ApplyLuaString(lua.p, id, s) == 0) {
            lua->PushNumber(0.0);
            return 1;
        }
    }
    lua->PushNil();
    return 1;
}
// submitted: noratheexplora
