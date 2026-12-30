#include <list>
#include <string>
// codegen-only: novtable, the binary stores only the cRZString vtable where a cRZString is built in line; without the mark cl also stores the interface vtable
struct __declspec(novtable) cIGZString {
    virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
};
class cRZString : public cIGZString, public std::string {
public:
    cRZString() : refCount(0) {}
    cRZString(const cRZString& s, unsigned pos = 0, unsigned n = std::string::npos) : std::string(s, pos, n), refCount(0) {}
    cRZString(const std::string& s) : std::string(s), refCount(0) {}
    cRZString(const char* s) : std::string(s), refCount(0) {}
    cRZString& operator=(const cRZString& s) { std::string::operator=(s); return *this; }
    virtual ~cRZString() {}
    unsigned refCount;
};
struct cIGZFramework {
    virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10();
    virtual bool GetSystemService(unsigned clsid, unsigned iid, void** out);   // +0x14
};
cIGZFramework* RZGetFramework();
struct cIGZRegistry {
    virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8();
    virtual bool Register(const cIGZString& name);   // +0xc
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual bool MakeRegistryName(const char* category, const cIGZString& key, const cIGZString& value, cIGZString& name);   // +0x18
};
struct cRegistryPtr {
    cIGZRegistry* p;
    cRegistryPtr() : p(0) {}
    ~cRegistryPtr();   // 0x00456A60
    cIGZRegistry* operator->() { return p; }
};
extern unsigned DAT_00b21448;          // the groups that are open, one bit per name
extern const char* DAT_00b07f08[4];    // group names: packed exemplars, other exemplars, packed textures, other textures
extern bool DAT_00b07efc;              // packed exemplars wanted
extern bool DAT_00b07efd;              // packed textures wanted
extern const char* DAT_00b07f00;       // "CN_PDBS"
class cSC4App {
public:
    static void RegisterDBSegmentCallback(cRZString* key, cRZString* value, void* context);
};

// Called for each entry of the section DBSegments of the ini file. BEGIN_GROUP and END_GROUP open and close a group; any
// other entry is registered unless it stands in a group for the kind of file that is not wanted.
#pragma code_seg(".text$00458100")
void cSC4App::RegisterDBSegmentCallback(cRZString* key, cRZString* value, void*)
{
    cRegistryPtr registry;
    cIGZFramework* framework = RZGetFramework();
    if (framework)
        framework->GetSystemService(0x25076b9e, 0xa237613c, (void**)&registry);
    cRZString registryName;
    static std::list<cRZString> groups;
    static cRZString beginGroup("BEGIN_GROUP");
    static cRZString endGroup("END_GROUP");
    if (*static_cast<std::string*>(key) == beginGroup) {
        groups.push_back(*value);
        for (int i = 0; i < 4; i++) {
            if (*static_cast<std::string*>(value) == DAT_00b07f08[i]) {
                DAT_00b21448 |= 1 << i;
                break;
            }
        }
        return;
    }
    if (*static_cast<std::string*>(key) == endGroup) {
        cRZString last(groups.back());   // not used; the binary makes this copy as well
        for (int i = 0; i < 4; i++) {
            if (*static_cast<std::string*>(value) == DAT_00b07f08[i]) {
                DAT_00b21448 &= ~(1 << i);
                break;
            }
        }
        groups.pop_back();
        return;
    }
    unsigned char openGroups = (unsigned char)DAT_00b21448;   // codegen-only: a byte; known only from the bytes
    if ((openGroups & 1) && !DAT_00b07efc)
        return;
    if ((openGroups & 2) && DAT_00b07efc)
        return;
    // codegen-only: this test in a named bool; known only from the bytes
    bool isUnwantedTexture = (openGroups & 4) && !DAT_00b07efd;
    if (isUnwantedTexture)
        return;
    if (!(openGroups & 8) || !DAT_00b07efd) {
        if (registry->MakeRegistryName(DAT_00b07f00, *key, *value, registryName))
            registry->Register(registryName);
        else
            return;   // codegen-only: leaves like the early returns above, through their exit; known only from the bytes
    }
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00458100
