#include <hash_map>
#include "gzcom.h"

class cIGZQueriedObject_00829A20 : public cIGZUnknown             // interface 0xab300b2b
{
public:
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
};
class cNestedHandler_00829A20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual bool vfn_0x18(cIGZUnknown *first, cIGZUnknown *second, int value);
};
typedef std::hash_map<uint32_t, void *> tEntryMap_00829A20;
class cHandler_00829A20
{
public:
	bool Handle(cIGZUnknown *first, cIGZUnknown *second, int value);
private:
	char pad_0x00[0x20];
	tEntryMap_00829A20 entries;                           // +0x20
	tEntryMap_00829A20::iterator current;                // +0x34 (node, table)
	char pad_0x3c[0x43c - 0x3c];
	cNestedHandler_00829A20 *nestedHandler;                       // +0x43c
	char pad_0x440[4];
	bool usesNestedHandler;                              // +0x444
};

#pragma code_seg(".text$00829A20")
// Passes the call on to the nested handler if there is one in use, else sets the current entry to the end of the table and calls
// interface 0xab300b2b of the second object. The table is a hash_map (00829C30 is its erase, 00829F70 the constructor of this object);
// at 0082A402 the result of a find goes into +0x34 and +0x38, at 0082A77C that of an insert. The mapped type is not known here.
bool cHandler_00829A20::Handle(cIGZUnknown *first, cIGZUnknown *second, int value)
{
	if (usesNestedHandler)
		return nestedHandler->vfn_0x18(first, second, value);
	current = entries.end();
	cIGZQueriedObject_00829A20 *queried = 0;
	second->QueryInterface(0xab300b2b, (void **)&queried);
	queried->vfn_0x18();
	if (queried)
		queried->Release();
	return true;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
