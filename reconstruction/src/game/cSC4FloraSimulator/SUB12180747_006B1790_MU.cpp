#include <list>
#include <stddef.h>
#include <new>
#include "cRZAutoRefCount.h"
#include "cISC4FloraOccupant.h"
#include "cISC4Occupant.h"

template <class T> class SC4Alloc_006B1790_006B1790
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef SC4Alloc_006B1790_006B1790<U> other; };
	SC4Alloc_006B1790_006B1790() {}
	SC4Alloc_006B1790_006B1790(const SC4Alloc_006B1790_006B1790 &) {}
	template <class U> SC4Alloc_006B1790_006B1790(const SC4Alloc_006B1790_006B1790<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	T *allocate(size_type n, const void *hint = 0);
	void deallocate(T *p, size_type);
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const SC4Alloc_006B1790_006B1790<T> &, const SC4Alloc_006B1790_006B1790<U> &) { return true; }
template <class T, class U> inline bool operator!=(const SC4Alloc_006B1790_006B1790<T> &, const SC4Alloc_006B1790_006B1790<U> &) { return false; }

typedef std::list<cISC4Occupant *, SC4Alloc_006B1790_006B1790<cISC4Occupant *> > OccupantList_006B1790_006B1790;

class cSC4FloraSimulator_006B1790_006B1790
{
public:
	virtual void vfn_0x00_006B1790(); virtual void vfn_0x04_006B1790(); virtual void vfn_0x08_006B1790(); virtual void vfn_0x0c_006B1790();
	virtual void vfn_0x10_006B1790(); virtual void vfn_0x14_006B1790(); virtual void vfn_0x18_006B1790();
	virtual unsigned GetStaticFloraData_006B1790(unsigned type);   // +0x1c
	bool KillFloraOccupant(cISC4Occupant *occupant);
	char pad_0x04[0xa0];
	OccupantList_006B1790_006B1790 killed;   // +0xa4
};

#pragma code_seg(".text$006B1790")
bool cSC4FloraSimulator_006B1790_006B1790::KillFloraOccupant(cISC4Occupant *occupant)
{
	cRZAutoRefCount<cISC4FloraOccupant> flora;
	if (!occupant->QueryInterface(0xc83dd057, (void **)&flora.p))
		return false;
	if (!occupant->IsFlagSet(1))
		return false;
	if (flora->GetState() != 3) {
		flora->SetState(3);
		flora->SetFloraType(0x29cff3cb);
		flora->SetStaticFloraData(reinterpret_cast<cSC4StaticFloraData *>(GetStaticFloraData_006B1790(0x29cff3cb)));
		occupant->PostOccupantMessage(0x99ef1145, false);
		occupant->AddRef();
		killed.push_back(occupant);
	}
	return true;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
