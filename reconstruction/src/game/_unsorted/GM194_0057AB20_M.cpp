#include <list>
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"

cIGZFramework *RZGetFramework_0057AB20();   // 0x008793EC

struct tAllocatorServicePtr_0057AB20
{
	tAllocatorServicePtr_0057AB20() : service(0)
	{
		cIGZFramework *framework = RZGetFramework_0057AB20();
		if (framework)
			framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&service);
	}
	~tAllocatorServicePtr_0057AB20();   // 0x00411870
	cIGZAllocatorService *service;
};

extern cIGZAllocatorService *gNodeAllocator_0057AB20;   // 0x00B207E4

inline cIGZAllocatorService *GetNodeAllocator_0057AB20()
{
	if (!gNodeAllocator_0057AB20)
	{
		tAllocatorServicePtr_0057AB20 allocator;
		gNodeAllocator_0057AB20 = allocator.service;
	}
	return gNodeAllocator_0057AB20;
}

template <class T>
class tNodeAllocator_0057AB20
{
public:
	typedef T value_type;
	typedef T *pointer;
	typedef const T *const_pointer;
	typedef T &reference;
	typedef const T &const_reference;
	typedef unsigned int size_type;
	typedef int difference_type;
	template <class U> struct rebind { typedef tNodeAllocator_0057AB20<U> other; };

	tNodeAllocator_0057AB20() {}
	template <class U> tNodeAllocator_0057AB20(const tNodeAllocator_0057AB20<U> &) {}
	pointer allocate(size_type count, const void * = 0) { return (pointer)GetNodeAllocator_0057AB20()->Allocate(count * sizeof(T)); }
	void deallocate(pointer memory, size_type) { GetNodeAllocator_0057AB20()->Deallocate(memory); }
};

class cOccupant_0057AB20
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

typedef std::list<cOccupant_0057AB20 *, tNodeAllocator_0057AB20<cOccupant_0057AB20 *> > tOccupantList_0057AB20;

class cRandom_0057AB20
{
public:
	int Uniform(int range);   // 0x009136B1
};

class cFire_0057AB20
{
public:
	void AddOccupant(cOccupant_0057AB20 *occupant);

private:
	char pad_0x00[0x18];
	cRandom_0057AB20 random;            // +0x18
	char pad_0x19[0xd3];
	tOccupantList_0057AB20 occupants;   // +0xec
};

#pragma code_seg(".text$0057AB20")
// Inserts the occupant at a random place in the list.
void cFire_0057AB20::AddOccupant(cOccupant_0057AB20 *occupant)
{
	int index = 0;
	if (occupants.size())
		index = random.Uniform(occupants.size());
	tOccupantList_0057AB20::iterator position = occupants.begin();
	for (; index > 0; --index)
		++position;
	occupant->AddRef();
	occupants.insert(position, occupant);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
