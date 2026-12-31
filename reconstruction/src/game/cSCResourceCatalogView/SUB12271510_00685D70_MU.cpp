#include <string.h>
#include <string>
#include <vector>
#include "gzcom.h"
#include "cGZPersistResourceKey.h"
#include "cRZFile.h"
#include "cIGZWin.h"

struct cRZPathParts_00685D70 {
    cRZPathParts_00685D70(const cRZString& path);
    ~cRZPathParts_00685D70();
    const cRZString& GetExtension();
    cRZString GetDriveAndDirectory();
    cRZString drive, directory, name, extension, full;
};
struct cISCResourceNamer_00685D70 : cIGZUnknown {
    virtual void vfn_0xc_00685D70(); virtual void vfn_0x10_00685D70(); virtual void vfn_0x14_00685D70(); virtual void vfn_0x18_00685D70(); virtual void vfn_0x1c_00685D70();
    virtual void vfn_0x20_00685D70(); virtual void vfn_0x24_00685D70(); virtual void vfn_0x28_00685D70(); virtual void vfn_0x2c_00685D70();
    virtual void vfn_0x30_00685D70(); virtual void vfn_0x34_00685D70(); virtual void vfn_0x38_00685D70(); virtual void vfn_0x3c_00685D70();
    virtual void vfn_0x40_00685D70(); virtual void vfn_0x44_00685D70();
    virtual bool GetFileName(const cGZPersistResourceKey& key, cIGZString& name);   // +0x48
};
struct cIGZPersistResourceManager_00685D70 : cIGZUnknown {
    virtual void vfn_0xc_00685D70(); virtual void vfn_0x10_00685D70(); virtual void vfn_0x14_00685D70();
    virtual bool GetResource(const cGZPersistResourceKey& key, unsigned iid, void** out, int a, int b);   // +0x18
    virtual void vfn_0x1c_00685D70(); virtual void vfn_0x20_00685D70(); virtual void vfn_0x24_00685D70(); virtual void vfn_0x28_00685D70(); virtual void vfn_0x2c_00685D70();
    virtual bool SaveResource(const cGZPersistResourceKey& key, cIGZUnknown* db);   // +0x30
    virtual void vfn_0x34_00685D70();
    virtual bool TestForKey(const cGZPersistResourceKey& key);   // +0x38
    virtual void vfn_0x3c_00685D70(); virtual void vfn_0x40_00685D70(); virtual void vfn_0x44_00685D70(); virtual void vfn_0x48_00685D70(); virtual void vfn_0x4c_00685D70();
    virtual void vfn_0x50_00685D70(); virtual void vfn_0x54_00685D70(); virtual void vfn_0x58_00685D70(); virtual void vfn_0x5c_00685D70();
    virtual void vfn_0x60_00685D70(); virtual void vfn_0x64_00685D70(); virtual void vfn_0x68_00685D70(); virtual void vfn_0x6c_00685D70();
    virtual void vfn_0x70_00685D70(); virtual void vfn_0x74_00685D70(); virtual void vfn_0x78_00685D70();
    virtual bool GetDBSegmentForGroup(unsigned group, cIGZUnknown** out);   // +0x7c
    virtual bool GetDBSegmentForKey(const cGZPersistResourceKey& key, cIGZUnknown** out);   // +0x80
};
extern cIGZPersistResourceManager_00685D70* DAT_00b43ca8_00685D70;
struct cIGZWinMgr : cIGZUnknown {
    virtual cIGZWin* GetMainWindow();   // +0xc
    virtual void vfn_0x10_00685D70(); virtual void vfn_0x14_00685D70(); virtual void vfn_0x18_00685D70(); virtual void vfn_0x1c_00685D70();
    virtual void vfn_0x20_00685D70(); virtual void vfn_0x24_00685D70(); virtual void vfn_0x28_00685D70(); virtual void vfn_0x2c_00685D70();
    virtual void vfn_0x30_00685D70(); virtual void vfn_0x34_00685D70(); virtual void vfn_0x38_00685D70(); virtual void vfn_0x3c_00685D70();
    virtual void vfn_0x40_00685D70(); virtual void vfn_0x44_00685D70(); virtual void vfn_0x48_00685D70(); virtual void vfn_0x4c_00685D70();
    virtual void vfn_0x50_00685D70(); virtual void vfn_0x54_00685D70(); virtual void vfn_0x58_00685D70(); virtual void vfn_0x5c_00685D70();
    virtual void vfn_0x60_00685D70(); virtual void vfn_0x64_00685D70(); virtual void vfn_0x68_00685D70(); virtual void vfn_0x6c_00685D70();
    virtual void vfn_0x70_00685D70(); virtual void vfn_0x74_00685D70(); virtual void vfn_0x78_00685D70(); virtual void vfn_0x7c_00685D70();
    virtual void vfn_0x80_00685D70(); virtual void vfn_0x84_00685D70(); virtual void vfn_0x88_00685D70(); virtual void vfn_0x8c_00685D70();
    virtual void vfn_0x90_00685D70(); virtual void vfn_0x94_00685D70(); virtual void vfn_0x98_00685D70(); virtual void vfn_0x9c_00685D70();
    virtual void vfn_0xa0_00685D70();
    virtual int DoModalWin(cIGZUnknown* dlg);   // +0xa4
};
class cSCResKeyInputView_00685D70 : public cIGZUnknown {
public:
    cSCResKeyInputView_00685D70(const cGZPersistResourceKey& key);
    virtual bool QueryInterface(uint32_t iid, void **out);
    virtual uint32_t AddRef();
    virtual uint32_t Release();
    virtual void vfn_0xc_00685D70(); virtual void vfn_0x10_00685D70();
    virtual void Shutdown();   // +0x14
    virtual void vfn_0x18_00685D70(); virtual void vfn_0x1c_00685D70();
    virtual void vfn_0x20_00685D70(); virtual void vfn_0x24_00685D70(); virtual void vfn_0x28_00685D70(); virtual void vfn_0x2c_00685D70();
    virtual void vfn_0x30_00685D70(); virtual void vfn_0x34_00685D70(); virtual void vfn_0x38_00685D70(); virtual void vfn_0x3c_00685D70();
    virtual void vfn_0x40_00685D70(); virtual void vfn_0x44_00685D70(); virtual void vfn_0x48_00685D70(); virtual void vfn_0x4c_00685D70();
    virtual void vfn_0x50_00685D70(); virtual void vfn_0x54_00685D70(); virtual void vfn_0x58_00685D70(); virtual void vfn_0x5c_00685D70();
    virtual void vfn_0x60_00685D70(); virtual void vfn_0x64_00685D70(); virtual void vfn_0x68_00685D70(); virtual void vfn_0x6c_00685D70();
    virtual void vfn_0x70_00685D70(); virtual void vfn_0x74_00685D70(); virtual void vfn_0x78_00685D70(); virtual void vfn_0x7c_00685D70();
    virtual void vfn_0x80_00685D70(); virtual void vfn_0x84_00685D70(); virtual void vfn_0x88_00685D70(); virtual void vfn_0x8c_00685D70();
    virtual void vfn_0x90_00685D70(); virtual void vfn_0x94_00685D70(); virtual void vfn_0x98_00685D70(); virtual void vfn_0x9c_00685D70();
    virtual void vfn_0xa0_00685D70(); virtual void vfn_0xa4_00685D70(); virtual void vfn_0xa8_00685D70(); virtual void vfn_0xac_00685D70();
    virtual void vfn_0xb0_00685D70(); virtual void vfn_0xb4_00685D70(); virtual void vfn_0xb8_00685D70(); virtual void vfn_0xbc_00685D70();
    virtual void vfn_0xc0_00685D70(); virtual void vfn_0xc4_00685D70(); virtual void vfn_0xc8_00685D70(); virtual void vfn_0xcc_00685D70();
    virtual void vfn_0xd0_00685D70(); virtual void vfn_0xd4_00685D70(); virtual void vfn_0xd8_00685D70();
    virtual bool SetArea(int x, int y, int w, int h);   // +0xdc
    virtual void GZWinMoveTo(int x, int y);             // +0xe0
    void* operator new(unsigned size);
    char pad_0x4[0xec - 0x4];
    cGZPersistResourceKey mKey;   // +0xec
    cRZString mName;              // +0xf8
    char pad_0x10c[0xc];

};
struct cIGZWinProc__00685D70 {
    virtual void vfn_0x0_00685D70(); virtual void vfn_0x4_00685D70(); virtual void vfn_0x8_00685D70(); virtual void vfn_0xc_00685D70();
    virtual void vfn_0x10_00685D70(); virtual void vfn_0x14_00685D70();
    virtual cIGZWinMgr* GetWinMgr();   // +0x18
};
struct cSCResourceViewBase__00685D70 { virtual void vfn_0x0_00685D70(); };
struct tCatalogEntry_00685D70 { unsigned type, group; char pad_0x8[0x18]; };
class cSCResourceCatalogView_00685D70 : public cSCResourceViewBase__00685D70, public cIGZWinProc__00685D70 {
public:
    bool addResource();
    void UpdateKeyList_00685D70(cGZPersistResourceKey* key);
    char pad_0x8[0xf4 - 0x8];
    unsigned mIndex;                       // +0xf4
    char pad_0xf8[8];
    std::vector<tCatalogEntry_00685D70> mEntries;   // +0x100
};
#pragma code_seg(".text$00685D70")
bool cSCResourceCatalogView_00685D70::addResource()
{
    cIGZPersistResourceManager_00685D70* rm = DAT_00b43ca8_00685D70;
    cGZPersistResourceKey key;
    if (mIndex >= mEntries.size())
        return false;
    key.group = mEntries[mIndex].group;
    key.type = mEntries[mIndex].type;
    key.instance = 1;
    cRZString name;
    cRZString fileName;
    bool ok;
    cSCResKeyInputView_00685D70* dlg = new cSCResKeyInputView_00685D70(key);
    dlg->AddRef();
    dlg->SetArea(0, 0, 0xe6, 0xc8);
    dlg->GZWinMoveTo((GetWinMgr()->GetMainWindow()->GetW() - 0xe6) / 2, (GetWinMgr()->GetMainWindow()->GetH() - 0xc8) / 2);
    if (GetWinMgr()->DoModalWin(dlg)) {
        ok = false;
    } else {
        key.type = dlg->mKey.type;
        key.group = dlg->mKey.group;
        key.instance = dlg->mKey.instance;
        static_cast<cIGZString &>(name) = dlg->mName;
        ok = true;
    }
    dlg->Shutdown();
    dlg->Release();
    ok = ok && !rm->TestForKey(key);
    if (!ok)
        return false;
    cIGZUnknown* res;
    ok = rm->GetResource(key, 0x456b8f1d, (void**)&res, 0, 0);
    if (ok) {
        cIGZUnknown* segment;
        if (!rm->GetDBSegmentForGroup(key.group, &segment)) {
            ok = false;
        } else {
            ok = rm->SaveResource(key, segment);
            if (rm->GetDBSegmentForKey(key, &segment)) {
                cISCResourceNamer_00685D70* namer;
                if (segment->QueryInterface(0x856c8cf7, (void**)&namer)) {
                    namer->GetFileName(key, fileName);
                    namer->Release();
                }
                segment->Release();
            }
            segment->Release();
        }
        res->Release();
        if (ok) {
            cRZPathParts_00685D70 parts(fileName);
            cRZString newPath_00685D70(parts.GetDriveAndDirectory());
            newPath_00685D70 += name;
            newPath_00685D70 += parts.GetExtension();
            cRZFile::Rename(fileName, newPath_00685D70);
            UpdateKeyList_00685D70(&key);
        }
    }
    return ok;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
