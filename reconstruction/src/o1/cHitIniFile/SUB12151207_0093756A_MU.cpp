// flags: o1
// The sound system's configuration object (inferred name cSndConfig_0093756A): see below.
#include <string.h>
#include <stdio.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "models/RZSysServPtr.h"

class cIGZFile : public cIGZUnknown
{
public:
	virtual bool Open(uint32_t access, uint32_t creation, uint32_t sharing) = 0;
	virtual bool IsOpen() = 0;
	virtual bool Close() = 0;
	virtual uint32_t Position_0093756A() = 0;   // (names of 06..27 inferred from use)
	virtual uint32_t Length_0093756A() = 0;
	virtual void Unused08() = 0;   virtual void Unused09() = 0;
	virtual void Unused10() = 0;   virtual bool SeekToRelativePosition_0093756A(int offset) = 0;
	virtual uint32_t SeekToPosition_0093756A(uint32_t position) = 0;   virtual void Unused13() = 0;
	virtual bool Read(void *buffer, uint32_t size) = 0;   virtual void Unused15() = 0;
	virtual bool Write(const void *buffer, uint32_t size) = 0;   virtual void Unused17() = 0;
	virtual void Unused18() = 0;   virtual void Unused19() = 0;
	virtual void Unused20() = 0;   virtual bool Exists_0093756A() = 0;
	virtual void Unused22() = 0;   virtual void Unused23() = 0;
	virtual void Unused24() = 0;   virtual void Unused25() = 0;
	virtual void Unused26() = 0;   virtual void Unused27() = 0;
	virtual bool SetPath(const cIGZString &path) = 0;
	virtual void GetOpenModes(uint32_t *access, uint32_t *creation, uint32_t *sharing) = 0;
};

// +0x1C: the sections (12 bytes)
class cRZIniFileSections_0093756A
{
public:
	cRZIniFileSections_0093756A();    // 0x00671890
	~cRZIniFileSections_0093756A();   // 0x00662B30
	void clear();            // 0x00662AF0
	void *find(const cRZString &name);   // 0x00662840 (the node, or the header)
	void *header;
	void *data[2];   // (leftmost node is the header's +8)
};

// +0x28: the entries, (key, value) string pairs (12 bytes)
class cRZIniFileEntries_0093756A
{
public:
	cRZIniFileEntries_0093756A();    // 0x0081D200
	~cRZIniFileEntries_0093756A();   // 0x0081D1B0
	void *find(const cRZString &name);   // 0x00662840 (same code as the sections' find)
	void *header;
	void *data[2];
};

class cRZIniFile_0093756A
{
public:
	cRZIniFile_0093756A();
	cRZIniFile_0093756A(const cRZString &path);
	cRZIniFile_0093756A(cIGZFile *file);
	virtual ~cRZIniFile_0093756A();

	virtual const cIGZString &GetPath() const;      // (0x0091C570, shared with cRZFile)
	virtual void SetPath(const cRZString &path);
	void SetPathCall_0093756A(const cRZString &path);   // (the same code, called directly)
	virtual cIGZFile *GetFile_0093756A() const;              // (0x009DB800, shared)
	virtual bool SetFile_0093756A(cIGZFile *file);
	virtual bool Close();
	virtual bool ReadEntry_0093756A(const cRZString &section, const cRZString &key, cRZString &value);
	virtual bool ReadNumber_0093756A(const cRZString &section, const cRZString &key, int *value);
	virtual uint32_t ReadBinaryEntry_0093756A(const cRZString &section, const cRZString &key, void **data);
	virtual uint32_t ReadBinaryEntry_0093756A(const cRZString &section, const cRZString &key, void *data, uint32_t size);
	virtual bool WriteEntry_0093756A(const cRZString &section, const cRZString &key, const cRZString &value);
	virtual bool WriteNumber_0093756A(const cRZString &section, const cRZString &key, int value);
	virtual bool WriteBinaryEntry_0093756A(const cRZString &section, const cRZString &key, const void *data, uint32_t size);
	virtual bool EnumEntries_0093756A(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context);   // (name from the Mac build)
	virtual bool EnumSections_0093756A(void (*callback)(cRZString *, cRZString *, void *), void *context);   // (name from the Mac build)
	virtual bool SectionExists_0093756A(const cIGZString &section);
	virtual bool SetLeaveFileOpenBetweenOperations_0093756A(bool value);
	virtual bool LoadSectionNames(bool create);   // 0x0091DB73
	virtual bool GetFileLine_0093756A(cRZString &line);
	virtual bool Open(bool forWriting);

protected:
	cRZString path;                 // +0x04
	bool flag18;                    // +0x18
	bool dirty;                     // +0x19
	cRZIniFileSections_0093756A sections;    // +0x1C
	cRZIniFileEntries_0093756A entries;      // +0x28
	cIGZFile *file;                 // +0x34
	bool flag38;                    // +0x38
};


unsigned long RZStringToULong_0093756A(const char *text);   // 0x0090FE93

#include <set>
#include <map>
#include "cRZAutoRefCount.h"

// ---- the sound system's configuration object (inferred name cSndConfig_0093756A; created
// by the director 0x9B2D3D2F as class 3D802D67 through 0x00936480) ----
// A settings file (cRZIniFile_0093756A) plus a second interface at +0x3C (vtable 0x00AD2394,
// reference counted at +0x40) that reads the "Config" section and then the
// "DBSegments" / "ResourceFactories" sections.

