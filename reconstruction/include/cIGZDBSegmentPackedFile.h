#ifndef SC4_CIGZDBSEGMENTPACKEDFILE_H
#define SC4_CIGZDBSEGMENTPACKEDFILE_H
// cIGZDBSegmentPackedFile (IID 0x286D4A6A): 39 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

struct cGZPersistResourceKey;
class cIGZFile;
class cIGZPersistDBRecord;
class cIGZPersistDBSegment;
class cIGZPersistResourceKeyFilter;
class cIGZString;

class cIGZDBSegmentPackedFile : public cIGZUnknown
{
public:
	virtual cIGZPersistDBSegment *AsIGZPersistDBSegment() = 0;   // slot 3
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual uint32_t GetFileStartingOffset() = 0;
	virtual bool SetFileStartingOffset(uint32_t offset) = 0;
	virtual void GetPath(cIGZString &path) = 0;
	virtual bool SetPath(const cIGZString &path) = 0;
	virtual void GetCurrentUserVersion(uint32_t &majorVersion, uint32_t &minorVersion) = 0;   // slot 10
	virtual void GetNextUserVersion(uint32_t &majorVersion, uint32_t &minorVersion) = 0;
	virtual void SetNextUserVersion(uint32_t majorVersion, uint32_t minorVersion) = 0;
	virtual bool SetFileBuffering(uint32_t readBufferSize, uint32_t writeBufferSize) = 0;
	virtual bool SetHoleUseFlags(int32_t flags) = 0;
	virtual void SetHoleCompactionMinimumRatio(float minRatio) = 0;
	virtual bool IsRecordOpen(const cGZPersistResourceKey &key) = 0;
	virtual bool GetRecordAsIGZFile(cIGZPersistDBRecord *record, cIGZFile **outFile) = 0;
	virtual uint32_t GetRecordSizeRaw(const cGZPersistResourceKey &key) = 0;
	virtual uint32_t ReadRecordRaw(const cGZPersistResourceKey &key, void *buffer, uint32_t &recordSize) = 0;
	virtual bool WriteRecordRaw(const cGZPersistResourceKey &key, void *buffer, uint32_t recordSize) = 0;   // slot 20
	virtual uint32_t GetRecordPosition(const cGZPersistResourceKey &key) = 0;
	virtual uint32_t GetUsedTypeCount() = 0;
	virtual uint32_t GetUsedGroupCount() = 0;
	virtual void EnableUsedTypeAndGroupCounting(bool enabled) = 0;
	virtual uint32_t CopyDatabaseRecords(cIGZPersistDBSegment *targetSegment, cIGZPersistResourceKeyFilter *filter, bool unknown3, bool keepOriginalRecords) = 0;   // slot 26
	virtual uint32_t CopyDatabaseRecords(const cIGZString &targetPath, cIGZPersistResourceKeyFilter *filter, bool unknown3, bool keepOriginalRecords) = 0;   // slot 25
	virtual bool CompactDatabase() = 0;
	virtual bool VerifyDatabase() = 0;
	virtual bool EnableCompressionForAllRecords(bool value) = 0;
	virtual bool EnableCompressionByType(uint32_t type, bool value) = 0;   // slot 30
	virtual bool EnableCompressionByGroup(uint32_t group, bool value) = 0;
	virtual bool GetRecordCompressed(const cGZPersistResourceKey &key) = 0;
	virtual void SetRecordCompressed(const cGZPersistResourceKey &key, bool compress, uint32_t uncompresedSize) = 0;
	virtual uint32_t GetCompressedRecordLength(const cGZPersistResourceKey &key) = 0;
	virtual bool AllocateSpace(uint32_t &unknown1, uint32_t unknown2) = 0;
	virtual bool FreeSpace(uint32_t unknown1, uint32_t unknown2) = 0;
	virtual bool ReallocateSpace(const cGZPersistResourceKey &key, uint32_t &unknown2, uint32_t unknown3) = 0;
	virtual bool GetFreeSpaceMetrics(uint32_t &unknown1, uint32_t &unknown2) = 0;
};

#endif
