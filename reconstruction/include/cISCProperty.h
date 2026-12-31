#ifndef SC4_CISCPROPERTY_H
#define SC4_CISCPROPERTY_H
// cISCProperty (IID 0x452160EC): 10 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZIStream;
class cIGZOStream;
class cIGZVariant;

class cISCProperty : public cIGZUnknown
{
public:
	virtual uint32_t GetPropertyID() const = 0;   // slot 3
	virtual void SetPropertyID(uint32_t value) = 0;
	virtual cIGZVariant *GetPropertyValue() = 0;   // slot 6
	virtual const cIGZVariant *GetPropertyValue() const = 0;   // slot 5
	virtual bool SetPropertyValue(const cIGZVariant &value) = 0;
	virtual bool Write(cIGZOStream &stream) const = 0;
	virtual bool Read(cIGZIStream &stream) = 0;
};

#endif
