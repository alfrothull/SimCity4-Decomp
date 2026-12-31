// flags: o1
// An INI-style settings file over a cIGZFile (vtable 0x00ACF150; a derived
// class has 0x00AD23B8): "[section]" lines and "key = value" entries. The
// class name and the method names are not known. Its containers are declared
// opaquely: their members are game-code template instantiations.
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <string>
#include <list>
#include "gzcom.h"
#include "cRZFile.h"

// +0x1C: the sections (12 bytes)
class cRZIniFileSections_0091D91C
{
public:
	cRZIniFileSections_0091D91C();    // 0x00671890
	~cRZIniFileSections_0091D91C();   // 0x00662B30
	void clear();            // 0x00662AF0
	void *find(const cRZString &name);   // 0x00662840 (the node, or the header)
	void *header;
	void *data[2];   // (leftmost node is the header's +8)
};

// +0x28: the entries, (key, value) string pairs (12 bytes)
class cRZIniFileEntries_0091D91C
{
public:
	cRZIniFileEntries_0091D91C();    // 0x0081D200
	~cRZIniFileEntries_0091D91C();   // 0x0081D1B0
	void *find(const cRZString &name);   // 0x00662840 (same code as the sections' find)
	void *header;
	void *data[2];
};

class cRZIniFile_0091D91C
{
public:
	cRZIniFile_0091D91C();
	cRZIniFile_0091D91C(const cRZString &path);
	cRZIniFile_0091D91C(cIGZFile *file);
	virtual ~cRZIniFile_0091D91C();

	virtual const cIGZString &GetPath() const;      // (0x0091C570, shared with cRZFile)
	virtual void SetPath(const cRZString &path);
	virtual cIGZFile *GetFile_0091D91C() const;              // (0x009DB800, shared)
	virtual bool SetFile_0091D91C(cIGZFile *file);
	virtual bool Close();
	virtual bool vfn_0x18_0091D91C(const cRZString &section, const cRZString &key, cRZString &value);
	virtual bool vfn_0x1C_0091D91C(const cRZString &section, const cRZString &key, int *value);
	virtual uint32_t ReadBinaryEntry_0091D91C(const cRZString &section, const cRZString &key, void **data);
	virtual uint32_t ReadBinaryEntry_0091D91C(const cRZString &section, const cRZString &key, void *data, uint32_t size);
	virtual bool WriteEntry_0091D91C(const cRZString &section, const cRZString &key, const cRZString &value);
	virtual bool WriteNumber_0091D91C(const cRZString &section, const cRZString &key, int value);
	virtual bool WriteBinaryEntry_0091D91C(const cRZString &section, const cRZString &key, const void *data, uint32_t size);
	virtual bool EnumEntries(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context);
	virtual bool EnumSections_0091D91C(void (*callback)(cRZString *, cRZString *, void *), void *context);   // (name from the Mac build)
	virtual bool SectionExists_0091D91C(const cIGZString &section);
	virtual bool SetLeaveFileOpenBetweenOperations_0091D91C(bool value);
	virtual bool LoadSectionNames_0091D91C(bool create);   // 0x0091DB73
	virtual bool GetFileLine_0091D91C(cRZString &line);
	virtual bool Open(bool forWriting);

	__forceinline bool SeekToSection_0091D91C(const cRZString &name)
	{
		void *node = sections.find(name);
		if (node != sections.header && file->SeekToPosition(*(uint32_t *)((char *)node + 0x24)) < file->Length())
			return true;
		return false;
	}

protected:
	cRZString path;                 // +0x04
	bool flag18;                    // +0x18
	bool dirty;                     // +0x19
	cRZIniFileSections_0091D91C sections;    // +0x1C
	cRZIniFileEntries_0091D91C entries;      // +0x28
	cIGZFile *file;                 // +0x34
	bool flag38;                    // +0x38
};

class cRZStringV_0091D91C : public cRZString { public: ~cRZStringV_0091D91C(); };   // 0x00414250
struct sIniPair_0091D91C { cRZString first; cRZStringV_0091D91C second; sIniPair_0091D91C(const cRZString &a, const cRZString &b); };   // 0x0091C9C6
struct sIniVec_0091D91C { sIniPair_0091D91C *b, *e, *cap_0091D91C; sIniVec_0091D91C() : b(0), e(0), cap_0091D91C(0) {} ~sIniVec_0091D91C(); void push_back(const sIniPair_0091D91C &p); int size() const { return e - b; } };
#pragma code_seg(".text$0091D91C")
bool cRZIniFile_0091D91C::EnumEntries(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context)
{
	if (!dirty && !LoadSectionNames_0091D91C(false))
	{
		if (!flag18)
			Close();
		return false;
	}
	cRZString sectionName_0091D91C(section);
	sectionName_0091D91C.MakeLower();
	if (!SeekToSection_0091D91C(sectionName_0091D91C))
	{
		if (flag18)
			return false;
		Close();
		return false;
	}
	cRZString entryName;
	cRZString line;
	// the first line read is the section header itself
	if (GetFileLine_0091D91C(line))
	{
		sIniVec_0091D91C found;
		for (bool more = GetFileLine_0091D91C(line); more; more = GetFileLine_0091D91C(line))
		{
			line.LTrim();
			if (line.size() == 0 || line[0] == ';')
				continue;
			if (line[0] == '[')
				break;
			entryName = line.SplitToken("=");
			entryName.RTrim();
			line.Trim();
			if (entryName.size() != 0 && line.size() != 0)
				found.push_back(sIniPair_0091D91C(entryName, line));
		}
		int count = found.size();
		sIniPair_0091D91C *p = found.b;
		for (int i = 0; i < count; i++, p++)
			callback(&p->first, &p->second, context);
		if (!flag18)
			Close();
		return true;
	}
	if (!flag18)
		Close();
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
