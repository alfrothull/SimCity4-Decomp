// Moves the neighbour deals of one region city from one list to another. 0x004A8EC0
#include <new>
#include <list>
#include <vector>
#include "cRZAutoRefCount.h"
#include "cISC4App.h"
#include "cISC4NeighborDeal.h"
#include "cISC4Region.h"
#include "gzcom.h"

typedef cRZAutoRefCount<cISC4NeighborDeal> DealRef_004A8EC0;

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

extern void *DAT_00b43cec_004A8EC0;
extern void *DAT_00b43d8c_004A8EC0;
extern cISC4App *DAT_00b43c94_004A8EC0;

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
        cISC4Region *grid = DAT_00b43c94_004A8EC0->GetRegion();
        void *currentCity = DAT_00b43c94_004A8EC0->GetRegionalCity();
        DealList_004A8EC0::iterator it = deals->begin();
        DealIteratorVector_004A8EC0 toErase;
        for (; it != deals->end(); ++it)
        {
            cISC4NeighborDeal *deal = *it;
            int x, z;
            deal->GetRegionCellOnCitySideOfConnection(x, z);
            void **first = reinterpret_cast<void **>(grid->GetCity(x, z));
            deal->GetRegionCellOnOtherSideOfConnection(x, z);
            void **second = reinterpret_cast<void **>(grid->GetCity(x, z));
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
