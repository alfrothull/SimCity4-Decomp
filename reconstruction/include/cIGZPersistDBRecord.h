#ifndef SC4_CIGZPERSISTDBRECORD_H
#define SC4_CIGZPERSISTDBRECORD_H
// cIGZPersistDBRecord (IID 0xE56B8F03): 13 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 11, 12 is not the one of gzcom-dll: the program returns something else, or nothing.
#include "gzcom.h"

struct cGZPersistResourceKey;

class cIGZPersistDBRecord : public cIGZUnknown
{
public:
	virtual cGZPersistResourceKey GetKey() const = 0;   // slot 3; by value: the Mac build has no argument
	virtual uint16_t GetAccessFlags() const = 0;
	virtual bool Close() = 0;
	virtual bool GetFieldVoid(void *, uint32_t) = 0;
	virtual bool SetFieldVoid(const void *, uint32_t) = 0;
	virtual uint32_t GetSize() = 0;
	virtual bool SetSize(uint32_t) = 0;
	virtual uint32_t GetPosition() = 0;   // slot 10
	virtual bool SeekAbsolute(uint32_t) = 0;
	virtual bool SeekRelative(int32_t) = 0;
};

#endif
