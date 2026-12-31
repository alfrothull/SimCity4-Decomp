#include <new>
#include <list>
#include <algorithm>
#include "cIGZFramework.h"
#include "cISC4Occupant.h"
// List allocator on the game's allocator service.
cIGZFramework *RZGetFramework();
class cIGZAllocatorService_006E1570_006E1570 {
public:
    virtual void vfn_0x00_006E1570_006E1570(); virtual void vfn_0x04_006E1570_006E1570(); virtual void vfn_0x08_006E1570_006E1570();
    virtual void *Allocate(unsigned int size);
    virtual void Deallocate(void *block);
};
struct AllocatorServiceHolder_006E1570_006E1570 { cIGZAllocatorService_006E1570_006E1570 *service; ~AllocatorServiceHolder_006E1570_006E1570(); };   // 00411870
extern cIGZAllocatorService_006E1570_006E1570 *DAT_00b207e4_006E1570;
template <class T> class ServiceAllocator_006E1570_006E1570 {
public:
    typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
    typedef T &reference; typedef const T &const_reference;
    typedef size_t size_type; typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef ServiceAllocator_006E1570_006E1570<U> other; };
    ServiceAllocator_006E1570_006E1570() {}
    ServiceAllocator_006E1570_006E1570(const ServiceAllocator_006E1570_006E1570 &) {}
    template <class U> ServiceAllocator_006E1570_006E1570(const ServiceAllocator_006E1570_006E1570<U> &) {}
    static cIGZAllocatorService_006E1570_006E1570 *Service_006E1570()
    {
        if (DAT_00b207e4_006E1570 == 0)
        {
            AllocatorServiceHolder_006E1570_006E1570 holder;
            holder.service = 0;
            cIGZFramework *framework = RZGetFramework();
            if (framework)
                framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, reinterpret_cast<void **>(&holder.service));
            DAT_00b207e4_006E1570 = holder.service;
        }
        return DAT_00b207e4_006E1570;
    }
    T *allocate(size_t count, const void * = 0) { return static_cast<T *>(Service_006E1570()->Allocate(count * sizeof(T))); }
    void deallocate(T *block, size_t) { Service_006E1570()->Deallocate(block); }
    size_t max_size() const { return size_t(-1) / sizeof(T); }
    void construct(T *place, const T &value) { new (place) T(value); }
    void destroy(T *place) { place->~T(); }
};
template <class T, class U> inline bool operator==(const ServiceAllocator_006E1570_006E1570<T> &, const ServiceAllocator_006E1570_006E1570<U> &) { return true; }
template <class T, class U> inline bool operator!=(const ServiceAllocator_006E1570_006E1570<T> &, const ServiceAllocator_006E1570_006E1570<U> &) { return false; }
class cISCPropertyHolder;
class cGZMessage {
public:
    cGZMessage();                         // 009134D6
    virtual bool QueryInterface(unsigned int iid, void **out);
    virtual unsigned int AddRef();
    virtual unsigned int Release();
    virtual void vfn_0x0C_006E1570_006E1570(); virtual void vfn_0x10_006E1570_006E1570();
    virtual void SetType(unsigned int type);   // +0x14
    virtual void vfn_0x18_006E1570_006E1570(); virtual void vfn_0x1C_006E1570_006E1570(); virtual void vfn_0x20_006E1570_006E1570(); virtual void vfn_0x24_006E1570_006E1570(); virtual void vfn_0x28_006E1570_006E1570(); virtual void vfn_0x2C_006E1570_006E1570(); virtual void vfn_0x30_006E1570_006E1570(); virtual void vfn_0x34_006E1570_006E1570(); virtual void vfn_0x38_006E1570_006E1570(); virtual void vfn_0x3C_006E1570_006E1570(); virtual void vfn_0x40_006E1570_006E1570(); virtual void vfn_0x44_006E1570_006E1570(); virtual void vfn_0x48_006E1570_006E1570(); virtual void vfn_0x4C_006E1570_006E1570(); virtual void vfn_0x50_006E1570_006E1570(); virtual void vfn_0x54_006E1570_006E1570(); virtual void vfn_0x58_006E1570(); virtual void vfn_0x5C_006E1570_006E1570(); virtual void vfn_0x60_006E1570_006E1570(); virtual void vfn_0x64_006E1570_006E1570(); virtual void vfn_0x68_006E1570_006E1570(); virtual void vfn_0x6C_006E1570_006E1570(); virtual void vfn_0x70_006E1570_006E1570(); virtual void vfn_0x74_006E1570_006E1570(); virtual void vfn_0x78_006E1570_006E1570(); virtual void vfn_0x7C_006E1570_006E1570(); virtual void vfn_0x80_006E1570_006E1570();
    virtual void SetData(void *data);     // +0x84
    static void *operator new(unsigned int size);   // 009133DA
    char pad_0x04[0x28];   // TODO(layout): only the size (0x2c) is known
};
class cIGZMessageServer_006E1570_006E1570 {
public:
    virtual void vfn_0x00_006E1570_006E1570(); virtual void vfn_0x04_006E1570_006E1570(); virtual void vfn_0x08_006E1570_006E1570(); virtual void vfn_0x0C_006E1570_006E1570();
    virtual void MessagePost(cGZMessage *message, int flags);   // +0x10
};
struct SC4Percentage_006E1570 { float value; SC4Percentage_006E1570() : value(0) {} };
struct sStationInfo_006E1570 { unsigned long id; int field_0x04[3]; long funding; int field_0x14[2]; SC4Percentage_006E1570 strength; };
class AnchorContainer_006E1570_006E1570 {
public:
    virtual void vfn_0x00_006E1570_006E1570(); virtual void vfn_0x04_006E1570_006E1570(); virtual void vfn_0x08_006E1570_006E1570(); virtual void vfn_0x0C_006E1570_006E1570(); virtual void vfn_0x10_006E1570_006E1570(); virtual void vfn_0x14_006E1570_006E1570(); virtual void vfn_0x18_006E1570_006E1570(); virtual void vfn_0x1C_006E1570_006E1570(); virtual void vfn_0x20_006E1570_006E1570(); virtual void vfn_0x24_006E1570_006E1570(); virtual void vfn_0x28_006E1570_006E1570(); virtual void vfn_0x2C_006E1570_006E1570(); virtual void vfn_0x30_006E1570_006E1570(); virtual void vfn_0x34_006E1570_006E1570(); virtual void vfn_0x38_006E1570_006E1570(); virtual void vfn_0x3C_006E1570_006E1570(); virtual void vfn_0x40_006E1570_006E1570(); virtual void vfn_0x44_006E1570_006E1570(); virtual void vfn_0x48_006E1570_006E1570(); virtual void vfn_0x4C_006E1570_006E1570(); virtual void vfn_0x50_006E1570_006E1570(); virtual void vfn_0x54_006E1570_006E1570();
    virtual void vfn_0x58_006E1570();
    virtual void vfn_0x5C(cISCPropertyHolder *properties, unsigned int type);
};
class AnchorManager_006E1570_006E1570 {
public:
    virtual void vfn_0x00_006E1570_006E1570(); virtual void vfn_0x04_006E1570_006E1570(); virtual void vfn_0x08_006E1570_006E1570(); virtual void vfn_0x0C_006E1570_006E1570(); virtual void vfn_0x10_006E1570_006E1570(); virtual void vfn_0x14_006E1570_006E1570(); virtual void vfn_0x18_006E1570_006E1570(); virtual void vfn_0x1C_006E1570_006E1570(); virtual void vfn_0x20_006E1570_006E1570(); virtual void vfn_0x24_006E1570_006E1570(); virtual void vfn_0x28_006E1570_006E1570(); virtual void vfn_0x2C_006E1570_006E1570(); virtual void vfn_0x30_006E1570_006E1570(); virtual void vfn_0x34_006E1570_006E1570(); virtual void vfn_0x38_006E1570_006E1570(); virtual void vfn_0x3C_006E1570_006E1570(); virtual void vfn_0x40_006E1570_006E1570(); virtual void vfn_0x44_006E1570_006E1570(); virtual void vfn_0x48_006E1570_006E1570(); virtual void vfn_0x4C_006E1570_006E1570(); virtual void vfn_0x50_006E1570_006E1570(); virtual void vfn_0x54_006E1570_006E1570(); virtual void vfn_0x58_006E1570(); virtual void vfn_0x5C_006E1570_006E1570(); virtual void vfn_0x60_006E1570_006E1570(); virtual void vfn_0x64_006E1570_006E1570(); virtual void vfn_0x68_006E1570_006E1570(); virtual void vfn_0x6C_006E1570_006E1570();
    virtual AnchorContainer_006E1570_006E1570 *GetContainer(unsigned long id);   // +0x70
    virtual void vfn_0x74_006E1570_006E1570(); virtual void vfn_0x78_006E1570_006E1570(); virtual void vfn_0x7C_006E1570_006E1570(); virtual void vfn_0x80_006E1570_006E1570(); virtual void vfn_0x84_006E1570_006E1570(); virtual void vfn_0x88_006E1570_006E1570(); virtual void vfn_0x8C_006E1570_006E1570(); virtual void vfn_0x90_006E1570_006E1570(); virtual void vfn_0x94_006E1570_006E1570(); virtual void vfn_0x98_006E1570_006E1570(); virtual void vfn_0x9C_006E1570_006E1570(); virtual void vfn_0xA0_006E1570_006E1570(); virtual void vfn_0xA4_006E1570_006E1570(); virtual void vfn_0xA8_006E1570_006E1570(); virtual void vfn_0xAC_006E1570_006E1570(); virtual void vfn_0xB0_006E1570_006E1570(); virtual void vfn_0xB4_006E1570_006E1570(); virtual void vfn_0xB8_006E1570_006E1570(); virtual void vfn_0xBC_006E1570_006E1570(); virtual void vfn_0xC0_006E1570_006E1570(); virtual void vfn_0xC4_006E1570_006E1570(); virtual void vfn_0xC8_006E1570_006E1570();
    virtual bool GetStation(cISCPropertyHolder *properties, unsigned int type, sStationInfo_006E1570 *info);   // +0xcc
};
typedef std::list<cISC4Occupant *, ServiceAllocator_006E1570_006E1570<cISC4Occupant *> > OccupantList_006E1570_006E1570;
class cISC4PoliceSimulator_006E1570_006E1570 {
public:
    virtual void vfn_0x00_006E1570_006E1570(); virtual void vfn_0x04_006E1570_006E1570(); virtual void vfn_0x08_006E1570_006E1570(); virtual void vfn_0x0C_006E1570_006E1570(); virtual void vfn_0x10_006E1570_006E1570(); virtual void vfn_0x14_006E1570_006E1570(); virtual void vfn_0x18_006E1570_006E1570(); virtual void vfn_0x1C_006E1570_006E1570(); virtual void vfn_0x20_006E1570_006E1570(); virtual void vfn_0x24_006E1570_006E1570(); virtual void vfn_0x28_006E1570_006E1570(); virtual void vfn_0x2C_006E1570_006E1570(); virtual void vfn_0x30_006E1570_006E1570(); virtual void vfn_0x34_006E1570_006E1570(); virtual void vfn_0x38_006E1570_006E1570(); virtual void vfn_0x3C_006E1570_006E1570(); virtual void vfn_0x40_006E1570_006E1570(); virtual void vfn_0x44_006E1570_006E1570(); virtual void vfn_0x48_006E1570_006E1570(); virtual void vfn_0x4C_006E1570_006E1570(); virtual void vfn_0x50_006E1570_006E1570(); virtual void vfn_0x54_006E1570_006E1570();
    virtual bool IsPoliceStation_006E1570(cISC4Occupant *occupant);   // +0x58
    unsigned int refCount;
};
class cSC4ProtectionSimulator_006E1570_006E1570 {
public:
    virtual void vfn_0x00_006E1570_006E1570(); virtual void vfn_0x04_006E1570_006E1570(); virtual void vfn_0x08_006E1570_006E1570(); virtual void vfn_0x0C_006E1570_006E1570(); virtual void vfn_0x10_006E1570_006E1570(); virtual void vfn_0x14_006E1570_006E1570(); virtual void vfn_0x18_006E1570_006E1570();
    virtual void DoOccupantInserted_006E1570(cISC4Occupant *occupant);    // +0x1c
    virtual void DoOccupantRemoved(cISC4Occupant *occupant);     // +0x20, 006F64F0
    char pad_0x04[0x68 - 4];   // TODO(layout): only the members used here are known
    cIGZMessageServer_006E1570_006E1570 *messageServer;
    AnchorManager_006E1570_006E1570 *anchors;
    char pad_0x70[0xcc - 0x70];
};
class cSC4PoliceSimulator_006E1570_006E1570 : public cISC4PoliceSimulator_006E1570_006E1570, public cSC4ProtectionSimulator_006E1570_006E1570 {
public:
    virtual bool IsPoliceStation_006E1570(cISC4Occupant *occupant);
    virtual void DoOccupantRemoved(cISC4Occupant *occupant);
    void UpdateJails_006E1570();   // 006E1240
    OccupantList_006E1570_006E1570 jails;      // +0xd4
    char pad_0xd8[0xf8 - 0xd8];
    OccupantList_006E1570_006E1570 anchored;   // +0xf8
};

