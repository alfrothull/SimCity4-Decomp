#ifndef SC4_CIGZDBSERIALRECORDASIGZFILE_H
#define SC4_CIGZDBSERIALRECORDASIGZFILE_H
// cIGZDBSerialRecordAsIGZFile (IID 0x8A32C0AC): 6 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZFile;
class cIGZPersistDBSerialRecord;

class cIGZDBSerialRecordAsIGZFile : public cIGZUnknown
{
public:
	virtual bool SetDBSerialRecord(cIGZPersistDBSerialRecord *pRecord) = 0;   // slot 3
	virtual cIGZPersistDBSerialRecord *GetDBSerialRecord() = 0;
	virtual cIGZFile *AsIGZFile() = 0;
};

#endif
