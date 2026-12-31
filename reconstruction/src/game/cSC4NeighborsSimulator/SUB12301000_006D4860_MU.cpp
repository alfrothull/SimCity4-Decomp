// cSC4NeighborsSimulator::CreateConnection(ConnectionType, long x, long z, bool) (vtable 00AB1EE0 slot 6): adds the
// connection to the list, places its edge effect and posts a message.
// The four edges each work out the height of the effect themselves; the compiler joins the equal ends (0x006D4A10).
#include <list>
#include <stddef.h>
#include <new>
#include "gzcom.h"
#include "cS3DVector3.h"
#include "cRZAutoRefCount.h"
#include "cIGZMessageServer2.h"
#include "cISC4Occupant.h"
#include "cISC4PropManager.h"
#include "cISCPropertyHolder.h"
#include "cISTETerrain.h"

#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

// reference-holding pointer (copy adds a reference)

// GZ heap allocator of the game's STL containers; allocate() is out of line (00411B00)
template <class T> class cGZAllocator_006D4860
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef cGZAllocator_006D4860<U> other; };
	cGZAllocator_006D4860() {}
	cGZAllocator_006D4860(const cGZAllocator_006D4860 &) {}
	template <class U> cGZAllocator_006D4860(const cGZAllocator_006D4860<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	T *allocate(size_type n, const void *hint = 0);
	void deallocate(T *p, size_type);
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const cGZAllocator_006D4860<T> &, const cGZAllocator_006D4860<U> &) { return true; }
template <class T, class U> inline bool operator!=(const cGZAllocator_006D4860<T> &, const cGZAllocator_006D4860<U> &) { return false; }

struct cISC4Occupant_006D4860;
struct cISC4EdgeEffect_006D4860 {
    V1 V1 virtual uint32_t Release();                                                                     // +0x8
    virtual cISC4Occupant *GetNode();                                                                   // +0xc
    V4 V1 V1 virtual void SetDirection(long dir);                                                         // +0x28
};
struct cISC4CityGrid_006D4860 {
    V64 V16 V4 V4 V4 V1 virtual long GetCellCountX();                                                     // +0x174
    V1 V1 V1 virtual void CellCenter(long x, long z, float *outX, float *outZ);                          // +0x184
};
struct cISC4ConnectionOwner_006D4860 { V16 V4 V1 V1 virtual void AddConnection(struct cSC4NeighborConnection_006D4860 *c, bool add); };  // +0x58

// TODO(layout): MI class (four vtables); only the members written here are named
struct cSC4NeighborConnection_006D4860 {
    V1 virtual uint32_t AddRef();                                                                         // +0x4
    virtual uint32_t Release();                                                                           // +0x8
    V4 V1 V1 virtual cISC4ConnectionOwner_006D4860 *GetCityOnOtherSideOfConnection();                                                    // +0x24
    char pad_0x4[0x20];
    long type;          // 0x24
    long x;             // 0x28
    long z;             // 0x2c
    long cityX;         // 0x30
    long cityZ;         // 0x34
    char pad_0x38[0xc];
    cSC4NeighborConnection_006D4860();                                                                             // 006D4680
    void *operator new(unsigned size);                                                                    // 005E55E0
};

class cIGZMessage2 : public cIGZUnknown
{
public:
	cIGZMessage2();                    // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	char pad_0x4[0x2c - 4];
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType(uint32_t type);                 // +0x14
	virtual bool OpEq(const cIGZMessage2 &other) const;
	virtual bool OpLess(const cIGZMessage2 &other) const;
	virtual bool GetHasData1() const;
	virtual uint32_t GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1(uint32_t data);                // +0x2C
	virtual void SetVoid1(void *data);
	virtual bool GetHasData2() const;
	virtual uint32_t GetData2() const;
	virtual void *GetVoid2() const;
	virtual void SetData2(uint32_t data);                // +0x40
	virtual void SetVoid2(void *data);
	virtual bool GetHasData3() const;
	virtual uint32_t GetData3() const;
	virtual void *GetVoid3() const;
	virtual void SetData3(uint32_t data);                // +0x54
};
extern cIGZMessageServer2 *gMessageServer_006D4860;   // 0x00B43CCC

extern cISC4PropManager *DAT_00b43d10_006D4860;
extern cISTETerrain *DAT_00b43cf4_006D4860;
void __cdecl FUN_006ce820_006D4860(long x, long z, long *cityX, long *cityZ, long *unused);

