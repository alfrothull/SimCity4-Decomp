// flags: o1
// cGZDBSegmentDirectoryFiles (class id 0xA079CE1B, interface 0x856C8CF7;
// Mac name): a database segment that serves the files of one directory as
// records. Primary base (+0) is cIGZPersistDBSegmentDirectoryFiles (vtable
// 0x00AD93A0), second base (+4) is cGZPersistDBSegment_0097AC93 (vtable 0x00AD92F8).
// Members: +0x14 open, +0x1C access flags, +0x20 directory (cRZString),
// +0x38 default group, +0x3C segment id, +0x40..0x42 filename options, +0x44
// the type-to-extension map, +0x54/+0x58 record maps, +0x64 change detection.
// Names are partly inferred.
#include "gzcom.h"
#include <string>
#include <ctype.h>
#include <stdlib.h>
#include "cRZString.h"
#include "cGZPersistResourceKey.h"
#include "cRZCriticalSection.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistDBSegment.h"

class cIGZPersistResourceKeyFilter;
class cIGZPersistResourceKeyList;
class cIGZPersistRESIDtoExtensionMap_0097AC93;

// an open record object: the first base is 8 bytes and has the Close/Abort
// slots, cIGZPersistDBRecord is its second base (+8)
class tRecObjBase_0097AC93
{
public:
	virtual void s0_0097AC93();
	virtual void s1();
	virtual void s2();
	virtual int32_t GetSize_0097AC93();
	virtual void s4_0097AC93();
	virtual void s5_0097AC93();
	virtual void s6_0097AC93();
	virtual void s7_0097AC93();
	virtual void s8_0097AC93();
	virtual void s9_0097AC93();
	virtual void s10_0097AC93();
	virtual void s11_0097AC93();
	virtual void s12_0097AC93();
	virtual void s13_0097AC93();
	virtual void s14_0097AC93();
	virtual void CloseObj_0097AC93();
	virtual void AbortObj_0097AC93();
	uint32_t pad;
};

class tRecObj_0097AC93 : public tRecObjBase_0097AC93, public cIGZPersistDBRecord
{
public:
	uint8_t pad[0x148 - 0xC];
	uint32_t mode;      // +0x148
};

struct tListNode_0097AC93
{
	tListNode_0097AC93 *next;
	tListNode_0097AC93 *prev;
	tRecObj_0097AC93 *record;
};

struct tIter_0097AC93
{
	tIter_0097AC93(tListNode_0097AC93 *n) : node(n) {}
	tIter_0097AC93(const tIter_0097AC93 &o) : node(o.node) {}
	tListNode_0097AC93 *node;
};

class tRecList_0097AC93
{
public:
	tListNode_0097AC93 *head;
	tIter_0097AC93 erase(tIter_0097AC93 pos);   // 0x00968C53
	void clear();             // 0x009677E6
};

// RecordData derives from cRZString
// value of the record map
class tRecData_0097AC93
{
public:
	cRZString name;           // +0
	tRecList_0097AC93 records;         // +0x14
	uint32_t pad18;
	tRecObj_0097AC93 *FindRecord_0097AC93(cIGZPersistDBRecord *rec);   // 0x009798E8
	void EraseRecord_0097AC93(cIGZPersistDBRecord *rec);      // 0x00979A45
};

// node of the record map (std::map<key, RecordData>)
struct tRecNode_0097AC93
{
	char hdr[0x10];
	cGZPersistResourceKey key;     // +0x10
	tRecData_0097AC93 data;                 // +0x1C
	cRZString &name() { return data.name; }
};

struct tMapIter_0097AC93
{
	tRecNode_0097AC93 *node;
};
class tRecDataS_0097AC93 : public cRZString { public: tRecList_0097AC93 records; bool NoRecords() const { return records.head->next == records.head; } };
struct tRecPairS_0097AC93
{
	cGZPersistResourceKey first;
	tRecDataS_0097AC93 second;
};
struct tRecNodeS_0097AC93
{
	char hdr[0x10];
	tRecPairS_0097AC93 value;
};
struct tMapIterC_0097AC93
{
	tMapIterC_0097AC93(tRecNodeS_0097AC93 *n) : node(n) {}
	tMapIterC_0097AC93(const tMapIterC_0097AC93 &o) : node(o.node) {}
	tRecPairS_0097AC93 &operator*() const { return node->value; }
	tRecNodeS_0097AC93 *node;
};

