// flags: o1
// The sound system's configuration object (inferred name cSndConfig_00936BCC): see below.
#include <string.h>
#include <stdio.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "models/RZSysServPtr.h"
#include "cIGZCOM.h"

class cIGZFile : public cIGZUnknown
{
public:
	virtual bool Open(uint32_t access, uint32_t creation, uint32_t sharing) = 0;
	virtual bool IsOpen() = 0;
	virtual bool Close() = 0;
	virtual uint32_t Position_00936BCC() = 0;   // (names of 06..27 inferred from use)
	virtual uint32_t Length_00936BCC() = 0;
	virtual void Unused08() = 0;   virtual void Unused09() = 0;
	virtual void Unused10() = 0;   virtual bool SeekToRelativePosition_00936BCC(int offset) = 0;
	virtual uint32_t SeekToPosition_00936BCC(uint32_t position) = 0;   virtual void Unused13() = 0;
	virtual bool Read(void *buffer, uint32_t size) = 0;   virtual void Unused15() = 0;
	virtual bool Write(const void *buffer, uint32_t size) = 0;   virtual void Unused17() = 0;
	virtual void Unused18() = 0;   virtual void Unused19() = 0;
	virtual void Unused20() = 0;   virtual bool Exists_00936BCC() = 0;
	virtual void Unused22() = 0;   virtual void Unused23() = 0;
	virtual void Unused24() = 0;   virtual void Unused25() = 0;
	virtual void Unused26() = 0;   virtual void Unused27() = 0;
	virtual bool SetPath(const cIGZString &path) = 0;
	virtual void GetOpenModes(uint32_t *access, uint32_t *creation, uint32_t *sharing) = 0;
};

// +0x1C: the sections (12 bytes)
class cRZIniFileSections_00936BCC
{
public:
	cRZIniFileSections_00936BCC();    // 0x00671890
	~cRZIniFileSections_00936BCC();   // 0x00662B30
	void clear();            // 0x00662AF0
	void *find(const cRZString &name);   // 0x00662840 (the node, or the header)
	void *header;
	void *data[2];   // (leftmost node is the header's +8)
};

// +0x28: the entries, (key, value) string pairs (12 bytes)
class cRZIniFileEntries_00936BCC
{
public:
	cRZIniFileEntries_00936BCC();    // 0x0081D200
	~cRZIniFileEntries_00936BCC();   // 0x0081D1B0
	void *find(const cRZString &name);   // 0x00662840 (same code as the sections' find)
	void *header;
	void *data[2];
};

class cRZIniFile_00936BCC
{
public:
	cRZIniFile_00936BCC();
	cRZIniFile_00936BCC(const cRZString &path);
	cRZIniFile_00936BCC(cIGZFile *file);
	virtual ~cRZIniFile_00936BCC();

	virtual const cIGZString &GetPath() const;      // (0x0091C570, shared with cRZFile)
	virtual void SetPath(const cRZString &path);
	void SetPathCall_00936BCC(const cRZString &path);   // (the same code, called directly)
	virtual cIGZFile *GetFile_00936BCC() const;              // (0x009DB800, shared)
	virtual bool SetFile_00936BCC(cIGZFile *file);
	virtual bool Close();
	virtual bool ReadEntry_00936BCC(const cRZString &section, const cRZString &key, cRZString &value);
	virtual bool ReadNumber_00936BCC(const cRZString &section, const cRZString &key, int *value);
	virtual uint32_t ReadBinaryEntry_00936BCC(const cRZString &section, const cRZString &key, void **data);
	virtual uint32_t ReadBinaryEntry_00936BCC(const cRZString &section, const cRZString &key, void *data, uint32_t size);
	virtual bool WriteEntry_00936BCC(const cRZString &section, const cRZString &key, const cRZString &value);
	virtual bool WriteNumber_00936BCC(const cRZString &section, const cRZString &key, int value);
	virtual bool WriteBinaryEntry_00936BCC(const cRZString &section, const cRZString &key, const void *data, uint32_t size);
	virtual bool EnumEntries_00936BCC(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context);   // (name from the Mac build)
	virtual bool EnumSections_00936BCC(void (*callback)(cRZString *, cRZString *, void *), void *context);   // (name from the Mac build)
	virtual bool SectionExists_00936BCC(const cIGZString &section);
	virtual bool SetLeaveFileOpenBetweenOperations_00936BCC(bool value);
	virtual bool LoadSectionNames(bool create);   // 0x0091DB73
	virtual bool GetFileLine_00936BCC(cRZString &line);
	virtual bool Open(bool forWriting);

protected:
	cRZString path;                 // +0x04
	bool flag18;                    // +0x18
	bool dirty;                     // +0x19
	cRZIniFileSections_00936BCC sections;    // +0x1C
	cRZIniFileEntries_00936BCC entries;      // +0x28
	cIGZFile *file;                 // +0x34
	bool flag38;                    // +0x38
};


cIGZCOM *GZCOM();   // 0x0090DDF1

