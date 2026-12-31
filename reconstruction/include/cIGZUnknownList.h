#ifndef SC4_CIGZUNKNOWNLIST_H
#define SC4_CIGZUNKNOWNLIST_H
// cIGZUnknownList: 18 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZUnknown;
class cIGZUnknownEnumerator;

class cIGZUnknownList : public cIGZUnknown
{
public:
	virtual size_t GetSize() = 0;   // slot 3
	virtual bool GetElement(uint32_t dwOffset, uint32_t riid, void **ppvObj) = 0;
	virtual bool EnumElements(cIGZUnknown &sEnum, cIGZUnknown *pUnknown, uint32_t riid) = 0;
	virtual bool Push_Front(cIGZUnknown *pElem) = 0;   // slot 7
	virtual bool Push_Front(const cIGZUnknownList &sList) = 0;   // slot 6
	virtual bool Push_Back(cIGZUnknown *pElem) = 0;   // slot 9
	virtual bool Push_Back(const cIGZUnknownList &sList) = 0;   // slot 8
	virtual bool Peek_Front(uint32_t riid, void **ppvObj) = 0;   // slot 10
	virtual bool Peek_Back(uint32_t riid, void **ppvObj) = 0;
	virtual bool Pop_Front(uint32_t riid, void **ppvObj) = 0;
	virtual bool Pop_Back(uint32_t riid, void **ppvObj) = 0;
	virtual bool Clear() = 0;
	virtual bool CopyFrom(const cIGZUnknownList &sList) = 0;
	virtual bool CreateClone(cIGZUnknownList **ppList) = 0;
	virtual bool ConstEnumElements(cIGZUnknownEnumerator &sEnum, cIGZUnknown *pUnknown, uint32_t riid) = 0;
};

#endif
