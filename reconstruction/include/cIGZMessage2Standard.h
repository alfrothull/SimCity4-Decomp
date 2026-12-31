#ifndef SC4_CIGZMESSAGE2STANDARD_H
#define SC4_CIGZMESSAGE2STANDARD_H
// cIGZMessage2Standard (IID 0x65297976): 37 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 35 is not the one of gzcom-dll: the program returns something else, or nothing.
#include "cIGZMessage2.h"

class cIGZSerializable;
class cIGZString;
class cIGZUnknown;

class cIGZMessage2Standard : public cIGZMessage2
{
public:
	virtual bool GetHasData1() const = 0;   // slot 8
	virtual void *GetData1() const = 0;
	virtual void *GetVoid1() const = 0;   // slot 10
	virtual void SetData1(void *ulData) = 0;
	virtual void SetVoid1(void *pData) = 0;
	virtual bool GetHasData2() const = 0;
	virtual void *GetData2() const = 0;
	virtual void *GetVoid2() const = 0;
	virtual void SetData2(void *ulData) = 0;
	virtual void SetVoid2(void *pData) = 0;
	virtual bool GetHasData3() const = 0;
	virtual void *GetData3() const = 0;
	virtual void *GetVoid3() const = 0;   // slot 20
	virtual void SetData3(void *ulData) = 0;
	virtual void SetVoid3(void *pData) = 0;
	virtual bool GetHasData4() const = 0;
	virtual void *GetData4() const = 0;
	virtual void *GetVoid4() const = 0;
	virtual void SetData4(void *ulData) = 0;
	virtual void SetVoid4(void *pData) = 0;
	virtual bool GetHasString() const = 0;
	virtual bool GetString(uint32_t dwMaxLen, void **ppStringOut) const = 0;
	virtual void SetString(cIGZString *pString) = 0;   // slot 30
	virtual bool GetHasIGZUnknown() const = 0;
	virtual cIGZUnknown *GetIGZUnknown() const = 0;
	virtual void SetIGZUnknown(cIGZUnknown *pObj) = 0;
	virtual bool GetHasExtra() const = 0;
	virtual bool GetExtra(uint32_t dwLen, void **ppOut) const = 0;
	virtual void SetExtra(cIGZSerializable *pSerializable) = 0;
};

#endif
