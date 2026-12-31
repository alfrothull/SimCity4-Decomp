#include <string.h>
#include <string>
#include <list>
#include "cRZString.h"
#include "cIGZFramework.h"

#include <new>

cIGZFramework *RZGetFramework();
struct cIGZAllocatorService_008B42C0 {
	virtual void vfn_0x00_008B42C0(); virtual void vfn_0x04_008B42C0(); virtual void vfn_0x08_008B42C0();
	virtual void *Allocate(uint32_t n);
	virtual void Deallocate(void *p);
};
struct AllocHold_008B42C0 { cIGZAllocatorService_008B42C0 *p; ~AllocHold_008B42C0(); };   // 0x411870
extern cIGZAllocatorService_008B42C0 *gLuaAllocService_008B42C0;   // 0xB5C42C

template <class T> class LuaAlloc_008B42C0
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef LuaAlloc_008B42C0<U> other; };
	LuaAlloc_008B42C0() {}
	LuaAlloc_008B42C0(const LuaAlloc_008B42C0 &) {}
	template <class U> LuaAlloc_008B42C0(const LuaAlloc_008B42C0<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService_008B42C0 *Service_008B42C0()
	{
		if (gLuaAllocService_008B42C0 == 0)
		{
			AllocHold_008B42C0 hold;
			hold.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&hold.p);
			gLuaAllocService_008B42C0 = hold.p;
		}
		return gLuaAllocService_008B42C0;
	}
	T *allocate(size_type n, const void * = 0) { return (T *)Service_008B42C0()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service_008B42C0()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const LuaAlloc_008B42C0<T> &, const LuaAlloc_008B42C0<U> &) { return true; }
template <class T, class U> inline bool operator!=(const LuaAlloc_008B42C0<T> &, const LuaAlloc_008B42C0<U> &) { return false; }

struct cIDebugKey_008B42C0
{
	virtual void vfn_0x00_008B42C0(); virtual void vfn_0x04_008B42C0(); virtual void vfn_0x08_008B42C0(); virtual void vfn_0x0c_008B42C0(); virtual void vfn_0x10_008B42C0();
	virtual void vfn_0x14_008B42C0(); virtual void vfn_0x18_008B42C0(); virtual void vfn_0x1c_008B42C0(); virtual void vfn_0x20_008B42C0(); virtual void vfn_0x24_008B42C0();
	virtual int GetKey();
};
struct sBreakpoint_008B42C0
{
	int key;
	cRZString source;
	int line;
	bool enabled;
	cRZString condition;
	sBreakpoint_008B42C0();
	sBreakpoint_008B42C0(const sBreakpoint_008B42C0 &other);
};
typedef std::list<sBreakpoint_008B42C0, LuaAlloc_008B42C0<sBreakpoint_008B42C0> > BreakpointList_008B42C0;
struct sDebugInfo_008B42C0 { cIDebugKey_008B42C0 *owner; char pad_0x4[0x50 - 4]; BreakpointList_008B42C0 breakpoints; };
struct cLuaDebugManager_008B42C0
{
	sBreakpoint_008B42C0 *GetBreakpoint(sDebugInfo_008B42C0 *info, const cIGZString &source, int line, bool create, bool *created);
};

#pragma code_seg(".text$008B42C0")
sBreakpoint_008B42C0 *cLuaDebugManager_008B42C0::GetBreakpoint(sDebugInfo_008B42C0 *info, const cIGZString &source, int line, bool create, bool *created)
{
	*created = false;
	if (info)
	{
		for (BreakpointList_008B42C0::iterator it = info->breakpoints.begin(); it != info->breakpoints.end(); ++it)
		{
			sBreakpoint_008B42C0 &breakpoint = *it;
			if (static_cast<cIGZString &>(breakpoint.source).IsEqual(source, false) && breakpoint.line == line)
				return &breakpoint;
		}
		if (create)
		{
			sBreakpoint_008B42C0 added;
			added.key = info->owner ? info->owner->GetKey() : -1;
			static_cast<cIGZString &>(added.source) = source;
			added.line = line;
			info->breakpoints.push_back(added);
			*created = true;
			return &info->breakpoints.back();
		}
	}
	return 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
