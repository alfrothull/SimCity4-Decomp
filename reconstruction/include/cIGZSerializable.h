#ifndef SC4_CIGZSERIALIZABLE_H
#define SC4_CIGZSERIALIZABLE_H
// cIGZSerializable (IID 0xE4FDA3D4): 6 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZIStream;
class cIGZOStream;

class cIGZSerializable : public cIGZUnknown
{
public:
	virtual bool Write(cIGZOStream &gzOut) = 0;   // slot 3
	virtual bool Read(cIGZIStream &gzIn) = 0;
	virtual uint32_t GetGZCLSID() = 0;
};

#endif