class tOpenRecordMap_0097AC93
{
public:
	tOpenRecordMap_0097AC93();    // 0x0097B2E8
	~tOpenRecordMap_0097AC93();   // 0x0097AE66
	tRecNode_0097AC93 *FindNode_0097AC93(const cGZPersistResourceKey &key);   // 0x0097989F
	void EraseNode(tMapIter_0097AC93 pos);                             // 0x0097ABA4
	void EraseNode(tMapIterC_0097AC93 pos);
	tRecNodeS_0097AC93 *FindNodeS(const cGZPersistResourceKey &key);
	tRecNodeS_0097AC93 *headerS() { return (tRecNodeS_0097AC93 *)header; }
	void Clear();                                             // 0x0097AC6A
	tRecNode_0097AC93 *header;
	uint32_t size;
	uint32_t pad;
};

// (the original expands this at five sites)
__forceinline uint32_t HexAt_0097AC93(const char *p)
{
	cRZString t(p, 8);
	return strtoul(t.ToChar(), 0, 16);
}

bool __cdecl FileDelete_0097AC93(void *path);         // 0x0091A1A6

class cRZSyncObj_0097AC93
{
public:
	cRZSyncObj_0097AC93();     // 0x00932C23
	~cRZSyncObj_0097AC93();    // 0x00932AFE
	char d[0x28];
	virtual void v0_0097AC93();
	virtual void v1_0097AC93();
	virtual void v2_0097AC93();
	virtual void v3();
	virtual void v4();
	virtual void v5_0097AC93();
	virtual void v6_0097AC93();
	virtual void Stop_0097AC93();
};

class cGZPersistDBSegment_0097AC93 : public cIGZPersistDBSegment
{
public:
	cGZPersistDBSegment_0097AC93();   // 0x00976179
	virtual ~cGZPersistDBSegment_0097AC93();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Lock();
	virtual bool Unlock();

	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
	virtual bool GetResourceKeyList(cIGZPersistResourceKeyList &list);

