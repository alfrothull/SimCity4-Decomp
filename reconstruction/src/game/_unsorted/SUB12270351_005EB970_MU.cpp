#include <hash_set>
typedef unsigned long uint32_t;

class cIGZOStream_005EB970;
class cIGZIStream_005EB970;
class cISC4Occupant_005EB970;

class cISC4OccupantFilter_005EB970
{
public:
    virtual bool QueryInterface(uint32_t riid, void **ppvObj);
    virtual uint32_t AddRef();
    virtual uint32_t Release();
    virtual bool vfn_0x0C_005EB970(cISC4Occupant_005EB970 *occupant);
    virtual bool vfn_0x10_005EB970(uint32_t type);
    virtual bool vfn_0x14_005EB970(uint32_t);
};

class cIGZSerializable_005EB970   // vtable 0x00A80784
{
public:
    virtual bool QueryInterface(uint32_t riid, void **ppvObj);
    virtual uint32_t AddRef();
    virtual uint32_t Release();
    virtual bool Write(cIGZOStream_005EB970 &stream) const;
    virtual bool Read(cIGZIStream_005EB970 &stream);
    virtual uint32_t GetGZCLSID() const;
};

class cSC4OccupantFilter_005EB970 : public cISC4OccupantFilter_005EB970, public cIGZSerializable_005EB970   // vtable 0x00AA42C8
{
public:
    cSC4OccupantFilter_005EB970() : mnRefCount_005EB970(0) {}
    virtual ~cSC4OccupantFilter_005EB970();   // slot 6

protected:
    uint32_t mnRefCount_005EB970;
};

class cSC4OccupantTypesFilterHashed_005EB970 : public cSC4OccupantFilter_005EB970   // vtables 0x00A8EE38, 0x00A8EE20
{
public:
    virtual ~cSC4OccupantTypesFilterHashed_005EB970();
    virtual bool vfn_0x10_005EB970(uint32_t type);
    virtual bool Write(cIGZOStream_005EB970 &stream) const;
    virtual bool Read(cIGZIStream_005EB970 &stream);
    virtual uint32_t GetGZCLSID() const;

private:
    std::hash_set<unsigned short> mTypes;
};

#pragma code_seg(".text$005EB970")
cISC4OccupantFilter_005EB970 *CreateOccupantTypesFilterHashed_005EB970()
{
    return new cSC4OccupantTypesFilterHashed_005EB970;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
