#include <list>
#include <string>
#include "cIGZFramework.h"
// codegen-only: novtable, the binary stores only the cRZString vtable where a cRZString is built in line; without the mark cl also stores the interface vtable
struct __declspec(novtable) cIGZString_00458100 {
    virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
};
class cRZString_00458100 : public cIGZString_00458100, public std::string {
public:
    cRZString_00458100() : refCount(0) {}
    cRZString_00458100(const cRZString_00458100& s, unsigned pos = 0, unsigned n = std::string::npos) : std::string(s, pos, n), refCount(0) {}
    cRZString_00458100(const std::string& s) : std::string(s), refCount(0) {}
    cRZString_00458100(const char* s) : std::string(s), refCount(0) {}
    cRZString_00458100& operator=(const cRZString_00458100& s) { std::string::operator=(s); return *this; }
    virtual ~cRZString_00458100() {}
    unsigned refCount;
};
cIGZFramework* RZGetFramework();
struct cIGZRegistry_00458100 {
    virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8();
    virtual bool Register(const cIGZString_00458100& name);   // +0xc
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual bool MakeRegistryName(const char* category, const cIGZString_00458100& key, const cIGZString_00458100& value, cIGZString_00458100& name);   // +0x18
};
struct cRegistryPtr_00458100 {
    cIGZRegistry_00458100* p;
    cRegistryPtr_00458100() : p(0) {}
    ~cRegistryPtr_00458100();   // 0x00456A60
    cIGZRegistry_00458100* operator->() { return p; }
};
extern unsigned DAT_00b21448_00458100;          // the groups that are open, one bit per name
extern const char* DAT_00b07f08_00458100[4];    // group names: packed exemplars, other exemplars, packed textures, other textures
extern bool DAT_00b07efc_00458100;              // packed exemplars wanted
extern bool DAT_00b07efd_00458100;              // packed textures wanted
extern const char* DAT_00b07f00_00458100;       // "CN_PDBS"
class cSC4App_00458100 {
public:
    static void RegisterDBSegmentCallback(cRZString_00458100* key, cRZString_00458100* value, void* context);
};

// Called for each entry of the section DBSegments of the ini file. BEGIN_GROUP and END_GROUP open and close a group; any
// other entry is registered unless it stands in a group for the kind of file that is not wanted.
#pragma code_seg(".text$00458100")
void cSC4App_00458100::RegisterDBSegmentCallback(cRZString_00458100* key, cRZString_00458100* value, void*)
{
    cRegistryPtr_00458100 registry;
    cIGZFramework* framework = RZGetFramework();
    if (framework)
        framework->GetSystemService(0x25076b9e, 0xa237613c, (void**)&registry);
    cRZString_00458100 registryName;
    static std::list<cRZString_00458100> groups;
    static cRZString_00458100 beginGroup("BEGIN_GROUP");
    static cRZString_00458100 endGroup("END_GROUP");
    if (*static_cast<std::string*>(key) == beginGroup) {
        groups.push_back(*value);
        for (int i = 0; i < 4; i++) {
            if (*static_cast<std::string*>(value) == DAT_00b07f08_00458100[i]) {
                DAT_00b21448_00458100 |= 1 << i;
                break;
            }
        }
        return;
    }
    if (*static_cast<std::string*>(key) == endGroup) {
        cRZString_00458100 last(groups.back());   // not used; the binary makes this copy as well
        for (int i = 0; i < 4; i++) {
            if (*static_cast<std::string*>(value) == DAT_00b07f08_00458100[i]) {
                DAT_00b21448_00458100 &= ~(1 << i);
                break;
            }
        }
        groups.pop_back();
        return;
    }
    if ((DAT_00b21448_00458100 & 1) && !DAT_00b07efc_00458100)
        return;
    if ((DAT_00b21448_00458100 & 2) && DAT_00b07efc_00458100)
        return;
    if ((DAT_00b21448_00458100 & 4) && !DAT_00b07efd_00458100)
        return;
    if ((DAT_00b21448_00458100 & 8) && DAT_00b07efd_00458100)
        return;
    if (!registry->MakeRegistryName(DAT_00b07f00_00458100, *key, *value, registryName))
        return;
    // this test is in the original, although nothing follows it (as in the sibling 00456AE0): only with it does cl call the
    // last destructor of registryName and merge the five early exits into one (00458443)
    if (!registry->Register(registryName))
        return;
}
#pragma code_seg()
