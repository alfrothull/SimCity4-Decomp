// flags: o1
// cGZDBSegmentDirectoryFiles_00979AD2: closes the records that are still open and
// forgets them (the record map at +0x58).
#include <list>
#include <map>
#include "gzcom.h"
#include "cRZString.h"
#include "models/GZPersistResourceKey.h"

// an open record file (tRecObj of the integrated GZDBSegmentDirFiles.cpp; only the slot below is used)
class cDirectoryFileRecord_00979AD2
{
public:
	virtual void vfn_0x00_00979AD2(); virtual void vfn_0x04_00979AD2(); virtual void vfn_0x08_00979AD2(); virtual void vfn_0x0c_00979AD2(); virtual void vfn_0x10_00979AD2(); virtual void vfn_0x14_00979AD2(); virtual void vfn_0x18_00979AD2();
	virtual void vfn_0x1c_00979AD2(); virtual void vfn_0x20_00979AD2(); virtual void vfn_0x24_00979AD2(); virtual void vfn_0x28_00979AD2();
	virtual void vfn_0x2c_00979AD2(); virtual void vfn_0x30_00979AD2(); virtual void vfn_0x34_00979AD2(); virtual void vfn_0x38_00979AD2();
	virtual void Close();    // +0x3c
};

typedef std::list<cDirectoryFileRecord_00979AD2 *> tRecordList_00979AD2;

// the file of a record and the record objects open on it
struct cOpenRecordData_00979AD2
{
	cRZString fileName;    // +0x00
	tRecordList_00979AD2 records;   // +0x14
	uint32_t field_0x18;
};

typedef std::map<cGZPersistResourceKey, cOpenRecordData_00979AD2> tOpenRecordMap_00979AD2;

class cGZDBSegmentDirectoryFiles_00979AD2
{
public:
	void CloseOpenRecords();

private:
	char pad_0x00[0x58];
	tOpenRecordMap_00979AD2 mOpenRecords;   // +0x58
};

#pragma code_seg(".text$00979AD2")
void cGZDBSegmentDirectoryFiles_00979AD2::CloseOpenRecords()
{
	for (tOpenRecordMap_00979AD2::iterator it = mOpenRecords.begin(), last = mOpenRecords.end(); it != last; ++it)
	{
		if (!it->second.records.empty())
		{
			for (tRecordList_00979AD2::iterator record = it->second.records.begin(), end = it->second.records.end(); record != end; ++record)
				(*record)->Close();
			it->second.records.clear();
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
