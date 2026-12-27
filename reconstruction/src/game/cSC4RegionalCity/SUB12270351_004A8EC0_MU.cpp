// Moves the neighbour deals of one region city from one list to another. 0x004A8EC0
#include <new>
#include <list>
#include <vector>

class cIGZUnknown
{
public:
    virtual bool QueryInterface(unsigned int iid, void **out);
    virtual unsigned int AddRef();
    virtual unsigned int Release();
};
class cISC4NeighborDeal_004A8EC0 : public cIGZUnknown
{
public:
    virtual void vfn_0x0c_004A8EC0();
    virtual void GetRegionCellOnCitySideOfConnection(int *x, int *z);          // +0x10
    virtual void vfn_0x14_004A8EC0();
    virtual void GetRegionCellOnOtherSideOfConnection(int *x, int *z);         // +0x18
};

template <class T> class cRZAutoRefCount
{
public:
    cRZAutoRefCount(T *object) : p(object) { p->AddRef(); }
    cRZAutoRefCount(const cRZAutoRefCount &other) : p(other.p) { p->AddRef(); }
    ~cRZAutoRefCount() { p->Release(); }
    operator T *() const { return p; }

private:
    T *p;
};

typedef cRZAutoRefCount<cISC4NeighborDeal_004A8EC0> DealRef_004A8EC0;

// codegen-only: the two PushBack members below are push_back of the STL containers with __forceinline. The binary expands every
// call; the plain push_back of std::list and std::vector stays a call here (137 lines off, as plain inline members also 137).
struct DealList_004A8EC0 : std::list<DealRef_004A8EC0>
{
    _Node *AllocateNode_004A8EC0(int count, int hint);           // 0x00420FD0, allocate() of the list's allocator
    iterator Erase(iterator position);                  // 0x004216E0
    __forceinline void PushBack(const value_type &value)
    {
        _STL::_List_node_base *end = this->_M_node._M_data;
        _Node *node = AllocateNode_004A8EC0(1, 0);
        new (&node->_M_data) value_type(value);
        _STL::_List_node_base *last = end->_M_prev;
        node->_M_next = end;
        node->_M_prev = last;
        last->_M_next = node;
        end->_M_prev = node;
    }
};
struct DealIteratorVector_004A8EC0 : std::vector<DealList_004A8EC0::iterator>
{
    __forceinline void PushBack(const value_type &value)
    {
        if (this->_M_finish != this->_M_end_of_storage._M_data)
        {
            _STL::_Construct(this->_M_finish, value);
            ++this->_M_finish;
        }
        else
            _M_insert_overflow(this->_M_finish, value, _STL::__false_type(), 1UL, true);   // 0x005BFE60
    }
};

class cSC4RegionCityGrid_004A8EC0
{
public:
    virtual void vfn_0x00_004A8EC0(); virtual void vfn_0x04_004A8EC0(); virtual void vfn_0x08_004A8EC0(); virtual void vfn_0x0c_004A8EC0();
    virtual void vfn_0x10_004A8EC0(); virtual void vfn_0x14_004A8EC0(); virtual void vfn_0x18_004A8EC0(); virtual void vfn_0x1c_004A8EC0();
    virtual void vfn_0x20_004A8EC0(); virtual void vfn_0x24_004A8EC0(); virtual void vfn_0x28_004A8EC0();
    virtual void **Lookup(int x, int z);                // +0x2c, cell of the grid: the city that covers it
};
class cISC4App_004A8EC0
{
public:
    virtual void vfn_0x00_004A8EC0(); virtual void vfn_0x04_004A8EC0(); virtual void vfn_0x08_004A8EC0(); virtual void vfn_0x0c_004A8EC0();
    virtual void vfn_0x10_004A8EC0(); virtual void vfn_0x14_004A8EC0(); virtual void vfn_0x18_004A8EC0(); virtual void vfn_0x1c_004A8EC0();
    virtual void vfn_0x20_004A8EC0(); virtual void vfn_0x24_004A8EC0(); virtual void vfn_0x28_004A8EC0(); virtual void vfn_0x2c_004A8EC0();
    virtual void vfn_0x30_004A8EC0(); virtual void vfn_0x34_004A8EC0(); virtual void vfn_0x38_004A8EC0(); virtual void vfn_0x3c_004A8EC0();
    virtual void vfn_0x40_004A8EC0(); virtual void vfn_0x44_004A8EC0(); virtual void vfn_0x48_004A8EC0(); virtual void vfn_0x4c_004A8EC0();
    virtual void vfn_0x50_004A8EC0(); virtual void vfn_0x54_004A8EC0(); virtual void vfn_0x58_004A8EC0(); virtual void vfn_0x5c_004A8EC0();
    virtual void vfn_0x60_004A8EC0(); virtual void vfn_0x64_004A8EC0(); virtual void vfn_0x68_004A8EC0(); virtual void vfn_0x6c_004A8EC0();
    virtual void vfn_0x70_004A8EC0(); virtual void vfn_0x74_004A8EC0(); virtual void vfn_0x78_004A8EC0(); virtual void vfn_0x7c_004A8EC0();
    virtual void vfn_0x80_004A8EC0(); virtual void vfn_0x84_004A8EC0(); virtual void vfn_0x88_004A8EC0();
    virtual cSC4RegionCityGrid_004A8EC0 *GetRegion();          // +0x8c
    virtual void *GetRegionalCity();                     // +0x90
};
extern void *DAT_00b43cec_004A8EC0;
extern void *DAT_00b43d8c_004A8EC0;
extern cISC4App_004A8EC0 *DAT_00b43c94_004A8EC0;

class cSC4RegionalCity_004A8EC0
{
public:
    void ExtractLocalDeals(DealList_004A8EC0 *deals, DealList_004A8EC0 *localDeals, bool removeLocal);
};

#pragma code_seg(".text$004A8EC0")
void cSC4RegionalCity_004A8EC0::ExtractLocalDeals(DealList_004A8EC0 *deals, DealList_004A8EC0 *localDeals, bool removeLocal)
{
    if (DAT_00b43cec_004A8EC0 && DAT_00b43d8c_004A8EC0)
    {
        cSC4RegionCityGrid_004A8EC0 *grid = DAT_00b43c94_004A8EC0->GetRegion();
        void *currentCity = DAT_00b43c94_004A8EC0->GetRegionalCity();
        DealList_004A8EC0::iterator it = deals->begin();
        DealIteratorVector_004A8EC0 toErase;
        for (; it != deals->end(); ++it)
        {
            cISC4NeighborDeal_004A8EC0 *deal = *it;
            int x, z;
            deal->GetRegionCellOnCitySideOfConnection(&x, &z);
            void **first = grid->Lookup(x, z);
            deal->GetRegionCellOnOtherSideOfConnection(&x, &z);
            void **second = grid->Lookup(x, z);
            if (first && second)
            {
                if ((this != currentCity && ((*first == currentCity && *second == this) || (*first == this && *second == currentCity)))
                    || (this == currentCity && (*first == currentCity || *second == currentCity)))
                {
                    localDeals->PushBack(deal);
                    if (removeLocal)
                        toErase.PushBack(it);
                }
            }
            else
            {
                toErase.PushBack(it);              // one end lies outside the region
            }
        }
        while (!toErase.empty())
        {
            deals->Erase(toErase.back());
            toErase.pop_back();
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
