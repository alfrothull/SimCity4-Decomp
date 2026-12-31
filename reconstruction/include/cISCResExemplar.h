#ifndef SC4_CISCRESEXEMPLAR_H
#define SC4_CISCRESEXEMPLAR_H
// cISCResExemplar (IID 0xA52160F5): 14 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 10 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "cIGZSerializable.h"

struct cGZPersistResourceKey;
class cISCPropertyHolder;
class cISCResExemplarCohort;

class cISCResExemplar : public cIGZSerializable
{
public:
	virtual cISCPropertyHolder *AsISCPropertyHolder() = 0;   // slot 7
	virtual cISCPropertyHolder *AsISCPropertyHolder() const = 0;   // slot 6
	virtual bool IsPropertyLocal(uint32_t dwProperty) = 0;
	virtual cISCResExemplarCohort *GetCohort() = 0;
	virtual void SetCohort(cISCResExemplarCohort *pCohort, bool bSendMsg) = 0;   // slot 10
	virtual bool GetKey(cGZPersistResourceKey &sKey) = 0;
	virtual bool SetKey(const cGZPersistResourceKey &sKey) = 0;
	virtual bool CompactProperties() = 0;
};

#endif
