// cGZLuaScriptServer_008B4210::GetBreakpointEntryList (class tables, slot 18): the breakpoints of one script that lie in one source file.
#include <string.h>
#include <string>
#include <list>
#include <map>
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZFramework.h"

#include <new>

cIGZFramework *RZGetFramework();
struct cIGZAllocatorService_008B4210 {
	virtual void vfn_0x00_008B4210(); virtual void vfn_0x04_008B4210(); virtual void vfn_0x08_008B4210();
	virtual void *Allocate(uint32_t n);
	virtual void Deallocate(void *p);
};
struct AllocHold_008B4210 { cIGZAllocatorService_008B4210 *p; ~AllocHold_008B4210(); };   // 0x411870
extern cIGZAllocatorService_008B4210 *gLuaAllocService_008B4210;   // 0xB5C42C

template <class T> class LuaAlloc_008B4210
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef LuaAlloc_008B4210<U> other; };
	LuaAlloc_008B4210() {}
	LuaAlloc_008B4210(const LuaAlloc_008B4210 &) {}
	template <class U> LuaAlloc_008B4210(const LuaAlloc_008B4210<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService_008B4210 *Service_008B4210()
	{
		if (gLuaAllocService_008B4210 == 0)
		{
			AllocHold_008B4210 hold;
			hold.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&hold.p);
			gLuaAllocService_008B4210 = hold.p;
		}
		return gLuaAllocService_008B4210;
	}
	T *allocate(size_type n, const void * = 0) { return (T *)Service_008B4210()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service_008B4210()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const LuaAlloc_008B4210<T> &, const LuaAlloc_008B4210<U> &) { return true; }
template <class T, class U> inline bool operator!=(const LuaAlloc_008B4210<T> &, const LuaAlloc_008B4210<U> &) { return false; }

struct sBreakpoint_008B4210
{
	int key;
	cRZString source;
	int line;
	bool enabled;
	cRZString condition;
	sBreakpoint_008B4210();
	sBreakpoint_008B4210(const sBreakpoint_008B4210 &other);
};
typedef std::list<sBreakpoint_008B4210, LuaAlloc_008B4210<sBreakpoint_008B4210> > BreakpointList_008B4210;

// one running script (0x54 bytes; the integrated copy with its destructor is in LuaDbgTypes80.cpp)
struct cScriptInfo_008B4210
{
	char pad_0x00[0x50];
	BreakpointList_008B4210 breakpoints;   // +0x50
};

class cGZLuaScriptServer_008B4210
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	cScriptInfo_008B4210 *FindScriptInfo_008B4210(uint32_t scriptID)
	{
		std::map<uint32_t, cScriptInfo_008B4210 *>::iterator script = scripts.find(scriptID);
		if (script != scripts.end())
			return script->second;
		return 0;
	}
	bool GetBreakpointEntryList(uint32_t scriptID, const cIGZString &source, BreakpointList_008B4210 &entries);

	char pad_0x04[0x3c - 4];
	std::map<uint32_t, cScriptInfo_008B4210 *> scripts;   // +0x3c
};
#pragma code_seg(".text$008B4210")
bool cGZLuaScriptServer_008B4210::GetBreakpointEntryList(uint32_t scriptID, const cIGZString &source, BreakpointList_008B4210 &entries)
{
	cScriptInfo_008B4210 *info = FindScriptInfo_008B4210(scriptID);
	entries.clear();
	if (info)
	{
		for (BreakpointList_008B4210::iterator breakpoint = info->breakpoints.begin(); breakpoint != info->breakpoints.end(); ++breakpoint)
		{
			sBreakpoint_008B4210 &entry = *breakpoint;
			if (entry.source.IsEqual(source, false))
				entries.push_back(entry);
		}
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
