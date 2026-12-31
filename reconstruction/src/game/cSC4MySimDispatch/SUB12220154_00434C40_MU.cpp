#include <list>
#include <new>
#include <stddef.h>
#include "cRZAutoRefCount.h"
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cISC4App.h"
#include "cISC4City.h"
#include "cISC4NeighborConnection.h"
#include "cISC4Region.h"

cIGZFramework *RZGetFramework();
struct AllocHold_00434C40 { cIGZAllocatorService *p; ~AllocHold_00434C40(); };   // 0x411870
extern cIGZAllocatorService *gListAllocService_00434C40;   // 0xB207DC

template <class T> class ListAlloc_00434C40
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef ListAlloc_00434C40<U> other; };
	ListAlloc_00434C40() {}
	ListAlloc_00434C40(const ListAlloc_00434C40 &) {}
	template <class U> ListAlloc_00434C40(const ListAlloc_00434C40<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService *Service_00434C40()
	{
		if (gListAllocService_00434C40 == 0)
		{
			AllocHold_00434C40 hold;
			hold.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&hold.p);
			gListAllocService_00434C40 = hold.p;
		}
		return gListAllocService_00434C40;
	}
	T *allocate(size_type n, const void * = 0) { return (T *)Service_00434C40()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service_00434C40()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const ListAlloc_00434C40<T> &, const ListAlloc_00434C40<U> &) { return true; }
template <class T, class U> inline bool operator!=(const ListAlloc_00434C40<T> &, const ListAlloc_00434C40<U> &) { return false; }

extern cISC4App *DAT_00b43c94_00434C40;
extern cISC4City *DAT_00b43cec_00434C40;
extern int DAT_00b07dd0_00434C40[13];
typedef std::list<cRZAutoRefCount<cISC4NeighborConnection>, ListAlloc_00434C40<cRZAutoRefCount<cISC4NeighborConnection> > > ConnectionList_00434C40;

struct NeighborLocation_00434C40 { int pad_0x0; float x, z; int cellX, cellZ; int cityX, cityZ; char done; };
struct cSC4MySimDispatch_00434C40 { char updateNeighborLocation(int n, NeighborLocation_00434C40 *location); };

#pragma code_seg(".text$00434C40")
char cSC4MySimDispatch_00434C40::updateNeighborLocation(int n, NeighborLocation_00434C40 *location)
{
	if (location->done == 0)
	{
		int *city = reinterpret_cast<int *>(DAT_00b43c94_00434C40->GetRegion()->GetCity(location->cityX, location->cityZ));
		if (city && *city)
		{
			ConnectionList_00434C40 connections;
			while (!connections.empty())
			{
				cISC4NeighborConnection *connection = connections.front();
				bool found = false;
				for (int i = 0; i < 13 && !found; ++i)
					found = DAT_00b07dd0_00434C40[i] == connection->GetType();
				if (found && --n == 0)
				{
					if (!connection)
						break;
					connection->GetConnectionCell(location->cellX, location->cellZ);
					if (location->cellX < 0)
						location->cellX = 0;
					if (location->cellZ < 0)
						location->cellZ = 0;
					if (location->cellX >= DAT_00b43cec_00434C40->CellCountX())
						location->cellX = DAT_00b43cec_00434C40->CellCountX() - 1;
					if (location->cellZ >= DAT_00b43cec_00434C40->CellCountZ())
						location->cellZ = DAT_00b43cec_00434C40->CellCountZ() - 1;
					location->x = (float)(location->cellX << 4);
					location->z = (float)(location->cellZ << 4);
					return 1;
				}
				connections.pop_front();
			}
		}
	}
	return 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