class cIGZService3AF85BB7_00936BCC : public cIGZUnknown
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
	virtual void Slot15(void *object) = 0;   // +0x3C
	virtual void Unused16() = 0;
	virtual void Unused17() = 0;
	virtual void Unused18() = 0;
	virtual void Unused19() = 0;
	virtual void Unused20() = 0;
	virtual void Unused21() = 0;
	virtual void Unused22() = 0;
	virtual void Unused23() = 0;
	virtual void Unused24() = 0;
	virtual void Slot25(cIGZUnknown *object, uint32_t id) = 0;   // +0x64
	virtual void Unused26() = 0;
	virtual void Unused27() = 0;
	virtual bool Slot28(uint32_t id, uint32_t iid, void **outPtr) = 0;   // +0x70
};

typedef cRZSysServPtrGame<cIGZService3AF85BB7_00936BCC, 0x3AF85BB7, 0x1AF85BFB> cSoundCreateServicePtr_00936BCC;

#include <set>
#include <map>
#include "cRZAutoRefCount.h"

// ---- the sound system's configuration object (inferred name cSndConfig_00936BCC; created
// by the director 0x9B2D3D2F as class 3D802D67 through 0x00936480) ----
// A settings file (cRZIniFile_00936BCC) plus a second interface at +0x3C (vtable 0x00AD2394,
// reference counted at +0x40) that reads the "Config" section and then the
// "DBSegments" / "ResourceFactories" sections.

class cIGZSoundConfig_00936BCC : public cIGZUnknown
{
public:
	virtual bool Load() = 0;       // 0x0093756A
	virtual bool Slot4_00936BCC() = 0;      // 0x00937159
	virtual bool EnumEntries_00936BCC(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context) = 0;
	virtual bool SetPath(const cIGZString &path) = 0;
	virtual bool ReadEntry_00936BCC(const cRZString &section, const cRZString &key, cRZString &value) = 0;
};

class cSndConfig_00936BCC : public cRZIniFile_00936BCC, public cIGZSoundConfig_00936BCC
{
public:
	cSndConfig_00936BCC();
	cSndConfig_00936BCC(cIGZFile *file);
	virtual ~cSndConfig_00936BCC();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Load();
	virtual bool Slot4_00936BCC();
	virtual bool EnumEntries_00936BCC(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context);
	virtual bool SetPath(const cIGZString &path);
	virtual bool ReadEntry_00936BCC(const cRZString &section, const cRZString &key, cRZString &value);
	using cRZIniFile_00936BCC::SetPath;

	bool AddDataBlock_00936BCC(const cIGZString &path);
	bool LoadTrackDataBlocks_00936BCC();
	bool LoadHitManTypeGroups_00936BCC();
	bool LoadSndDataSourceCreators_00936BCC();
	bool LoadSndCreators();
	bool LoadResourceFactories_00936BCC();
	bool LoadPackedDbSegments_00936BCC();
	bool AddGroupEntry_00936BCC(uint32_t id, cRZString &text);
	bool AddPackedDbSegment_00936BCC(uint32_t key, const cRZString &text);
	bool RegisterFactory_00936BCC(uint32_t key, const cIGZString &clsidText);

private:
	uint32_t refCount;          // +0x40
	std::set<uint32_t> ids;     // +0x44
	bool flag50;                // +0x50
	cRZString name;             // +0x54
};

typedef std::map<uint32_t, cRZString> tSndEntryMap_00936BCC;
void __cdecl CollectEntry_00936BCC(cRZString *key, cRZString *value, void *context);   // 0x009368C0
void __cdecl SetEntry_00936BCC(cRZString *key, cRZString *value, void *context);       // 0x00936253

// creator handle: cRZAutoRefCount-like, assignment called out of line
struct cSndCreatorRef_00936BCC
{
	cIGZUnknown *p;
	cSndCreatorRef_00936BCC() : p(0) {}
	~cSndCreatorRef_00936BCC() { if (p) p->Release(); }
	cSndCreatorRef_00936BCC &operator=(cIGZUnknown *q);   // 0x0094909A (out of line)
	void **AsPPVoid()
	{
		if (p)
		{
			cIGZUnknown *old = p;
			p = 0;
			old->Release();
		}
		return (void **)&p;
	}
};

#pragma code_seg(".text$00936BCC")
bool cSndConfig_00936BCC::LoadSndCreators()
{
	tSndEntryMap_00936BCC entries;
	cRZString section("SndCreators");
	EnumEntries_00936BCC(section, CollectEntry_00936BCC, &entries);
	tSndEntryMap_00936BCC::iterator end = entries.end();
	for (tSndEntryMap_00936BCC::iterator it = entries.begin(); it != end; ++it)
	{
		uint32_t clsid = it->first;
		cRZString text(it->second, 0, (uint32_t)-1);
		cRZString first(text.SplitToken(","));
		cRZString empty;
		if (!first.Strlen())
			first = text;
		else
			empty = text;
		cSndCreatorRef_00936BCC creator;
		if (GZCOM()->GetClassObject(clsid, 0x3AF9866F, creator.AsPPVoid()) && creator.p)
		{
			cSoundCreateServicePtr_00936BCC service;
			if (service)
			{
				service->Slot15(creator.p);
				if (first.Strlen())
					EnumEntries_00936BCC(first, SetEntry_00936BCC, creator.p);
			}
		}
		creator = 0;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora
