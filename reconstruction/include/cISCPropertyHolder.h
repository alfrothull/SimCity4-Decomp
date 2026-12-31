#ifndef SC4_CISCPROPERTYHOLDER_H
#define SC4_CISCPROPERTYHOLDER_H
// cISCPropertyHolder (IID 0x25216283): 22 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 15, 14, 20, 19 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZString;
class cIGZUnknown;
class cIGZUnknownList;
class cIGZVariant;
class cISCProperty;

class cISCPropertyHolder : public cIGZUnknown
{
public:
	typedef void (*FunctionPtr1)(cISCProperty *, void *);
	typedef bool (*FunctionPtr2)(cISCProperty *, void *);

	virtual bool HasProperty(uint32_t dwProperty) const = 0;   // slot 3
	virtual bool GetPropertyList(cIGZUnknownList **ppList) const = 0;
	virtual cISCProperty *GetProperty(uint32_t dwProperty) const = 0;   // slot 9
	virtual bool GetProperty(uint32_t dwProperty, uint32_t &dwValueOut) const = 0;   // slot 8
	virtual bool GetProperty(uint32_t dwProperty, cIGZString &szValueOut) const = 0;   // slot 7
	virtual bool GetProperty(uint32_t dwProperty, uint32_t riid, void **ppvObj) const = 0;   // slot 6
	virtual bool GetProperty(uint32_t dwProperty, void *pUnknown, uint32_t &dwUnknownOut) const = 0;   // slot 5
	virtual void AddProperty(cISCProperty *pProperty, bool bUnknown) = 0;   // slot 15
	virtual void AddProperty(uint32_t dwProperty, const cIGZVariant *pVariant, bool bUnknown) = 0;   // slot 14
	virtual bool AddProperty(uint32_t dwProperty, uint32_t dwValue, bool bUnknown) = 0;   // slot 13
	virtual bool AddProperty(uint32_t dwProperty, const cIGZString &szValue, bool bUnknown) = 0;   // slot 12
	virtual bool AddProperty(uint32_t dwProperty, cIGZUnknown *pUnknown, bool bUnknown) = 0;   // slot 11
	virtual bool AddProperty(uint32_t dwProperty, void *pUnknown, uint32_t dwUnknown, bool bUnknown) = 0;   // slot 10
	virtual bool CopyAddProperty(cISCProperty *pProperty, bool bUnknown) = 0;
	virtual bool RemoveProperty(uint32_t dwProperty, bool bUnknown) = 0;
	virtual bool RemoveAllProperties(bool bUnknown) = 0;
	virtual void EnumProperties(FunctionPtr1 pFunction1, void *pData) const = 0;   // slot 20
	virtual void EnumProperties(FunctionPtr2 pFunction2, FunctionPtr1 pFunctionPipe, void *pData) const = 0;   // slot 19
	virtual bool CompactProperties() = 0;
};

#endif
