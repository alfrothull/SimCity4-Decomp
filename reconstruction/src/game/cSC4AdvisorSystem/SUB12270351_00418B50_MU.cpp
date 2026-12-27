#include "cRZAutoRefCount.h"
struct cIGZUnknown
{
    virtual bool QueryInterface(unsigned iid, void **object);
    virtual unsigned AddRef();
    virtual unsigned Release();
};
struct cISCLua_00418B50 : cIGZUnknown
{
    virtual void vfn_0x0c_00418B50(); virtual void vfn_0x10_00418B50(); virtual void vfn_0x14_00418B50(); virtual void vfn_0x18_00418B50();
    virtual void vfn_0x1c_00418B50(); virtual void vfn_0x20_00418B50(); virtual void vfn_0x24_00418B50(); virtual void vfn_0x28_00418B50();
    virtual void vfn_0x2c_00418B50();
    virtual int Type(int index); // +0x30
    virtual void vfn_0x34_00418B50(); virtual void vfn_0x38_00418B50(); virtual void vfn_0x3c_00418B50(); virtual void vfn_0x40_00418B50();
    virtual int Tag(int index); // +0x44
    virtual void vfn_0x48_00418B50(); virtual void vfn_0x4c_00418B50(); virtual void vfn_0x50_00418B50(); virtual void vfn_0x54_00418B50();
    virtual void vfn_0x58_00418B50(); virtual void vfn_0x5c_00418B50(); virtual void vfn_0x60_00418B50(); virtual void vfn_0x64_00418B50();
    virtual void vfn_0x68_00418B50(); virtual void vfn_0x6c_00418B50();
    virtual void *ToUserTag(int index); // +0x70
};
struct cSC4AdvisorSystem_00418B50 : cIGZUnknown
{
    virtual void vfn_0x0c_00418B50(); virtual void vfn_0x10_00418B50(); virtual void vfn_0x14_00418B50(); virtual void vfn_0x18_00418B50();
    virtual void vfn_0x1c_00418B50(); virtual void vfn_0x20_00418B50(); virtual void vfn_0x24_00418B50();
    virtual cISCLua_00418B50 *GetScriptingContext(); // +0x28
    virtual void vfn_0x2c_00418B50(); virtual void vfn_0x30_00418B50(); virtual void vfn_0x34_00418B50(); virtual void vfn_0x38_00418B50();
    virtual void vfn_0x3c_00418B50(); virtual void vfn_0x40_00418B50(); virtual void vfn_0x44_00418B50(); virtual void vfn_0x48_00418B50();
    virtual void vfn_0x4c_00418B50(); virtual void vfn_0x50_00418B50(); virtual void vfn_0x54_00418B50();
    virtual int GetDataTag(int kind); // +0x58
};
struct lua_State_00418B50;
extern cSC4AdvisorSystem_00418B50 *DAT_00b207c0_00418B50;
#pragma code_seg(".text$00418B50")
// __gc of the advisor objects handed to Lua
int gc_tag_method_00418B50(lua_State_00418B50 *state)
{
    cRZAutoRefCount<cISCLua_00418B50> lua;
    // the game keeps its script object in front of the Lua state
    cIGZUnknown *host = reinterpret_cast<cIGZUnknown **>(state)[-1];
    if (host)
        host->QueryInterface(0xea10c4a2, lua.AsPPVoid());
    cSC4AdvisorSystem_00418B50 *advisors = DAT_00b207c0_00418B50;
    if (advisors)
    {
        if (advisors->GetScriptingContext() == lua && lua->Type(-1) == 7)
        {
            if (lua->Tag(-1) == advisors->GetDataTag(0))
            {
                cIGZUnknown *object = static_cast<cIGZUnknown *>(lua->ToUserTag(-1));
                if (object)
                    object->Release();
            }
            else if (lua->Tag(-1) == advisors->GetDataTag(1))
            {
                cIGZUnknown *object = static_cast<cIGZUnknown *>(lua->ToUserTag(-1));
                if (object)
                    object->Release();
            }
        }
    }
    return 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
