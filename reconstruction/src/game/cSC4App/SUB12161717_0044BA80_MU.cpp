// cSC4App::IsStartupResolutionOK (Mac name)
#define SC4_MODEL_RZSTRING_NV
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#include "models/RZString.h"
#include "cIGZFramework.h"
template<int N> struct Idx_0044BA80_0044BA80 {};
template<int N> struct Slots_0044BA80_0044BA80 : Slots_0044BA80_0044BA80<N-1> { virtual void f(Idx_0044BA80_0044BA80<N>); };
template<> struct Slots_0044BA80_0044BA80<0> { virtual void f(Idx_0044BA80_0044BA80<0>); };
struct cIGZCmdLine : Slots_0044BA80_0044BA80<7> {
    virtual bool GetString(cRZString* key, cRZString* value, bool caseInsensitive);   // +0x20
};
cIGZFramework* RZGetFramework_0044BA80_0044BA80();   // 008793EC
struct cSC4App_0044BA80_0044BA80 {
    bool IsStartupResolutionOK(unsigned width, unsigned height);
};
#pragma code_seg(".text$0044BA80")
bool cSC4App_0044BA80_0044BA80::IsStartupResolutionOK(unsigned width, unsigned height)
{
    cRZString value;
    cRZString key("CustomResolution");
    if (RZGetFramework_0044BA80_0044BA80()->CommandLine()->GetString(&key, &value, true))
    {
        value.MakeLower();
        if (value == "on" || value == "enabled")
            return true;
    }
    if (height >= 600)
    {
        if (width >= 800 && height == 600)
            return true;
        if (width >= 1024 && height == 768)
            return true;
        if (width >= 1152 && height == 864)
            return true;
        if (width >= 1280 && height == 1024)
            return true;
        if (width >= 1600 && height == 1200)
            return true;
        if (width >= 1800 && height == 1440)
            return true;
        if (width >= 2048 && height == 1536)
            return true;
    }
    return false;
}
#pragma code_seg()
// submitted: noratheexplora
