// flags: o1
// NM 0097BC17 cDirFiles_0097B813::OpenRecordInternal_0097B813: orig 597 B, ours 594 B, loose distance 4; orig keeps a lea eax,[ebp-0x54] after the out-of-line string-temp ctor (cl reuses the ctor's returned this)
// NM 0097B813 cDirFiles_0097B813::BuildKeyList (directory scan, register file names): orig 460 B, ours 445 B, loose distance 64; this kept in ebx vs esi, frame 0x3a4 vs 0x3a0
// NM 0097B9DF cDirFiles_0097B813::V29_0097B813(name, added): orig 417 B, ours 425 B, loose distance 64; iterator passed by value to EraseNode_0097B813 needs a user copy ctor (push/mov pattern), string temp slots differ
// d13 near misses on cDirFiles_0097B813 (cGZDBSegmentDirectoryFiles); class model from dec/d6_dirfiles_nm.cpp, extended here.
// cGZDBSegmentDirectoryFiles (class id 0xA079CE1B, interface 0x856C8CF7;
// Mac name): a database segment that serves the files of one directory as
// records. Primary base (+0) is cIGZPersistDBSegmentDirectoryFiles (vtable
// 0x00AD93A0), second base (+4) is cGZPersistDBSegment_0097B813 (vtable 0x00AD92F8).
// Members: +0x14 open, +0x1C access flags, +0x20 directory (cRZString),
// +0x38 default group, +0x3C segment id, +0x40..0x42 filename options, +0x44
// the type-to-extension map, +0x54/+0x58 record maps, +0x64 change detection.
// Names are partly inferred.
#include <stdlib.h>
#include "gzcom.h"
#include <string>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <list>
#include "cRZString.h"
#include "cGZPersistResourceKey.h"
#include "cRZCriticalSection.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistDBSegment.h"

class cIGZPersistResourceKeyFilter;
class cIGZPersistResourceKeyList;
class cIGZPersistRESIDtoExtensionMap_0097B813;

// an open record object: the first base is 8 bytes and has the Close/Abort
// slots, cIGZPersistDBRecord is its second base (+8)
class tRecObjBase_0097B813
{
public:
	virtual bool QueryInterface(uint32_t iid, void **pp);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual int32_t GetSize_0097B813();
	virtual void s4_0097B813();
	virtual void s5_0097B813();
	virtual void s6_0097B813();
	virtual void s7_0097B813();
	virtual void s8_0097B813();
	virtual void s9_0097B813();
	virtual void s10_0097B813();
	virtual void s11_0097B813();
	virtual void s12_0097B813();
	virtual void s13_0097B813();
	virtual bool Open(const cGZPersistResourceKey &key, cRZString &fileName, uint32_t mode);
	virtual void CloseObj_0097B813();
	virtual void AbortObj_0097B813();
	uint32_t pad;
};

class cGZPersistDBSegment_0097B813;
class tRecObj_0097B813 : public tRecObjBase_0097B813, public cIGZPersistDBRecord
{
public:
	tRecObj_0097B813(cGZPersistDBSegment_0097B813 *segment);   // 0x00979985
	virtual bool QueryInterface(uint32_t iid, void **pp);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cGZPersistResourceKey GetKey_0097B813();
	uint8_t pad[0x148 - 0xC];
	uint32_t mode;      // +0x148
};

struct tListNode_0097B813
{
	tListNode_0097B813 *next;
	tListNode_0097B813 *prev;
	tRecObj_0097B813 *record;
};

struct tIter_0097B813
{
	tIter_0097B813(tListNode_0097B813 *n) : node(n) {}
	tIter_0097B813(const tIter_0097B813 &o) : node(o.node) {}
	tListNode_0097B813 *node;
};

struct tRecRef_0097B813   // smart reference to an open record (ctor adds a reference)
{
	tRecObj_0097B813 *p;
	tRecRef_0097B813(tRecObj_0097B813 *r);   // 0x0096E773
	~tRecRef_0097B813() { if (p) ((tRecObjBase_0097B813 *)p)->Release(); }
};

class tRecList_0097B813
{
public:
	~tRecList_0097B813();   // 0x0093BAEF (clear + free the sentinel)
	tListNode_0097B813 *head;
	bool Empty_0097B813() const { return head->next == head; }
	tRecObj_0097B813 *Front_0097B813() const { return head->next->record; }
	void PushBack_0097B813(const tRecRef_0097B813 &r);   // 0x0090DBCD
	tIter_0097B813 erase(tIter_0097B813 pos);   // 0x00968C53
	void clear();             // 0x009677E6
};

// RecordData derives from cRZString
// value of the record map
class tRecData_0097B813
{
public:
	cRZString name;           // +0
	tRecList_0097B813 records;         // +0x14

