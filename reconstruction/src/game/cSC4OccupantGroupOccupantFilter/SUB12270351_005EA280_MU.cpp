#include <vector>
typedef unsigned long uint32_t;

class cIGZOStream_005EA280;
class cIGZIStream_005EA280;
class cISC4Occupant_005EA280;

class cISC4OccupantFilter_005EA280
{
public:
    virtual bool QueryInterface(uint32_t riid, void **ppvObj);
    virtual uint32_t AddRef();
    virtual uint32_t Release();
    virtual bool vfn_0x0C_005EA280(cISC4Occupant_005EA280 *occupant);
    virtual bool vfn_0x10_005EA280(uint32_t type);
    virtual bool vfn_0x14_005EA280(uint32_t);
};

class cIGZSerializable_005EA280   // vtable 0x00A80784
{
public:
    virtual bool QueryInterface(uint32_t riid, void **ppvObj);
    virtual uint32_t AddRef();
    virtual uint32_t Release();
    virtual bool Write(cIGZOStream_005EA280 &stream) const;
    virtual bool Read(cIGZIStream_005EA280 &stream);
    virtual uint32_t GetGZCLSID() const;
};

class cSC4OccupantFilter_005EA280 : public cISC4OccupantFilter_005EA280, public cIGZSerializable_005EA280   // vtable 0x00AA42C8
{
public:
    cSC4OccupantFilter_005EA280() : mnRefCount_005EA280(0) {}
    virtual ~cSC4OccupantFilter_005EA280();   // slot 6

protected:
    uint32_t mnRefCount_005EA280;
};

class cOccupantTypesFilter_005EA280 : public cSC4OccupantFilter_005EA280   // vtables 0x00AA4330, 0x00AA4318; own name unknown
{
public:
    cOccupantTypesFilter_005EA280(uint32_t type);
    virtual ~cOccupantTypesFilter_005EA280();
    virtual bool vfn_0x0C_005EA280(cISC4Occupant_005EA280 *occupant);
    virtual bool Write(cIGZOStream_005EA280 &stream) const;
    virtual bool Read(cIGZIStream_005EA280 &stream);
    virtual uint32_t GetGZCLSID() const;

private:
    std::vector<uint32_t> mTypes;
};

#pragma code_seg(".text$005EA280")
cOccupantTypesFilter_005EA280::cOccupantTypesFilter_005EA280(uint32_t type)
{
    if (type != 0)
        mTypes.push_back(type);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