typedef std::list<cRZAutoRefCount<cSC4NeighborConnection_006D4860>, cGZAllocator_006D4860<cRZAutoRefCount<cSC4NeighborConnection_006D4860> > > ConnectionList_006D4860;

struct cSC4NeighborsSimulator_006D4860 {
    V4 V4 V1 V1 virtual bool HasConnection(long type, long x, long z);                                     // +0x28
    char pad_0x4[0x10];
    cISC4CityGrid_006D4860 *grid;            // 0x14
    char pad_0x18[4];
    ConnectionList_006D4860 connections;     // 0x1c
    void CreateConnection(long type, long x, long z, bool flip);
};

#pragma code_seg(".text$006D4860")
void cSC4NeighborsSimulator_006D4860::CreateConnection(long type, long x, long z, bool flip)
{
    if (HasConnection(type, x, z))
        return;

    cSC4NeighborConnection_006D4860 *conn = new cSC4NeighborConnection_006D4860;
    connections.push_back(cRZAutoRefCount<cSC4NeighborConnection_006D4860>(conn));

    {
        long cityX, cityZ;
        FUN_006ce820_006D4860(x, z, &cityX, &cityZ, 0);
        conn->type = type;
        conn->x = x;
        conn->z = z;
        conn->cityX = cityX;
        conn->cityZ = cityZ;
    }
    cISC4ConnectionOwner_006D4860 *owner = conn->GetCityOnOtherSideOfConnection();
    if (owner)
        owner->AddConnection(conn, true);

    if (type != 9)
    {
        cISC4PropManager *effects = DAT_00b43d10_006D4860;
        cS3DVector3 pos;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        long dir;
        if (x < 0)
        {
            dir = flip ? 1 : 3;
            grid->CellCenter(x + 1, z, &pos.x, &pos.z);
            pos.y = DAT_00b43cf4_006D4860->GetAltitude(pos.x, pos.z);
            if (type == 3 || type == 7 || type == 11)
                pos.y += 15.5f;
        }
        else if (z < 0)
        {
            dir = flip ? 2 : 0;
            grid->CellCenter(x, z + 1, &pos.x, &pos.z);
            pos.y = DAT_00b43cf4_006D4860->GetAltitude(pos.x, pos.z);
            if (type == 3 || type == 7 || type == 11)
                pos.y += 15.5f;
        }
        else if (x >= grid->GetCellCountX())
        {
            dir = flip ? 3 : 1;
            grid->CellCenter(x - 1, z, &pos.x, &pos.z);
            pos.y = DAT_00b43cf4_006D4860->GetAltitude(pos.x, pos.z);
            if (type == 3 || type == 7 || type == 11)
                pos.y += 15.5f;
        }
        else
        {
            dir = flip ? 0 : 2;
            grid->CellCenter(x, z - 1, &pos.x, &pos.z);
            pos.y = DAT_00b43cf4_006D4860->GetAltitude(pos.x, pos.z);
            if (type == 3 || type == 7 || type == 11)
                pos.y += 15.5f;
        }

        cISC4EdgeEffect_006D4860 *effect = 0;
        if (effects->CreateProp(0x29f10000, reinterpret_cast<cISC4PropOccupant *&>(effect)))
        {
            effect->GetNode()->SetPosition(reinterpret_cast<const cS3DVector3 *>(&pos));
            effect->SetDirection(dir);
            cISCPropertyHolder *props = effect->GetNode()->AsPropertyHolder();
            props->AddProperty(0xcaa46595, 1, 0);
            switch (type)
            {
            case 5:
                props->AddProperty(0xcaa45670, 1, 0);
                props->AddProperty(0xcaa45672, 1, 0);
                break;
            case 6:
                props->AddProperty(0xcaa45670, 1, 0);
                props->AddProperty(0xcaa45671, 1, 0);
                break;
            }
            effects->AddCityProp(effect->GetNode());
            effect->Release();
        }
    }

    cIGZMessage2 *msg = new cIGZMessage2;
    msg->AddRef();
    msg->SetType(0x8a0d15da);
    msg->SetData1(type);
    msg->SetData2(x);
    msg->SetData3(z);
    gMessageServer_006D4860->MessagePost(msg, false);
    msg->Release();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
