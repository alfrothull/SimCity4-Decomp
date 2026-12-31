// cSC4VehicleManager_00561500: the start of automata at hospitals and schools follows their local funding.
#include <list>
#include <new>
#include <stddef.h>
#include <string>
#include <vector>
#include "gzcom.h"
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cISC4AutomataController.h"
#include "cISC4AutomataControllerManager.h"
#include "cISC4AutomataScriptSystem.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4ResidentialSimulator.h"

// codegen-only: novtable, the binary has no base vtable store where the cRZString is built in line; the plain cRZString.h was tested and stores it
class __declspec(novtable) cIGZUnknownNV { public: virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0; virtual uint32_t AddRef() = 0; virtual uint32_t Release() = 0; };
class __declspec(novtable) cIGZString : public cIGZUnknownNV
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString &operator=(const cIGZString &other) = 0;
	virtual void Copy(const cIGZString &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Append(const cIGZString &src) = 0;
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual void Sprintf(const char *format, ...) = 0;
};

class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1) : std::string(src, position, count), refCount(0) {}
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length) : std::string(src, length), refCount(0) {}
	cRZString(const cIGZString &src);
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src) : std::string(src), refCount(0) {}
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}

	void MakeLower();
	void Trim_00561500();   // 0x0090E8A6
	cRZString *Assign(const cRZString &src);   // 0x00424380 (out-of-line operator=)
	cRZString Mid(uint32_t position, uint32_t count) const;   // 0x0090EA57
	bool BeginsWith(const char *prefix, uint32_t length);   // 0x0090E443
	cRZString SplitToken(const char *delimiters);   // 0x0090E98C (d16)

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};

cIGZFramework *RZGetFramework();
struct AllocHold_00561500 { cIGZAllocatorService *p; ~AllocHold_00561500(); };   // 0x411870
extern cIGZAllocatorService *DAT_00b207e4_00561500;   // 0xB207E4

template <class T> class ListAlloc_00561500
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef ListAlloc_00561500<U> other; };
	ListAlloc_00561500() {}
	ListAlloc_00561500(const ListAlloc_00561500 &) {}
	template <class U> ListAlloc_00561500(const ListAlloc_00561500<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService *Service_00561500()
	{
		if (DAT_00b207e4_00561500 == 0)
		{
			AllocHold_00561500 hold;
			hold.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&hold.p);
			DAT_00b207e4_00561500 = hold.p;
		}
		return DAT_00b207e4_00561500;
	}
	T *allocate(size_type n, const void * = 0) { return (T *)Service_00561500()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service_00561500()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const ListAlloc_00561500<T> &, const ListAlloc_00561500<U> &) { return true; }
template <class T, class U> inline bool operator!=(const ListAlloc_00561500<T> &, const ListAlloc_00561500<U> &) { return false; }

class cISCPropertyHolder;
typedef std::list<cISC4Occupant *, ListAlloc_00561500<cISC4Occupant *> > OccupantList_00561500;

class cISC4DepartmentBudget
{
public:
	virtual void vfn_0x00_00561500();
	virtual void vfn_0x04_00561500();
	virtual void vfn_0x08_00561500();
	virtual void vfn_0x0c_00561500();
	virtual void vfn_0x10_00561500();
	virtual void vfn_0x14_00561500();
	virtual void vfn_0x18_00561500();
	virtual void vfn_0x1c_00561500();
	virtual void vfn_0x20_00561500();
	virtual void vfn_0x24_00561500();
	virtual void vfn_0x28_00561500();
	virtual void vfn_0x2c_00561500();
	virtual void vfn_0x30_00561500();
	virtual void vfn_0x34_00561500();
	virtual void vfn_0x38_00561500();
	virtual void vfn_0x3c_00561500();
	virtual void vfn_0x40_00561500();
	virtual void vfn_0x44_00561500();
	virtual void vfn_0x48_00561500();
	virtual void vfn_0x4c_00561500();
	virtual void vfn_0x50_00561500();
	virtual void vfn_0x54_00561500();
	virtual void vfn_0x58_00561500();
	virtual void vfn_0x5c_00561500();
	virtual void vfn_0x60_00561500();
	virtual void vfn_0x64_00561500();
	virtual const float &GetLocalFundingPercent(cISCPropertyHolder *holder, uint32_t lineItem) const;
	virtual void vfn_0x6c_00561500();
	virtual bool IsLocallyFundedObjectInDepartment(cISCPropertyHolder *holder, uint32_t lineItem) const;
};
struct tControllerTemplate;

