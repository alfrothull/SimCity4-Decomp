// cSC4ViewInputControlPlayerDrive_00563970::Shutdown: removes the commands, notifications and UI of the "drive it"
// view input control and drops everything Init (00565A10) acquired.
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"
#include <list>

#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

struct cIRef_00563970 { virtual bool QueryInterface(unsigned, void**); virtual unsigned AddRef(); virtual unsigned Release(); };

// Assignment order as in Init (00565A10): old pointer read, AddRef on the new object, store, Release on the old one.
template <class T> class cRefPtr_00563970
{
public:
    T *operator->() const { return p; }
    operator T *() const { return p; }
    cRefPtr_00563970 &operator=(T *object)
    {
        if (p != object)
        {
            T *old = p;
            if (object)
                object->AddRef();
            p = object;
            if (old)
                old->Release();
        }
        return *this;
    }

private:
    T *p;
};

struct cITarget_00563970 { int vp; int pad_0x4; };
struct cIMsgServ_00563970 { V4 V1 virtual bool AddNotification_00563970(cITarget_00563970*, unsigned); virtual bool RemoveNotification(cITarget_00563970*, unsigned); }; // +0x14/+0x18
struct cIStrList_00563970 { V4 V1 V1 virtual void Add(cRZString*); virtual void Remove(cRZString*); };                                    // +0x18/+0x1c
struct cIPanel_00563970 : cIRef_00563970 { V4 V4 V1 virtual void Stop(); V1 V1 virtual bool IsRunning(); };                                         // +0x30/+0x3c
struct cISub_00563970 : cIRef_00563970 { V4 V1 V1 V1 virtual void Detach(); };                                                                      // +0x28
struct cISC4CitySituationManager_00563970 { V16 V4 V4 V4 V1 V1 virtual bool Get(); };                                                         // +0x78
struct cISC4City_00563970 { V16 V16 V16 V1 virtual cISC4CitySituationManager_00563970* GetCitySituationManager(); };                                                                         // +0xc4
struct cIView_00563970;
struct cISC43DRender_00563970 { V16 V16 V1 virtual void RemoveViewObject(cIView_00563970*); };                                                                 // +0x84
struct cIHost_00563970 { V16 V16 virtual void Attach(cIRef_00563970*); V4 V4 virtual void Remove(unsigned); V4 V4 V4 V1 virtual void Show(int); }; // +0x80/+0xa4/+0xdc
struct cICmdTable_00563970 { struct Entry_00563970 { unsigned id; int a, b; }; };
struct cIUI_00563970 { V4 V1 V1 virtual void Set(int); };                                                                                     // +0x18
struct cIWin_00563970 : cIRef_00563970 { void FUN_0046d3a0(int, bool); };
struct cIView_00563970 : cIRef_00563970 { void FUN_00563730(); };

struct cCmdSvc_00563970 { V4 V4 V1 V1 virtual void RemoveCommands(cICmdTable_00563970::Entry_00563970*, int); };                                              // +0x28
struct cFW_00563970 { V4 V1 virtual bool GetSystemService(unsigned, unsigned, void*); };                                                    // +0x14
class cCommandServicePtr_00563970
{
public:
    cCommandServicePtr_00563970() : p(0) {}
    ~cCommandServicePtr_00563970();                                                            // 00562DD0
    cCmdSvc_00563970 *operator->() const { return p; }
    cCmdSvc_00563970 **AsPPObj() { return &p; }

private:
    cCmdSvc_00563970 *p;
};

cFW_00563970* __cdecl FUN_008793ec_00563970();
cIMsgServ_00563970* __cdecl FUN_00602600_00563970();
cIUI_00563970* __cdecl FUN_00602640_00563970();
cIStrList_00563970* __cdecl FUN_00913bee_00563970();
void __cdecl FUN_00506910_00563970();

extern cISC4City_00563970* DAT_00b43cec_00563970;
extern cISC43DRender_00563970* DAT_00b43dd0_00563970;
extern cIMsgServ_00563970* DAT_00b43ccc_00563970;
extern cICmdTable_00563970::Entry_00563970 DAT_00b0a110_00563970[3];

