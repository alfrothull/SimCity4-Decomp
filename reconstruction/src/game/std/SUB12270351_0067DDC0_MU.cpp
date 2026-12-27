// cSCResExemplar_0067DDC0: rebuilds the merged property list from the parent's properties and the exemplar's own (0x0067DDC0).
#include <vector>
#include <algorithm>

typedef unsigned int uint32_t;

// Smart pointer that keeps a reference while it holds an object.
template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount(T *object = 0) : mObject(object)
	{
		if (mObject)
			mObject->AddRef();
	}
	cRZAutoRefCount(const cRZAutoRefCount &other) : mObject(other.mObject)
	{
		if (mObject)
			mObject->AddRef();
	}
	~cRZAutoRefCount()
	{
		if (mObject)
			mObject->Release();
	}
	cRZAutoRefCount &operator=(T *object)
	{
		T *old = mObject;
		if (object != old)
		{
			if (object)
				object->AddRef();
			mObject = object;
			if (old)
				old->Release();
		}
		return *this;
	}
	cRZAutoRefCount &operator=(const cRZAutoRefCount &other)
	{
		if (&other != this)
			*this = other.mObject;
		return *this;
	}

private:
	T *mObject;
};

class cISCProperty_0067DDC0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t GetPropertyID();                               // +0x0C
};
class cIGZQueue_0067DDC0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t Count();                                       // +0x0C
	virtual void vfn_0x10_0067DDC0(); virtual void vfn_0x14_0067DDC0(); virtual void vfn_0x18_0067DDC0(); virtual void vfn_0x1c_0067DDC0(); virtual void vfn_0x20_0067DDC0();
	virtual void vfn_0x24_0067DDC0(); virtual void vfn_0x28_0067DDC0(); virtual void vfn_0x2c_0067DDC0();
	virtual void Pop(uint32_t iid, void **out);                     // +0x30
};
class cISCPropertyHolder_0067DDC0
{
public:
	virtual void vfn_0x00_0067DDC0(); virtual void vfn_0x04_0067DDC0(); virtual void vfn_0x08_0067DDC0(); virtual void vfn_0x0c_0067DDC0();
	virtual bool GetPropertyList(cIGZQueue_0067DDC0 **properties);             // +0x10
};
class cISCResExemplar_0067DDC0
{
public:
	virtual void vfn_0x00_0067DDC0(); virtual void vfn_0x04_0067DDC0(); virtual void vfn_0x08_0067DDC0(); virtual void vfn_0x0c_0067DDC0(); virtual void vfn_0x10_0067DDC0();
	virtual void vfn_0x14_0067DDC0(); virtual void vfn_0x18_0067DDC0(); virtual void vfn_0x1c_0067DDC0(); virtual void vfn_0x20_0067DDC0();
	virtual cISCPropertyHolder_0067DDC0 *GetCohort();                 // +0x24
};

struct cPropertyEntry_0067DDC0
{
	cPropertyEntry_0067DDC0() {}
	uint32_t mID;
	cRZAutoRefCount<cISCProperty_0067DDC0> mProperty;
};
struct cPropertyEntryLess_0067DDC0
{
	bool operator()(const cPropertyEntry_0067DDC0 &a, const cPropertyEntry_0067DDC0 &b) const { return a.mID < b.mID; }
};
typedef std::vector<cPropertyEntry_0067DDC0> cPropertyList_0067DDC0;

class cSCResExemplar_0067DDC0
{
public:
	void MergeProperties(cPropertyList_0067DDC0 *merged);

	int pad_0x00[9];
	cPropertyList_0067DDC0 mProperties;         // +0x24
	cISCResExemplar_0067DDC0 *mParent;          // +0x30
	cPropertyList_0067DDC0 mMergedProperties;   // +0x34
};

#pragma code_seg(".text$0067DDC0")
void cSCResExemplar_0067DDC0::MergeProperties(cPropertyList_0067DDC0 *merged)
{
	if (!merged)
		merged = &mMergedProperties;
	if (!merged)
		return;
	merged->clear();
	merged->reserve(mProperties.size());
	if (mParent)
	{
		cIGZQueue_0067DDC0 *properties = 0;
		if (mParent->GetCohort()->GetPropertyList(&properties))
		{
			while (properties->Count() > 0)
			{
				cISCProperty_0067DDC0 *property;
				properties->Pop(0x452160ec, reinterpret_cast<void **>(&property));
				uint32_t id = property->GetPropertyID();
				cPropertyEntry_0067DDC0 entry;
				entry.mID = id;
				cPropertyEntryLess_0067DDC0 less;
				cPropertyList_0067DDC0::iterator last = merged->end();
				cPropertyList_0067DDC0::iterator it = std::lower_bound(merged->begin(), last, entry, less);
				if (it != last && it->mID == id)
					it->mProperty = property;
				else
				{
					entry.mProperty = property;
					merged->insert(it, entry);
				}
				property->Release();
			}
			properties->Release();
		}
	}
	for (cPropertyList_0067DDC0::iterator own = mProperties.begin(), ownEnd = mProperties.end(); own != ownEnd; ++own)
	{
		cPropertyEntryLess_0067DDC0 less;
		cPropertyList_0067DDC0::iterator last = merged->end();
		cPropertyList_0067DDC0::iterator it = std::lower_bound(merged->begin(), last, *own, less);
		if (it != last && it->mID == own->mID)
			it->mProperty = own->mProperty;
		else
			merged->insert(it, *own);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