class cIGZSoundConfig_0093756A : public cIGZUnknown
{
public:
	virtual bool Load() = 0;       // 0x0093756A
	virtual bool Slot4_0093756A() = 0;      // 0x00937159
	virtual bool EnumEntries_0093756A(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context) = 0;
	virtual bool SetPath(const cIGZString &path) = 0;
	virtual bool ReadEntry_0093756A(const cRZString &section, const cRZString &key, cRZString &value) = 0;
};

class cSndConfig_0093756A : public cRZIniFile_0093756A, public cIGZSoundConfig_0093756A
{
public:
	cSndConfig_0093756A();
	cSndConfig_0093756A(cIGZFile *file);
	virtual ~cSndConfig_0093756A();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Load();
	virtual bool Slot4_0093756A();
	virtual bool EnumEntries_0093756A(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context);
	virtual bool SetPath(const cIGZString &path);
	virtual bool ReadEntry_0093756A(const cRZString &section, const cRZString &key, cRZString &value);
	using cRZIniFile_0093756A::SetPath;

	bool AddDataBlock_0093756A(const cIGZString &path);
	bool LoadTrackDataBlocks_0093756A();
	bool LoadHitManTypeGroups_0093756A();
	bool LoadSndDataSourceCreators_0093756A();
	bool LoadSndCreators_0093756A();
	bool LoadResourceFactories_0093756A();
	bool LoadPackedDbSegments_0093756A();
	bool AddGroupEntry_0093756A(uint32_t id, cRZString &text);
	bool AddPackedDbSegment_0093756A(uint32_t key, const cRZString &text);
	bool RegisterFactory_0093756A(uint32_t key, const cIGZString &clsidText);

private:
	uint32_t refCount;          // +0x40
	std::set<uint32_t> ids;     // +0x44
	bool flag50;                // +0x50
	cRZString name;             // +0x54
};

typedef std::map<uint32_t, cRZString> tSndEntryMap_0093756A;
void __cdecl CollectEntry_0093756A(cRZString *key, cRZString *value, void *context);   // 0x009368C0

class cIGZSndDataSourceFinder_0093756A : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual void Unused07() = 0;
	virtual void SetDefault2DClassId(uint32_t id) = 0;   // +0x20
	virtual void Unused09() = 0;
	virtual void SetDefault3DClassId(uint32_t id) = 0;   // +0x28
};
class cIGZSndFileSourceRegistry_0093756A : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual void Unused07() = 0;
	virtual void Unused08() = 0;
	virtual void Unused09() = 0;
	virtual void Unused10() = 0;
	virtual void Unused11() = 0;
	virtual void Unused12() = 0;
	virtual void Unused13() = 0;
	virtual void Unused14() = 0;
	virtual void Unused15() = 0;
	virtual void Unused16() = 0;
	virtual void Unused17() = 0;
	virtual void Unused18() = 0;
	virtual void Unused19() = 0;
	virtual void Unused20() = 0;
	virtual void Unused21() = 0;
	virtual void Unused22() = 0;
	virtual void AddDefaultSource(const cRZString &extension, uint32_t classId_0093756A) = 0;   // +0x5C
};
typedef cRZSysServPtrGame<cIGZSndDataSourceFinder_0093756A, 1, 1> cSndFinderPtr_0093756A;       // ctor 0x004EDFD0
typedef cRZSysServPtrGame<cIGZSndFileSourceRegistry_0093756A, 2, 2> cSndFileRegPtr_0093756A;   // ctor 0x004302E0

#pragma code_seg(".text$0093756A")
bool cSndConfig_0093756A::Load()
{
	cSndFinderPtr_0093756A finder;
	if (finder)
	{
		cRZString section("Config");
		cRZString key("DefaultSndDataSourcePlayer2DClassId");
		cRZString value;
		if (ReadEntry_0093756A(section, key, value))
		{
			uint32_t id = RZStringToULong_0093756A(value.ToChar());
			finder->SetDefault2DClassId(id);
		}
		key = cRZString("DefaultSndDataSourcePlayer3DClassId");
		if (ReadEntry_0093756A(section, key, value))
		{
			uint32_t id = RZStringToULong_0093756A(value.ToChar());
			finder->SetDefault3DClassId(id);
		}
	}
	cSndFileRegPtr_0093756A registry;
	if (registry)
	{
		tSndEntryMap_0093756A entries;
		cRZString section("SndFileDefaultDataSourceClassIds");
		EnumEntries_0093756A(section, CollectEntry_0093756A, &entries);
		for (tSndEntryMap_0093756A::iterator it = entries.begin(); it != entries.end(); ++it)
		{
			cRZString extension(it->second, 0, (uint32_t)-1);
			cRZString classId_0093756A(extension.SplitToken(","), 0, (uint32_t)-1);
			uint32_t id = RZStringToULong_0093756A(classId_0093756A.ToChar());
			registry->AddDefaultSource(extension, id);
		}
	}
	LoadPackedDbSegments_0093756A();
	Slot4_0093756A();
	LoadTrackDataBlocks_0093756A();
	LoadHitManTypeGroups_0093756A();
	LoadSndDataSourceCreators_0093756A();
	LoadSndCreators_0093756A();
	return LoadResourceFactories_0093756A();
}
#pragma code_seg()
// submitted: noratheexplora
