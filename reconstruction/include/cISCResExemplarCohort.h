#ifndef SC4_CISCRESEXEMPLARCOHORT_H
#define SC4_CISCRESEXEMPLARCOHORT_H
// cISCResExemplarCohort (IID 0x452160FB): 14 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 7 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "cIGZSerializable.h"

struct cGZPersistResourceKey;
class cISCPropertyHolder;

class cISCResExemplarCohort : public cIGZSerializable
{
public:
	virtual cISCResExemplarCohort *GetParent() = 0;   // slot 6
	virtual void SetParent(cISCResExemplarCohort *pCohort, bool bSendMsg) = 0;
	virtual cISCPropertyHolder *AsISCPropertyHolder() = 0;   // slot 9
	virtual cISCPropertyHolder *AsISCPropertyHolder() const = 0;   // slot 8
	virtual bool IsPropertyLocal(uint32_t dwProperty) = 0;   // slot 10
	virtual bool GetKey(cGZPersistResourceKey &sKey) = 0;
	virtual bool SetKey(const cGZPersistResourceKey &sKey) = 0;
	virtual bool CompactProperties() = 0;
};

#endif
