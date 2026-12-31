#include <string>
#include "cRZString.h"
#include <list>
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"

cIGZFramework *RZGetFramework_004A51C0();   // 0x008793EC

struct tAllocatorServicePtr_004A51C0
{
	tAllocatorServicePtr_004A51C0() : service(0)
	{
		cIGZFramework *framework = RZGetFramework_004A51C0();
		if (framework)
			framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&service);
	}
	~tAllocatorServicePtr_004A51C0();   // 0x00411870
	cIGZAllocatorService *service;
};

extern cIGZAllocatorService *gNodeAllocator_004A51C0;   // 0x00B207E0

inline cIGZAllocatorService *GetNodeAllocator_004A51C0()
{
	if (!gNodeAllocator_004A51C0)
	{
		tAllocatorServicePtr_004A51C0 allocator;
		gNodeAllocator_004A51C0 = allocator.service;
	}
	return gNodeAllocator_004A51C0;
}

template <class T>
class tNodeAllocator_004A51C0
{
public:
	typedef T value_type;
	typedef T *pointer;
	typedef const T *const_pointer;
	typedef T &reference;
	typedef const T &const_reference;
	typedef unsigned int size_type;
	typedef int difference_type;
	template <class U> struct rebind { typedef tNodeAllocator_004A51C0<U> other; };

	tNodeAllocator_004A51C0() {}
	template <class U> tNodeAllocator_004A51C0(const tNodeAllocator_004A51C0<U> &) {}
	pointer allocate(size_type count, const void * = 0) { return (pointer)GetNodeAllocator_004A51C0()->Allocate(count * sizeof(T)); }
	void deallocate(pointer memory, size_type) { GetNodeAllocator_004A51C0()->Deallocate(memory); }
};

template <class T>
class tAutoPtr_004A51C0
{
public:
	tAutoPtr_004A51C0(const tAutoPtr_004A51C0 &other) : object(other.object)
	{
		if (object)
			object->AddRef();
	}
	~tAutoPtr_004A51C0()
	{
		if (object)
			object->Release();
	}
	T *operator->() const { return object; }

private:
	T *object;
};

class cRegionalCity_004A51C0
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
	virtual void vfn_0x0c();
	virtual void Load();                       // +0x10
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual int GetId();                       // +0x6c
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void GetPath(cRZString &path);   // +0x7c
	virtual void vfn_0x80();
	virtual void GetName(cRZString &name);   // +0x84
};

class cDirectory_004A51C0;

class cSC4Region_004A51C0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual cDirectory_004A51C0 *GetDirectory();      // +0x3c
};

class cRegionManager_004A51C0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void vfn_0x6c();
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void vfn_0x7c();
	virtual void vfn_0x80();
	virtual void vfn_0x84();
	virtual cSC4Region_004A51C0 *GetRegion();         // +0x88
};

extern cRegionManager_004A51C0 *gRegionManager_004A51C0;   // 0x00B43C94

void MakeCityPath_004A51C0(cDirectory_004A51C0 *directory, const cRZString &name, int id, cRZString &path);   // 0x005DC400
bool CopyFile_004A51C0(const cRZString &from, const cRZString &to, bool flag);                  // 0x0091A2F9
bool DeleteFile_004A51C0(const cRZString &path);                                                        // 0x0091A1A6

class cCityList_004A51C0
{
public:
	void MoveCityFiles();

private:
	char pad_0x00[0x40];
	std::list<tAutoPtr_004A51C0<cRegionalCity_004A51C0>, tNodeAllocator_004A51C0<tAutoPtr_004A51C0<cRegionalCity_004A51C0> > > cities;   // +0x40
};

#pragma code_seg(".text$004A51C0")
void cCityList_004A51C0::MoveCityFiles()
{
	while (!cities.empty())
	{
		tAutoPtr_004A51C0<cRegionalCity_004A51C0> city = cities.front();
		cities.pop_front();
		city->Load();
		cRZString oldPath, newPath;
		std::string unused;
		cRZString name;
		city->GetPath(oldPath);
		city->GetName(name);
		int id = city->GetId();
		MakeCityPath_004A51C0(gRegionManager_004A51C0->GetRegion()->GetDirectory(), name, id, newPath);
		if (CopyFile_004A51C0(oldPath, newPath, true))
			DeleteFile_004A51C0(oldPath);
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
