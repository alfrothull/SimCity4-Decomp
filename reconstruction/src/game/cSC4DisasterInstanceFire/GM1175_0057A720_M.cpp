#include <list>
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"

cIGZFramework *RZGetFramework_0057A720();   // 0x008793EC

struct tAllocatorServicePtr_0057A720
{
	tAllocatorServicePtr_0057A720() : service(0)
	{
		cIGZFramework *framework = RZGetFramework_0057A720();
		if (framework)
			framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&service);
	}
	~tAllocatorServicePtr_0057A720();   // 0x00411870
	cIGZAllocatorService *service;
};

extern cIGZAllocatorService *gNodeAllocator_0057A720;   // 0x00B207E4

inline cIGZAllocatorService *GetNodeAllocator_0057A720()
{
	if (!gNodeAllocator_0057A720)
	{
		tAllocatorServicePtr_0057A720 allocator;
		gNodeAllocator_0057A720 = allocator.service;
	}
	return gNodeAllocator_0057A720;
}

template <class T>
class tNodeAllocator_0057A720
{
public:
	typedef T value_type;
	typedef T *pointer;
	typedef const T *const_pointer;
	typedef T &reference;
	typedef const T &const_reference;
	typedef unsigned int size_type;
	typedef int difference_type;
	template <class U> struct rebind { typedef tNodeAllocator_0057A720<U> other; };

	tNodeAllocator_0057A720() {}
	template <class U> tNodeAllocator_0057A720(const tNodeAllocator_0057A720<U> &) {}
	pointer allocate(size_type count, const void * = 0) { return (pointer)GetNodeAllocator_0057A720()->Allocate(count * sizeof(T)); }
	void deallocate(pointer memory, size_type) { GetNodeAllocator_0057A720()->Deallocate(memory); }
};

class cOccupant_0057A720
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

typedef std::list<cOccupant_0057A720 *, tNodeAllocator_0057A720<cOccupant_0057A720 *> > tOccupantList_0057A720;

class cFire_0057A720
{
public:
	void ReleaseSomeOccupants();
	void RemoveOccupant(cOccupant_0057A720 *occupant);   // 0x005796E0

private:
	char pad_0x00[0xec];
	tOccupantList_0057A720 occupants;   // +0xec
};

#pragma code_seg(".text$0057A720")
void cFire_0057A720::ReleaseSomeOccupants()
{
	int count = 0;
	while (!occupants.empty())
	{
		tOccupantList_0057A720::iterator first = occupants.begin();
		cOccupant_0057A720 *occupant = *first;
		RemoveOccupant(occupant);
		occupant->Release();
		occupants.erase(first);
		if (++count > 4)
			break;
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
