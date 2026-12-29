#include "cRZAutoRefCount.h"

typedef unsigned int uint32_t;

class cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t id, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
class cIGZQueriedObject : public cIGZUnknown             // interface 0xab300b2b
{
public:
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
};
class cNestedHandler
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
struct tShortBuffer
{
	char buffer[0x14];
	int length;                                          // +0x14
	char *cursor;                                        // +0x18
	void Reset() { cursor = buffer; length = 0; }
};
class cHandler_00829A20
{
public:
	bool Handle(cIGZUnknown *first, cIGZUnknown *second, int value);
private:
	char pad_0x00[0x20];
	tShortBuffer text;                                   // +0x20
	char pad_0x3c[0x43c - 0x3c];
	cNestedHandler *nestedHandler;                       // +0x43c
	char pad_0x440[4];
	bool usesNestedHandler;                              // +0x444
};

#pragma code_seg(".text$00829A20")
// Passes the call on to the nested handler if there is one in use, else empties the buffer and calls
// interface 0xab300b2b of the second object.
bool cHandler_00829A20::Handle(cIGZUnknown *first, cIGZUnknown *second, int value)
{
	if (usesNestedHandler)
		return nestedHandler->vfn_0x18(first, second, value);
	text.Reset();
	cRZAutoRefCount<cIGZQueriedObject> object;
	second->QueryInterface(0xab300b2b, object.AsPPVoid());
	object->vfn_0x18();
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00829A20