#pragma code_seg(".text$006E1570")
void cSC4PoliceSimulator_006E1570_006E1570::DoOccupantRemoved(cISC4Occupant *occupant)
{
    if (occupant->GetType() != 0x278128a0)
        return;
    OccupantList_006E1570_006E1570::iterator anchor = std::find(anchored.begin(), anchored.end(), occupant);
    if (anchor != anchored.end())
    {
        (*anchor)->Release();
        anchored.erase(anchor);
    }
    OccupantList_006E1570_006E1570::iterator jail = std::find(jails.begin(), jails.end(), occupant);
    if (jail != jails.end())
    {
        occupant->AddRef();
        (*jail)->Release();
        jails.erase(jail);
        cISCPropertyHolder *properties = occupant->AsPropertyHolder();
        sStationInfo_006E1570 info;
        if (anchors->GetStation(properties, 0xea56768a, &info))
            anchors->GetContainer(info.id)->vfn_0x5C(properties, 0xea56768a);
        UpdateJails_006E1570();
        occupant->Release();
    }
    cSC4ProtectionSimulator_006E1570_006E1570::DoOccupantRemoved(occupant);
    if (IsPoliceStation_006E1570(occupant))
    {
        cGZMessage *message = new cGZMessage;
        if (message)
            message->AddRef();
        message->SetType(0xa949569a);
        message->SetData(static_cast<cISC4PoliceSimulator_006E1570_006E1570 *>(this));
        messageServer->MessagePost(message, 0);
        message->Release();
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