struct cSC4ViewInputControlPlayerDrive_00563970 {
    void* vp;
    bool initialized;               // +0x4
    char pad_0x5[0x17];
    cIHost_00563970* host;                   // +0x1c
    char pad_0x20[8];
    cITarget_00563970 target;                // +0x28
    cRefPtr_00563970<cIRef_00563970> field_0x30;             // +0x30
    cRefPtr_00563970<cIWin_00563970> window;             // +0x34
    char pad_0x38[0x28];
    cRefPtr_00563970<cIRef_00563970> field_0x60;             // +0x60
    std::list<cIRef_00563970*> refs;         // +0x64
    cIRef_00563970* scaleSrc;                // +0x68
    float scale;                    // +0x6c
    float invScale;                 // +0x70
    cRZString* string_0x74;
    cRZString* string_0x78;
    cRZString* string_0x7c;
    cRZString* string_0x80;
    cIRef_00563970* field_0x84;
    cIRef_00563970* field_0x88;
    cRefPtr_00563970<cISub_00563970> control_0x8c, control_0x90, control_0x94, control_0x98;
    cRefPtr_00563970<cIView_00563970> view;           // +0x9c
    cRefPtr_00563970<cIPanel_00563970> panel;
    char pad_0xa4[8];
    cRefPtr_00563970<cIRef_00563970> field_0xac, field_0xb0;
    cIRef_00563970* createdObject;                    // +0xb4
    cIRef_00563970* cursorObject;                     // +0xb8

    void FUN_00562fd0_00563970();
    void FUN_00563330_00563970();
    void BaseShutdown_00563970();            // 0x5FAFD0
    bool Shutdown();
};

#pragma code_seg(".text$00563970")
bool cSC4ViewInputControlPlayerDrive_00563970::Shutdown()
{
    if (initialized)
    {
        initialized = false;
        cCommandServicePtr_00563970 commands;
        if (cFW_00563970* framework = FUN_008793ec_00563970())
        {
            framework->GetSystemService(0xeb903a32, 0xcb90253a, commands.AsPPObj());
        }
        commands->RemoveCommands(DAT_00b0a110_00563970, 3);
        if (host)
        {
            host->Attach(createdObject);
            if (cursorObject)
            {
                cursorObject->Release();
                cursorObject = 0;
            }
            if (createdObject)
            {
                createdObject->Release();
                createdObject = 0;
            }
        }
        if (window)
        {
            bool enabled = true;
            if (DAT_00b43cec_00563970)
            {
                cISC4CitySituationManager_00563970* options = DAT_00b43cec_00563970->GetCitySituationManager();
                if (options)
                {
                    enabled = options->Get();
                }
            }
            window->FUN_0046d3a0(4, enabled);
        }
        for (std::list<cIRef_00563970*>::iterator it = refs.begin(); it != refs.end(); ++it)
        {
            if (*it)
            {
                (*it)->Release();
            }
        }
        refs.clear();
        FUN_00562fd0_00563970();
        if (field_0x60)
        {
            field_0x60 = 0;
            host->Remove(0xab73510c);
        }
        if (panel && panel->IsRunning())
        {
            panel->Stop();
        }
        if (control_0x8c)
        {
            control_0x8c->Detach();
        }
        if (control_0x90)
        {
            control_0x90->Detach();
        }
        if (control_0x94)
        {
            control_0x94->Detach();
        }
        if (control_0x98)
        {
            control_0x98->Detach();
        }
        FUN_00563330_00563970();
        host->Show(0);
        panel = 0;
        field_0xac = 0;
        FUN_00602640_00563970()->Set(0);
        if (cIMsgServ_00563970* messageServer = DAT_00b43ccc_00563970)
        {
            messageServer->RemoveNotification(&target, 0xa6b79602);
            for (unsigned i = 0; i < 3; ++i)
                messageServer->RemoveNotification(&target, DAT_00b0a110_00563970[i].id);
        }
        if (view)
        {
            DAT_00b43dd0_00563970->RemoveViewObject(view);
            view->FUN_00563730();
            view = 0;
        }
        cIStrList_00563970* stringList = FUN_00913bee_00563970();
        if (stringList)
        {
            stringList->Remove(string_0x80);
            stringList->Remove(string_0x74);
            stringList->Remove(string_0x7c);
            stringList->Remove(string_0x78);
        }
        string_0x74->Release();
        string_0x74 = 0;
        string_0x80->Release();
        string_0x80 = 0;
        string_0x78->Release();
        string_0x78 = 0;
        string_0x7c->Release();
        string_0x7c = 0;
        host->Remove(0xab73510c);
        if (field_0x84)
        {
            field_0x84->Release();
            field_0x84 = 0;
        }
        if (field_0x88)
        {
            field_0x88->Release();
            field_0x88 = 0;
        }
        if (scaleSrc)
        {
            scaleSrc->Release();
            scaleSrc = 0;
        }
        FUN_00602600_00563970()->RemoveNotification(&target, 0xff);
        control_0x8c = 0;
        control_0x90 = 0;
        control_0x94 = 0;
        control_0x98 = 0;
        field_0x30 = 0;
        window = 0;
        field_0xb0 = 0;
        FUN_00506910_00563970();
        BaseShutdown_00563970();
    }
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