	tRecData_0097B813(const cRZString *n);   // 0x0097A6AC
	tRecObj_0097B813 *FindRecord_0097B813(cIGZPersistDBRecord *rec);   // 0x009798E8
	void EraseRecord_0097B813(cIGZPersistDBRecord *rec);      // 0x00979A45
};

// node of the record map (std::map<key, RecordData>)
struct tRecNode_0097B813
{
	char hdr[0x10];
	cGZPersistResourceKey key;     // +0x10
	tRecData_0097B813 data;                 // +0x1C
	cRZString &name() { return data.name; }
};

struct tMapIter_0097B813
{
	tRecNode_0097B813 *node;
};

class tOpenRecordMap_0097B813
{
public:
	tOpenRecordMap_0097B813();    // 0x0097B2E8
	~tOpenRecordMap_0097B813();   // 0x0097AE66
	tRecNode_0097B813 *FindNode(const cGZPersistResourceKey &key);   // 0x0097989F
	tRecData_0097B813 &Get(const cGZPersistResourceKey &key);          // 0x0097BB9D (operator[])
	void *InsertUnique(void *ret, const struct tRecPairTmp_0097B813 &pair);   // 0x0097B569
	struct tInsRet_0097B813 { tRecNode_0097B813 *node; bool inserted; } Insert(const struct tRecPairTmp_0097B813 &pair);   // 0x0097B569
	void EraseNode_0097B813(tMapIter_0097B813 pos);                             // 0x0097ABA4
	void Clear();                                             // 0x0097AC6A
	void EraseSubtree_0097B813(tRecNode_0097B813 *root);                        // 0x0097ABE1
	tRecNode_0097B813 *header;
	uint32_t size;
	uint32_t pad;
};

// (the original expands this at five sites)
__forceinline uint32_t HexAt_0097B813(const char *p)
{
	cRZString t(p, 8);
	return strtoul(t.ToChar(), 0, 16);
}

class cRZSyncObj_0097B813
{
public:
	cRZSyncObj_0097B813();     // 0x00932C23
	~cRZSyncObj_0097B813();    // 0x00932AFE
	char d[0x28];
	virtual void v0_0097B813();
	virtual void v1_0097B813();
	virtual void v2_0097B813();
	virtual void v3();
	virtual void v4();
	virtual void v5_0097B813();
	virtual void Start(uint32_t ms, void *arg);
	virtual void Stop_0097B813();
	virtual bool IsRunning_0097B813();
	virtual void SetCallback_0097B813(void *fn, void *arg);
};

class cGZPersistDBSegment_0097B813 : public cIGZPersistDBSegment
{
public:
	cGZPersistDBSegment_0097B813();   // 0x00976179
	virtual ~cGZPersistDBSegment_0097B813();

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

	virtual void FinalRelease_0097B813();