extern cISC4City *DAT_00b43cec_00561500;
extern const char *DAT_00b0a0d0_00561500;
extern const char *DAT_00b0a0bc_00561500[];	// ends with 0
extern float DAT_00b22974_00561500;	// lowest funding that still counts

class cSC4VehicleManager_00561500
{
public:
	bool HandleFundsChanged();
private:
	char pad_0x00[0xa80];
	cISC4AutomataScriptSystem *mScriptSystem;
	cISC4AutomataControllerManager *mControllerManager;
};

#pragma code_seg(".text$00561500")
// The two returns at the end: with one return 31 rows differ, with an early exit in front 2 rows.
// Matched functions that need the same ending, which the plain single return does not give:
// 005560D0 (7 rows differ) and 00762570 (13 rows).
bool cSC4VehicleManager_00561500::HandleFundsChanged()
{
	cISC4ResidentialSimulator *residential = DAT_00b43cec_00561500->GetResidentialSimulator();
	cISC4BudgetSimulator *budget = DAT_00b43cec_00561500->GetBudgetSimulator();
	if (residential && budget)
	{
		bool funded;	// one variable for both loops: with one in each loop the stack slots differ
		tControllerTemplate *controllerTemplate;
		{
			cRZString templateName_00561500(DAT_00b0a0d0_00561500);
			controllerTemplate = mScriptSystem->GetControllerTemplate(templateName_00561500);
		}
		if (controllerTemplate)
		{
			OccupantList_00561500 hospitals;
			residential->GetHospitalBuildings(reinterpret_cast<std::list<cISC4Occupant *> &>(hospitals), 0);
			cISC4DepartmentBudget *department = budget->GetDepartmentBudget(0xaa538cb3);
			for (OccupantList_00561500::const_iterator it = hospitals.begin(); it != hospitals.end(); ++it)
			{
				cISC4Occupant *hospital = *it;
				funded = department->IsLocallyFundedObjectInDepartment(hospital->AsPropertyHolder(), 0xea56549e);
				if (funded)
					funded = department->GetLocalFundingPercent(hospital->AsPropertyHolder(), 0xea56549e) > DAT_00b22974_00561500;
				cISC4AutomataController *controller = mControllerManager->GetController(hospital, controllerTemplate);
				if (controller)
					controller->Activate(funded);
				hospital->Release();
			}
		}
		OccupantList_00561500 schools;
		residential->GetSchoolBuildings(reinterpret_cast<std::list<cISC4Occupant *> &>(schools), 0);
		cISC4DepartmentBudget *department = budget->GetDepartmentBudget(0x4a538cc6);
		for (OccupantList_00561500::const_iterator it = schools.begin(); it != schools.end(); ++it)
		{
			cISC4Occupant *school = *it;
			funded = department->IsLocallyFundedObjectInDepartment(school->AsPropertyHolder(), 0x4a5654ba);
			if (funded)
				funded = department->GetLocalFundingPercent(school->AsPropertyHolder(), 0x4a5654ba) > DAT_00b22974_00561500;
			const char *name;
			for (int i = 0; (name = DAT_00b0a0bc_00561500[i]) != 0; ++i)
			{
				cISC4AutomataController *controller = mControllerManager->GetController(school, cRZString(name));
				if (controller)
					controller->Activate(funded);
			}
			school->Release();
		}
		return true;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
