#include <vector>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

// the property objects come from a block pool (as in the integrated 0x005FDFD0)
struct cPoolNode_005FFA40 { cPoolNode_005FFA40 *next; };
struct cPoolRing_005FFA40 { int field_0x00, field_0x04; cPoolNode_005FFA40 *freeList; int count; };
struct cBlockPool_005FFA40
{
	int field_0x00;
	cPoolRing_005FFA40 *ring;
	cPoolNode_005FFA40 *TakeBlock();                        // 0x0090CF9A
};
extern cBlockPool_005FFA40 DAT_00b0a9e8_005FFA40;

class cRZVariant                                   // constructor 0x009166D4
{
public:
	cRZVariant();
	virtual void vfn_0x00_005FFA40();
	virtual void vfn_0x04_005FFA40();
	virtual void vfn_0x08_005FFA40();
	virtual void vfn_0x0c_005FFA40();
	virtual void vfn_0x10_005FFA40();
	virtual void vfn_0x14_005FFA40();
	virtual void vfn_0x18_005FFA40();
	virtual void vfn_0x1c_005FFA40();
	virtual void vfn_0x20_005FFA40();
	virtual void vfn_0x24_005FFA40();
	virtual void vfn_0x28_005FFA40();
	virtual void vfn_0x2c_005FFA40();
	virtual void vfn_0x30_005FFA40();
	virtual void vfn_0x34_005FFA40();
	virtual void vfn_0x38_005FFA40();
	virtual void vfn_0x3c_005FFA40();
	virtual void vfn_0x40_005FFA40();
	virtual void vfn_0x44_005FFA40();
	virtual void vfn_0x48_005FFA40();
	virtual void vfn_0x4c_005FFA40();
	virtual void vfn_0x50_005FFA40();
	virtual void vfn_0x54_005FFA40();
	virtual void vfn_0x58_005FFA40();
	virtual void vfn_0x5c_005FFA40();
	virtual void vfn_0x60_005FFA40();
	virtual void vfn_0x64_005FFA40();
	virtual void vfn_0x68_005FFA40();
	virtual void vfn_0x6c_005FFA40();
	virtual void vfn_0x70_005FFA40();
	virtual void vfn_0x74_005FFA40();
	virtual void vfn_0x78_005FFA40();
	virtual void vfn_0x7c_005FFA40();
	virtual void vfn_0x80_005FFA40();
	virtual void vfn_0x84_005FFA40();
	virtual void vfn_0x88_005FFA40();
	virtual void vfn_0x8c_005FFA40();
	virtual void vfn_0x90_005FFA40();
	virtual void vfn_0x94_005FFA40();
	virtual void vfn_0x98_005FFA40();
	virtual void vfn_0x9c_005FFA40();
	virtual void vfn_0xa0_005FFA40();
	virtual void vfn_0xa4_005FFA40();
	virtual void vfn_0xa8_005FFA40();
	virtual void vfn_0xac_005FFA40();
	virtual void vfn_0xb0_005FFA40();
	virtual void vfn_0xb4_005FFA40();
	virtual void vfn_0xb8_005FFA40();
	virtual void vfn_0xbc_005FFA40();
	virtual void vfn_0xc0_005FFA40();
	virtual void vfn_0xc4_005FFA40();
	virtual void vfn_0xc8_005FFA40();
	virtual void vfn_0xcc_005FFA40();
	virtual void vfn_0xd0_005FFA40();
	virtual void vfn_0xd4_005FFA40();
	virtual void vfn_0xd8_005FFA40();
	virtual void vfn_0xdc_005FFA40();
	virtual void vfn_0xe0_005FFA40();
	virtual void vfn_0xe4_005FFA40();
	virtual void SetArray(uint32_t type, uint32_t count);     // +0xe8
private:
	int field_0x04[4];
};

class cISCProperty_005FFA40 : public cIGZUnknown            // vtable 0x00AA6C54
{
public:
	virtual uint32_t GetPropertyID_005FFA40() = 0;
	virtual void vfn_0x10_005FFA40() = 0;
	virtual cRZVariant *GetPropertyValue() = 0;    // +0x14
	virtual void vfn_0x18_005FFA40() = 0;
	virtual void vfn_0x1c_005FFA40() = 0;
	virtual void vfn_0x20_005FFA40() = 0;
	virtual void vfn_0x24_005FFA40() = 0;
	virtual void vfn_0x28_005FFA40() = 0;
	virtual void vfn_0x2c_005FFA40() = 0;
};

class cSCBaseProperty_005FFA40 : public cISCProperty_005FFA40, public cRZVariant   // vtables 0x00AA6988, 0x00AA6788
{
public:
	cSCBaseProperty_005FFA40(uint32_t id) : propertyID_005FFA40(id) {}
	static void *operator new(size_t)
	{
		cPoolNode_005FFA40 *node = DAT_00b0a9e8_005FFA40.ring->freeList;
		if (node == 0)
			node = DAT_00b0a9e8_005FFA40.TakeBlock();
		DAT_00b0a9e8_005FFA40.ring->freeList = node->next;
		DAT_00b0a9e8_005FFA40.ring->count++;
		return node;
	}
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t GetPropertyID_005FFA40();
	virtual void vfn_0x10_005FFA40();
	virtual cRZVariant *GetPropertyValue();
	virtual void vfn_0x18_005FFA40();
	virtual void vfn_0x1c_005FFA40();
	virtual void vfn_0x20_005FFA40();
	virtual void vfn_0x24_005FFA40();
	virtual void vfn_0x28_005FFA40();
	virtual void vfn_0x2c_005FFA40();
private:
	uint32_t propertyID_005FFA40;                           // +0x18
};

struct tPropertyEntry_005FFA40
{
	uint32_t id;
	cRZAutoRefCount<cISCProperty_005FFA40> property;

	tPropertyEntry_005FFA40() {}
	tPropertyEntry_005FFA40(const tPropertyEntry_005FFA40 &other) : id(other.id), property(other.property.p) {}
	tPropertyEntry_005FFA40 &operator=(const tPropertyEntry_005FFA40 &other)
	{
		id = other.id;
		property = other.property.p;
		return *this;
	}
};
struct tPropertyEntryLess_005FFA40
{
	bool operator()(const tPropertyEntry_005FFA40 &a, const tPropertyEntry_005FFA40 &b) const { return a.id < b.id; }
};

class cSCPropertyHolder_005FFA40 : public cIGZUnknown
{
public:
	void AddProperty(uint32_t id, uint32_t type, uint32_t count, bool unused);
private:
	uint32_t refCount;                             // +0x04
	std::vector<tPropertyEntry_005FFA40> properties;        // +0x08, sorted by id
};

#pragma code_seg(".text$005FFA40")
void cSCPropertyHolder_005FFA40::AddProperty(uint32_t id, uint32_t type, uint32_t count, bool unused)
{
	tPropertyEntry_005FFA40 entry;
	entry.id = id;
	// (a named object: the binary passes it without writing it first, a temporary `tPropertyEntryLess_005FFA40()` is zeroed)
	tPropertyEntryLess_005FFA40 less;
	std::vector<tPropertyEntry_005FFA40>::iterator last = properties.end();
	std::vector<tPropertyEntry_005FFA40>::iterator it = std::lower_bound(properties.begin(), last, entry, less);
	if (it != last && it->id == id)
	{
		it->property->GetPropertyValue()->SetArray(type, count);
		return;
	}
	entry.property = new cSCBaseProperty_005FFA40(id);
	entry.property->GetPropertyValue()->SetArray(type, count);
	properties.insert(it, entry);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
