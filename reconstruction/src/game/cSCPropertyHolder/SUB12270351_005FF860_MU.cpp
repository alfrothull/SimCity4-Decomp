#include <vector>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

// the property objects come from a block pool (as in the integrated 0x005FDFD0)
struct cPoolNode_005FF860 { cPoolNode_005FF860 *next; };
struct cPoolRing_005FF860 { int field_0x00, field_0x04; cPoolNode_005FF860 *freeList; int count; };
struct cBlockPool_005FF860
{
	int field_0x00;
	cPoolRing_005FF860 *ring;
	cPoolNode_005FF860 *TakeBlock();                        // 0x0090CF9A
};
extern cBlockPool_005FF860 DAT_00b0a9e8_005FF860;

class cIGZString;
class cRZVariant                                   // constructor 0x009166D4
{
public:
	cRZVariant();
	virtual void vfn_0x00_005FF860();
	virtual void vfn_0x04_005FF860();
	virtual void vfn_0x08_005FF860();
	virtual void vfn_0x0c_005FF860();
	virtual void vfn_0x10_005FF860();
	virtual void vfn_0x14_005FF860();
	virtual void vfn_0x18_005FF860();
	virtual void vfn_0x1c_005FF860();
	virtual void vfn_0x20_005FF860();
	virtual void vfn_0x24_005FF860();
	virtual void vfn_0x28_005FF860();
	virtual void vfn_0x2c_005FF860();
	virtual void vfn_0x30_005FF860();
	virtual void vfn_0x34_005FF860();
	virtual void vfn_0x38_005FF860();
	virtual void vfn_0x3c_005FF860();
	virtual void vfn_0x40_005FF860();
	virtual void vfn_0x44_005FF860();
	virtual void vfn_0x48_005FF860();
	virtual void vfn_0x4c_005FF860();
	virtual void vfn_0x50_005FF860();
	virtual void vfn_0x54_005FF860();
	virtual void vfn_0x58_005FF860();
	virtual void vfn_0x5c_005FF860();
	virtual void vfn_0x60_005FF860();
	virtual void vfn_0x64_005FF860();
	virtual void vfn_0x68_005FF860();
	virtual void vfn_0x6c_005FF860();
	virtual void vfn_0x70_005FF860();
	virtual void vfn_0x74_005FF860();
	virtual void vfn_0x78_005FF860();
	virtual void vfn_0x7c_005FF860();
	virtual void vfn_0x80_005FF860();
	virtual void vfn_0x84_005FF860();
	virtual void vfn_0x88_005FF860();
	virtual void vfn_0x8c_005FF860();
	virtual void vfn_0x90_005FF860();
	virtual void vfn_0x94_005FF860();
	virtual void vfn_0x98_005FF860();
	virtual void vfn_0x9c_005FF860();
	virtual void vfn_0xa0_005FF860();
	virtual void vfn_0xa4_005FF860();
	virtual void vfn_0xa8_005FF860();
	virtual void vfn_0xac_005FF860();
	virtual void vfn_0xb0_005FF860();
	virtual void vfn_0xb4_005FF860();
	virtual void vfn_0xb8_005FF860();
	virtual void vfn_0xbc_005FF860();
	virtual void vfn_0xc0_005FF860();
	virtual void vfn_0xc4_005FF860();
	virtual void vfn_0xc8_005FF860();
	virtual void vfn_0xcc_005FF860();
	virtual void vfn_0xd0_005FF860();
	virtual void vfn_0xd4_005FF860();
	virtual void vfn_0xd8_005FF860();
	virtual void vfn_0xdc_005FF860();
	virtual void SetValue(const cIGZString &value);     // +0xe0
private:
	int field_0x04[4];
};

class cISCProperty_005FF860 : public cIGZUnknown            // vtable 0x00AA6C54
{
public:
	virtual uint32_t GetPropertyID_005FF860() = 0;
	virtual void vfn_0x10_005FF860() = 0;
	virtual cRZVariant *GetPropertyValue() = 0;    // +0x14
	virtual void vfn_0x18_005FF860() = 0;
	virtual void vfn_0x1c_005FF860() = 0;
	virtual void vfn_0x20_005FF860() = 0;
	virtual void vfn_0x24_005FF860() = 0;
	virtual void vfn_0x28_005FF860() = 0;
	virtual void vfn_0x2c_005FF860() = 0;
};

class cSCBaseProperty_005FF860 : public cISCProperty_005FF860, public cRZVariant   // vtables 0x00AA6988, 0x00AA6788
{
public:
	cSCBaseProperty_005FF860(uint32_t id) : propertyID_005FF860(id) {}
	static void *operator new(size_t)
	{
		cPoolNode_005FF860 *node = DAT_00b0a9e8_005FF860.ring->freeList;
		if (node == 0)
			node = DAT_00b0a9e8_005FF860.TakeBlock();
		DAT_00b0a9e8_005FF860.ring->freeList = node->next;
		DAT_00b0a9e8_005FF860.ring->count++;
		return node;
	}
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t GetPropertyID_005FF860();
	virtual void vfn_0x10_005FF860();
	virtual cRZVariant *GetPropertyValue();
	virtual void vfn_0x18_005FF860();
	virtual void vfn_0x1c_005FF860();
	virtual void vfn_0x20_005FF860();
	virtual void vfn_0x24_005FF860();
	virtual void vfn_0x28_005FF860();
	virtual void vfn_0x2c_005FF860();
private:
	uint32_t propertyID_005FF860;                           // +0x18
};

struct tPropertyEntry_005FF860
{
	uint32_t id;
	cRZAutoRefCount<cISCProperty_005FF860> property;

	tPropertyEntry_005FF860() {}
	tPropertyEntry_005FF860(const tPropertyEntry_005FF860 &other) : id(other.id), property(other.property.p) {}
	tPropertyEntry_005FF860 &operator=(const tPropertyEntry_005FF860 &other)
	{
		id = other.id;
		property = other.property.p;
		return *this;
	}
};
struct tPropertyEntryLess_005FF860
{
	bool operator()(const tPropertyEntry_005FF860 &a, const tPropertyEntry_005FF860 &b) const { return a.id < b.id; }
};

class cSCPropertyHolder_005FF860 : public cIGZUnknown
{
public:
	void AddProperty(uint32_t id, const cIGZString &value, bool unused);
private:
	uint32_t refCount;                             // +0x04
	std::vector<tPropertyEntry_005FF860> properties;        // +0x08, sorted by id
};

#pragma code_seg(".text$005FF860")
void cSCPropertyHolder_005FF860::AddProperty(uint32_t id, const cIGZString &value, bool unused)
{
	tPropertyEntry_005FF860 entry;
	entry.id = id;
	// (a named object: the binary passes it without writing it first, a temporary `tPropertyEntryLess_005FF860()` is zeroed)
	tPropertyEntryLess_005FF860 less;
	std::vector<tPropertyEntry_005FF860>::iterator last = properties.end();
	std::vector<tPropertyEntry_005FF860>::iterator it = std::lower_bound(properties.begin(), last, entry, less);
	if (it != last && it->id == id)
	{
		it->property->GetPropertyValue()->SetValue(value);
		return;
	}
	entry.property = new cSCBaseProperty_005FF860(id);
	entry.property->GetPropertyValue()->SetValue(value);
	properties.insert(it, entry);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
