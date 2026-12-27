#include <vector>
#include <algorithm>

typedef unsigned int uint32_t;

class cISCProperty_0067DAE0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outInterface) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual uint32_t GetPropertyID() = 0;                          // +0x0c
};

class cIGZPropertyEnumerator_0067DAE0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outInterface) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual uint32_t Count() = 0;                                  // +0x0c
	virtual void vfn_0x10_0067DAE0() = 0;
	virtual void vfn_0x14_0067DAE0() = 0;
	virtual void vfn_0x18_0067DAE0() = 0;
	virtual void vfn_0x1c_0067DAE0() = 0;
	virtual void vfn_0x20_0067DAE0() = 0;
	virtual void vfn_0x24_0067DAE0() = 0;
	virtual void vfn_0x28_0067DAE0() = 0;
	virtual void vfn_0x2c_0067DAE0() = 0;
	virtual void GetNext(uint32_t iid, void **outInterface) = 0;   // +0x30
};

class cISCPropertyHolder_0067DAE0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outInterface) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool HasProperty_0067DAE0(uint32_t id) = 0;                     // +0x0c
	virtual bool GetPropertyList(cIGZPropertyEnumerator_0067DAE0 **outList) = 0;   // +0x10
};

class cISCResExemplar_0067DAE0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outInterface) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void vfn_0x0c_0067DAE0() = 0;
	virtual void vfn_0x10_0067DAE0() = 0;
	virtual void vfn_0x14_0067DAE0() = 0;
	virtual void vfn_0x18_0067DAE0() = 0;
	virtual void vfn_0x1c_0067DAE0() = 0;
	virtual void vfn_0x20_0067DAE0() = 0;
	virtual cISCPropertyHolder_0067DAE0 *GetCohort() = 0;            // +0x24
};

// smart pointer with a copy constructor and an assignment that tests for itself
class cPropertyRef_0067DAE0
{
public:
	cPropertyRef_0067DAE0() : object(0) {}
	cPropertyRef_0067DAE0(const cPropertyRef_0067DAE0 &other) : object(other.object)
	{
		if (object)
			object->AddRef();
	}
	~cPropertyRef_0067DAE0()
	{
		if (object)
			object->Release();
	}
	cPropertyRef_0067DAE0 &operator=(cISCProperty_0067DAE0 *property)
	{
		cISCProperty_0067DAE0 *old = object;
		if (property != old)
		{
			if (property)
				property->AddRef();
			object = property;
			if (old)
				old->Release();
		}
		return *this;
	}
	cPropertyRef_0067DAE0 &operator=(const cPropertyRef_0067DAE0 &other)
	{
		if (&other != this)
			*this = other.object;
		return *this;
	}

	cISCProperty_0067DAE0 *object;
};

struct tPropertyEntry_0067DAE0
{
	tPropertyEntry_0067DAE0() {}

	uint32_t id;
	cPropertyRef_0067DAE0 property;
};
struct tPropertyLess_0067DAE0
{
	tPropertyLess_0067DAE0() {}   // the original pushes an uninitialised slot for the comparator: empty class with a constructor (as in 0067C6C0)
	bool operator()(const tPropertyEntry_0067DAE0 &a, const tPropertyEntry_0067DAE0 &b) const { return a.id < b.id; }
};

// class and member names inferred from 0067C6C0
class cSCResExemplar_0067DAE0
{
public:
	void CollectProperties(std::vector<tPropertyEntry_0067DAE0> *result);

	char pad_0x00[0x24];
	std::vector<tPropertyEntry_0067DAE0> ownProperties;                     // +0x24
	cISCResExemplar_0067DAE0 *cohort;                                       // +0x30
	std::vector<tPropertyEntry_0067DAE0> properties;                        // +0x34
};

#pragma code_seg(".text$0067DAE0")
// Fills the list with the properties of the cohort and puts the exemplar's own properties over them.
void cSCResExemplar_0067DAE0::CollectProperties(std::vector<tPropertyEntry_0067DAE0> *result)
{
	if (!result)
		result = &properties;
	if (!result)
		return;
	result->erase(result->begin(), result->end());
	if (cohort)
	{
		cIGZPropertyEnumerator_0067DAE0 *list = 0;
		if (cohort->GetCohort()->GetPropertyList(&list))
		{
			while (list->Count() > 0)
			{
				cISCProperty_0067DAE0 *property;
				list->GetNext(0x452160ec, (void **)&property);
				uint32_t id = property->GetPropertyID();
				tPropertyEntry_0067DAE0 entry;
				entry.id = id;
				std::vector<tPropertyEntry_0067DAE0>::iterator last = result->end();
				std::vector<tPropertyEntry_0067DAE0>::iterator found = std::lower_bound(result->begin(), last, entry, tPropertyLess_0067DAE0());
				if (found != last && found->id == id)
					found->property = property;
				else
				{
					entry.property = property;
					result->insert(found, entry);
				}
				property->Release();
			}
			list->Release();
		}
	}
	for (std::vector<tPropertyEntry_0067DAE0>::iterator it = ownProperties.begin(), end = ownProperties.end(); it != end; ++it)
	{
		std::vector<tPropertyEntry_0067DAE0>::iterator last = result->end();
		std::vector<tPropertyEntry_0067DAE0>::iterator found = std::lower_bound(result->begin(), last, *it, tPropertyLess_0067DAE0());
		if (found != last && found->id == it->id)
			found->property = it->property;
		else
			result->insert(found, *it);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