	virtual bool DoTestForRecord_0097B813(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize_0097B813(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord_0097B813(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord_0097B813(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr) = 0;
	virtual bool DoCloseRecord_0097B813(cIGZPersistDBRecord *record) = 0;
	virtual bool DoAbortRecord_0097B813(cIGZPersistDBRecord *record) = 0;
	virtual bool DoDeleteRecord_0097B813(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord_0097B813(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord_0097B813(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

class cIDirFiles_0097B813 : public cIGZUnknown
{
public:
	virtual cIGZPersistDBSegment *AsIDBSegment_0097B813() = 0;
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen) = 0;
	virtual cIGZString *Path() = 0;
	virtual void GetPath(cIGZString &path) const = 0;
	virtual bool SetPath(cIGZString const &path) = 0;
	virtual void SetDefaultGroupId_0097B813(uint32_t groupId) = 0;
	virtual uint32_t GroupId_0097B813() const = 0;
	virtual void *ExtensionMap_0097B813() = 0;
	virtual bool GetRESIDtoExtensionMap_0097B813(cIGZPersistRESIDtoExtensionMap_0097B813 **ppMap) = 0;
	virtual bool AddExtensionAssociation_0097B813(uint32_t typeId, cIGZString const &extension) = 0;
	virtual void SetAllowedIDPositions_0097B813(bool prefix, bool suffix) = 0;
	virtual void SetAllowTextAsKey_0097B813(bool allow) = 0;
	virtual bool GetFileNameFromKey_0097B813(cGZPersistResourceKey const &key, cIGZString &out) = 0;
	virtual bool GetFilePathFromKey_0097B813(cGZPersistResourceKey const &key, cIGZString &out) = 0;
	virtual bool GetKeyFromFileName_0097B813(cIGZString const &stem, cIGZString const &ext, cGZPersistResourceKey &outKey) = 0;
	virtual bool IsFileNameValid_0097B813(cIGZString const &fileName) = 0;
	virtual bool GenerateNewKey_0097B813(uint32_t typeId, cGZPersistResourceKey &outKey) = 0;
	virtual uint32_t EnumerateRecordFiles_0097B813(cIGZString **outFileNames, uint32_t maxCount) = 0;
	virtual bool GetFileChangeDetection_0097B813() const = 0;
	virtual bool SetFileChangeDetection_0097B813(bool enable, uint32_t intervalSeconds) = 0;
};

class tExtTree_0097B813
{
public:
	tExtTree_0097B813();     // 0x0097B2CF
	~tExtTree_0097B813();    // 0x00671290
	void Clear();   // 0x0066F8A0
	struct tExtNode_0097B813 *header;
	uint32_t size;
	uint32_t pad;
};

struct tExtNode_0097B813
{
	char hdr[8];
	tExtNode_0097B813 *left;
	char pad0C[4];
	uint32_t key;      // +0x10
	cRZString name;    // +0x14
};

// the type-to-extension map (vtable 0x00AD92CC)
class cExtMap_0097B813
{
public:
	cExtMap_0097B813();      // 0x0097B3CE
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Add(uint32_t typeId, cIGZString const &extension);
	virtual bool GetTypeFromExtension_0097B813(cIGZString const &extension, uint32_t *outType);
	virtual bool GetExtension_0097B813(cGZPersistResourceKey const *key, cIGZString *outExt);
	virtual void Clear();
	virtual void Assign(cExtMap_0097B813 const *src);
	virtual ~cExtMap_0097B813() {}
	virtual void V9_0097B813();
private:
	uint32_t refCount;
	tExtTree_0097B813 tree;
};

class tWatcher_0097B813
{
public:
	tWatcher_0097B813(const cIGZString *path, int a, int b, int c);   // 0x0091BD31
	~tWatcher_0097B813();   // 0x0091B2F7
	bool Scan(std::list<cRZString> *out);   // 0x0091B9C7
	char d[0x34];
};

class tRandomObj_0097B813
{
public:
	tRandomObj_0097B813(int seed);   // 0x00913A5C
	uint32_t Range(uint32_t lo, uint32_t hi);   // 0x009136CA
	char d[0xC];
};

class cDirFiles_0097B813 : public cIDirFiles_0097B813, public cGZPersistDBSegment_0097B813
{
public:
	virtual bool SetSegmentID_0097B813(uint32_t const &id);
	virtual uint32_t GetRecordCount_0097B813(cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetResourceKeyList_0097B813(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
	virtual bool DoTestForRecord_0097B813(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord_0097B813(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord_0097B813(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoCloseRecord_0097B813(cIGZPersistDBRecord *record);
	virtual bool DoAbortRecord_0097B813(cIGZPersistDBRecord *record);
	virtual bool DoDeleteRecord_0097B813(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize_0097B813(cGZPersistResourceKey const &key);

	cDirFiles_0097B813();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void FinalRelease_0097B813();
	virtual ~cDirFiles_0097B813();
	virtual cIGZPersistDBSegment *AsIDBSegment_0097B813();
	virtual uint32_t GroupId_0097B813() const;
	virtual bool GetRESIDtoExtensionMap_0097B813(cIGZPersistRESIDtoExtensionMap_0097B813 **ppMap);
	virtual uint32_t DoReadRecord_0097B813(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord_0097B813(cGZPersistResourceKey const &key, void *data, uint32_t length);
	virtual bool Open(bool readable, bool writable);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual bool Flush();
	virtual uint32_t GetSegmentID_0097B813() const;
	virtual bool Init();
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen);
	virtual bool Shutdown();
	void StartBackgroundThread_0097B813();   // 0x009796FC
	void CloseOpenRecords_0097B813();        // 0x00979AD2

	virtual void GetPath(cIGZString &out) const;
	virtual bool SetPath(cIGZString const &p);
	virtual cIGZString *Path();
	virtual void *ExtensionMap_0097B813();
	virtual void SetDefaultGroupId_0097B813(uint32_t groupId);
	virtual bool AddExtensionAssociation_0097B813(uint32_t typeId, cIGZString const &extension);
	virtual void SetAllowedIDPositions_0097B813(bool prefix, bool suffix);
	virtual void SetAllowTextAsKey_0097B813(bool allow);
	virtual bool GetFileChangeDetection_0097B813() const;
	virtual bool SetFileChangeDetection_0097B813(bool enable, uint32_t intervalSeconds);
	virtual bool GetFileNameFromKey_0097B813(cGZPersistResourceKey const &key, cIGZString &out);
	virtual bool GetFilePathFromKey_0097B813(cGZPersistResourceKey const &key, cIGZString &out);
	virtual bool GetKeyFromFileName_0097B813(cIGZString const &stem, cIGZString const &ext, cGZPersistResourceKey &outKey);
	virtual bool IsFileNameValid_0097B813(cIGZString const &fileName);
	virtual bool GenerateNewKey_0097B813(uint32_t typeId, cGZPersistResourceKey &outKey);
	virtual uint32_t EnumerateRecordFiles_0097B813(cIGZString **outFileNames, uint32_t maxCount);
	virtual bool V25_0097B813();                 // 0x0097A926
	virtual bool DoOpenRecordForWrite_0097B813(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool OpenRecordInternal_0097B813(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t mode);
	virtual bool BuildKeyList();                 // 0x0097B813
	virtual bool V29_0097B813(cIGZString *name, bool added);   // 0x0097B9DF
	virtual bool getFileNameFromKey_0097B813(cGZPersistResourceKey const *key, cIGZString *name, cIGZString *ext);
	virtual bool createFileNameFromKey_0097B813(cGZPersistResourceKey const *key, cIGZString *name, cIGZString *ext);
private:
	bool open;              // +0x10 (abs +0x14)
	bool flag11;
	bool flag12;
	uint32_t dword14;
	uint32_t access;        // +0x18 (abs +0x1C)
	cRZString path;         // +0x1C (abs +0x20)
	tWatcher_0097B813 *watcher;      // +0x30 (abs +0x34)
	uint32_t defaultGroup;  // +0x34 (abs +0x38)
	uint32_t segmentId;     // +0x38 (abs +0x3C)
	bool allowPrefix;       // +0x3C (abs +0x40)
	bool allowSuffix;
	bool allowText;
	char pad3F;
	cExtMap_0097B813 extMap;         // +0x40 (abs +0x44)
	tOpenRecordMap_0097B813 recMap;  // +0x54 (abs +0x58)
	bool changeDetect;      // +0x60 (abs +0x64)
	uint32_t interval;      // +0x64 (abs +0x68)
	cRZSyncObj_0097B813 sync;        // +0x68 (abs +0x6C)
	tRandomObj_0097B813 random;      // +0x94 (abs +0x98)
};

// string temporary without a vptr store on destruction (plain layout copy of a cRZString)
struct cStrTmp13_0097B813
{
	virtual void V0_0097B813();
	std::string s;
	uint32_t rc;
	cStrTmp13_0097B813(const std::string &x);   // 0x00408B90
};
inline const cRZString &AsRZ13_0097B813(const cStrTmp13_0097B813 &t) { return *(const cRZString *)&t; }
#pragma code_seg()

// BuildKeyList helpers
bool __cdecl PathExists13_0097B813(const cRZString *p);   // 0x0091B6CA
void __cdecl RZSplitFileName_0097B813(const char *src, char *drive, char *dir, char *name, char *ext);   // 0x00917BCB
struct tRecDataBox_0097B813 { tRecData_0097B813 d; ~tRecDataBox_0097B813(); };   // dtor 0x0097A1E5 (out of line)
struct tRecPairTmp_0097B813
{
	cGZPersistResourceKey key;
	tRecDataBox_0097B813 box;
	tRecPairTmp_0097B813(const cGZPersistResourceKey &k, const tRecData_0097B813 &d);   // 0x0097AC41
};
// 0x97B813: scan the directory and register every file name in the open-record map
#pragma code_seg(".text$0097B813")
bool cDirFiles_0097B813::BuildKeyList()
{
	cGZPersistResourceKey key(0, 0, 0);
	cRZString stem;
	cRZString ext;
	std::list<cRZString> names;
	if (PathExists13_0097B813(&path))
	{
		watcher->Scan(&names);
		std::list<cRZString>::iterator end = names.end();
		std::list<cRZString>::iterator it = names.begin();
		while (it != end)
		{
			cRZString &name = *it;
			char drive[_MAX_DRIVE], dir[_MAX_DIR], nm[_MAX_FNAME], ex[_MAX_EXT];
			RZSplitFileName_0097B813(name.c_str(), drive, dir, nm, ex);
			{
				cRZString tmp_0097B813(nm);
				stem = tmp_0097B813;
			}
			if (ex[0])
				ext.FromChar(ex + 1);
			if (GetKeyFromFileName_0097B813(stem, ext, key))
			{
				if (recMap.FindNode(key) == recMap.header)
				{
					tRecData_0097B813 data(&name);
					tRecPairTmp_0097B813 pair(key, data);
					char ret[8];
					recMap.InsertUnique(ret, pair);
				}
			}
			++it;
		}
		return true;
	}
	return false;
}
#pragma code_seg()

// 0x97B9DF: a file appeared (added) or disappeared (!added): update the open-record map
#pragma code_seg()

// submitted: noratheexplora