	virtual bool TestForRecord(const cGZPersistResourceKey &key);
	virtual uint32_t GetRecordSize(const cGZPersistResourceKey &key);
	virtual bool OpenRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record, int32_t accessMode);
	virtual bool CreateNewRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record);
	virtual bool CloseRecord(cIGZPersistDBRecord *record);
	virtual bool CloseRecord(cIGZPersistDBRecord **record);
	virtual bool AbortRecord(cIGZPersistDBRecord *record);
	virtual bool AbortRecord(cIGZPersistDBRecord **record);
	virtual bool DeleteRecord(const cGZPersistResourceKey &key);
	virtual uint32_t ReadRecord(const cGZPersistResourceKey &key, void *buffer, uint32_t &recordSize);
	virtual bool WriteRecord(const cGZPersistResourceKey &key, void *buffer, uint32_t recordSize);

	virtual void FinalRelease_0097AC93();

	virtual bool DoTestForRecord_0097AC93(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize_0097AC93(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord_0097AC93(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord_0097AC93(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr) = 0;
	virtual bool DoCloseRecord_0097AC93(cIGZPersistDBRecord *record) = 0;
	virtual bool DoAbortRecord_0097AC93(cIGZPersistDBRecord *record) = 0;
	virtual bool DoDeleteRecord(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord_0097AC93(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord_0097AC93(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

class cIDirFiles_0097AC93 : public cIGZUnknown
{
public:
	virtual cIGZPersistDBSegment *AsIDBSegment_0097AC93() = 0;
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen) = 0;
	virtual cIGZString *Path() = 0;
	virtual void GetPath(cIGZString &path) const = 0;
	virtual bool SetPath(cIGZString const &path) = 0;
	virtual void SetDefaultGroupId_0097AC93(uint32_t groupId) = 0;
	virtual uint32_t GroupId_0097AC93() const = 0;
	virtual void *ExtensionMap_0097AC93() = 0;
	virtual bool GetRESIDtoExtensionMap_0097AC93(cIGZPersistRESIDtoExtensionMap_0097AC93 **ppMap) = 0;
	virtual bool AddExtensionAssociation_0097AC93(uint32_t typeId, cIGZString const &extension) = 0;
	virtual void SetAllowedIDPositions_0097AC93(bool prefix, bool suffix) = 0;
	virtual void SetAllowTextAsKey_0097AC93(bool allow) = 0;
	virtual bool GetFileNameFromKey_0097AC93(cGZPersistResourceKey const &key, cIGZString &out) = 0;
	virtual bool GetFilePathFromKey_0097AC93(cGZPersistResourceKey const &key, cIGZString &out) = 0;
	virtual bool GetKeyFromFileName_0097AC93(cIGZString const &stem, cIGZString const &ext, cGZPersistResourceKey &outKey) = 0;
	virtual bool IsFileNameValid_0097AC93(cIGZString const &fileName) = 0;
	virtual bool GenerateNewKey_0097AC93(uint32_t typeId, cGZPersistResourceKey &outKey) = 0;
	virtual uint32_t EnumerateRecordFiles_0097AC93(cIGZString **outFileNames, uint32_t maxCount) = 0;
	virtual bool GetFileChangeDetection_0097AC93() const = 0;
	virtual bool SetFileChangeDetection_0097AC93(bool enable, uint32_t intervalSeconds) = 0;
};

// The part that overrides the segment interface; its members (offsets from
// the +4 base) are shared with the outer class.
class tExtTree_0097AC93
{
public:
	tExtTree_0097AC93();     // 0x0097B2CF
	~tExtTree_0097AC93();    // 0x00671290
	char d[0xC];
};

// the type-to-extension map (vtable 0x00AD92CC)
class cExtMap_0097AC93
{
public:
	cExtMap_0097AC93();      // 0x0097B3CE
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Add(uint32_t typeId, cIGZString const &extension);
	virtual bool GetTypeFromExtension_0097AC93(cIGZString const &extension, uint32_t *outType);
	virtual bool GetExtension_0097AC93(cGZPersistResourceKey const *key, cIGZString *outExt);
	virtual void Clear();
	virtual void Assign(cExtMap_0097AC93 const *src);
	virtual ~cExtMap_0097AC93() {}
	virtual void V9_0097AC93();
private:
	uint32_t refCount;
	tExtTree_0097AC93 tree;
};

class tWatcher_0097AC93
{
public:
	~tWatcher_0097AC93();   // 0x0091B2F7
	char d[0x34];
};

class tRandomObj_0097AC93
{
public:
	tRandomObj_0097AC93(int seed);   // 0x00913A5C
	char d[0xC];
};

class cDirFiles_0097AC93 : public cIDirFiles_0097AC93, public cGZPersistDBSegment_0097AC93
{
public:
	virtual bool SetSegmentID_0097AC93(uint32_t const &id);
	virtual uint32_t GetRecordCount_0097AC93(cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetResourceKeyList_0097AC93(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
	virtual bool DoTestForRecord_0097AC93(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord_0097AC93(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord_0097AC93(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoCloseRecord_0097AC93(cIGZPersistDBRecord *record);
	virtual bool DoAbortRecord_0097AC93(cIGZPersistDBRecord *record);
	virtual bool DoDeleteRecord(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize_0097AC93(cGZPersistResourceKey const &key);

	cDirFiles_0097AC93();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void FinalRelease_0097AC93();
	virtual ~cDirFiles_0097AC93();
	virtual cIGZPersistDBSegment *AsIDBSegment_0097AC93();
	virtual uint32_t GroupId_0097AC93() const;
	virtual bool GetRESIDtoExtensionMap_0097AC93(cIGZPersistRESIDtoExtensionMap_0097AC93 **ppMap);
	virtual uint32_t DoReadRecord_0097AC93(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord_0097AC93(cGZPersistResourceKey const &key, void *data, uint32_t length);
	virtual bool Open(bool readable, bool writable);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual bool Flush();
	virtual uint32_t GetSegmentID_0097AC93() const;
	virtual bool Init();
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen);
	virtual bool Shutdown();
	void StartBackgroundThread_0097AC93();   // 0x009796FC
	void CloseOpenRecords_0097AC93();        // 0x00979AD2

	virtual void GetPath(cIGZString &out) const;
	virtual bool SetPath(cIGZString const &p);
	virtual cIGZString *Path();
	virtual void *ExtensionMap_0097AC93();
	virtual void SetDefaultGroupId_0097AC93(uint32_t groupId);
	virtual bool AddExtensionAssociation_0097AC93(uint32_t typeId, cIGZString const &extension);
	virtual void SetAllowedIDPositions_0097AC93(bool prefix, bool suffix);
	virtual void SetAllowTextAsKey_0097AC93(bool allow);
	virtual bool GetFileChangeDetection_0097AC93() const;
	virtual bool SetFileChangeDetection_0097AC93(bool enable, uint32_t intervalSeconds);
	virtual bool GetFileNameFromKey_0097AC93(cGZPersistResourceKey const &key, cIGZString &out);
	virtual bool GetFilePathFromKey_0097AC93(cGZPersistResourceKey const &key, cIGZString &out);
	virtual bool GetKeyFromFileName_0097AC93(cIGZString const &stem, cIGZString const &ext, cGZPersistResourceKey &outKey);
	virtual bool IsFileNameValid_0097AC93(cIGZString const &fileName);
	virtual bool GenerateNewKey_0097AC93(uint32_t typeId, cGZPersistResourceKey &outKey);
	virtual uint32_t EnumerateRecordFiles_0097AC93(cIGZString **outFileNames, uint32_t maxCount);
	virtual bool V25_0097AC93();                 // 0x0097A926
	virtual bool DoOpenRecordForWrite_0097AC93(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool OpenRecordInternal_0097AC93(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t mode);
	virtual bool V28_0097AC93();                 // 0x0097B813
	virtual bool V29_0097AC93();                 // 0x0097B9DF
	virtual bool getFileNameFromKey_0097AC93(cGZPersistResourceKey const *key, cIGZString *name, cIGZString *ext);
	virtual bool createFileNameFromKey_0097AC93(cGZPersistResourceKey const *key, cIGZString *name, cIGZString *ext);
private:
	bool open;              // +0x10 (abs +0x14)
	bool flag11;
	bool flag12;
	uint32_t dword14;
	uint32_t access;        // +0x18 (abs +0x1C)
	cRZString path;         // +0x1C (abs +0x20)
	tWatcher_0097AC93 *watcher;      // +0x30 (abs +0x34)
	uint32_t defaultGroup;  // +0x34 (abs +0x38)
	uint32_t segmentId;     // +0x38 (abs +0x3C)
	bool allowPrefix;       // +0x3C (abs +0x40)
	bool allowSuffix;
	bool allowText;
	char pad3F;
	cExtMap_0097AC93 extMap;         // +0x40 (abs +0x44)
	tOpenRecordMap_0097AC93 recMap;  // +0x54 (abs +0x58)
	bool changeDetect;      // +0x60 (abs +0x64)
	uint32_t interval;      // +0x64 (abs +0x68)
	cRZSyncObj_0097AC93 sync;        // +0x68 (abs +0x6C)
	tRandomObj_0097AC93 random;      // +0x94 (abs +0x98)
};

#pragma code_seg(".text$0097AC93")
bool cDirFiles_0097AC93::DoDeleteRecord(cGZPersistResourceKey const &key)
{
	bool result = false;
	if (open)
	{
		tMapIterC_0097AC93 it(recMap.FindNodeS(key));
		if (it.node != recMap.headerS() && (*it).second.NoRecords())
		{
			cRZString full(path + (*it).second);
			recMap.EraseNode(it);
			FileDelete_0097AC93(&full);
			result = true;
		}
	}
	return result;
}











#pragma code_seg()
// submitted: f1-d; model claude-fable-5-2
