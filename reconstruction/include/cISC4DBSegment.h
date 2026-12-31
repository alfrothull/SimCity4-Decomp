#ifndef SC4_CISC4DBSEGMENT_H
#define SC4_CISC4DBSEGMENT_H
// cISC4DBSegment (IID 0x499899DA): 14 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

struct cGZPersistResourceKey;
class cIGZPersistDBSegment;
class cISC4COMSerializer;
class cISC4DBSegmentIStream;
class cISC4DBSegmentOStream;

class cISC4DBSegment : public cIGZUnknown
{
public:
	virtual cIGZPersistDBSegment *AsIGZPersistDBSegment() = 0;   // slot 3
	virtual cISC4COMSerializer *GetCOMSerializer() = 0;
	virtual bool OpenIStream(const cGZPersistResourceKey &key, cISC4DBSegmentIStream **ppStream) = 0;
	virtual void CloseIStream(cISC4DBSegmentIStream *pStream) = 0;
	virtual bool LoadClassObjects() = 0;
	virtual bool OpenOStream(const cGZPersistResourceKey &key, cISC4DBSegmentOStream **ppStream, bool bUnknown) = 0;
	virtual void CloseOStream(cISC4DBSegmentOStream *pStream) = 0;
	virtual bool SaveClassObjects() = 0;   // slot 10
	virtual uint32_t GetLastError() = 0;
	virtual float GetPercentageCompletion() = 0;
	virtual void SetPercentageCompletion(float percentage) = 0;
};

#endif
