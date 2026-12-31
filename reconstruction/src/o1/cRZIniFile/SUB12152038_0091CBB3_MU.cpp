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
class cRZIniFileSections_0091CBB3
{
public:
	cRZIniFileSections_0091CBB3();    // 0x00671890
	~cRZIniFileSections_0091CBB3();   // 0x00662B30
	void clear();            // 0x00662AF0
	void *find(const cRZString &name);   // 0x00662840 (the node, or the header)
	void *header;
	void *data[2];   // (leftmost node is the header's +8)
};

// +0x28: the entries, (key, value) string pairs (12 bytes)
class cRZIniFileEntries_0091CBB3
{
public:
	cRZIniFileEntries_0091CBB3();    // 0x0081D200
	~cRZIniFileEntries_0091CBB3();   // 0x0081D1B0
	void *find(const cRZString &name);   // 0x00662840 (same code as the sections' find)
	void *header;
	void *data[2];
};

class cRZIniFile_0091CBB3
{
public:
	cRZIniFile_0091CBB3();
	cRZIniFile_0091CBB3(const cRZString &path);
	cRZIniFile_0091CBB3(cIGZFile *file);
	virtual ~cRZIniFile_0091CBB3();

	virtual const cIGZString &GetPath() const;      // (0x0091C570, shared with cRZFile)
	virtual void SetPath(const cRZString &path);
	virtual cIGZFile *GetFile_0091CBB3() const;              // (0x009DB800, shared)
	virtual bool SetFile_0091CBB3(cIGZFile *file);
	virtual bool Close();
	virtual bool ReadEntry(const cRZString &section, const cRZString &key, cRZString &value);
	virtual bool ReadNumber_0091CBB3(const cRZString &section, const cRZString &key, int *value);
	virtual uint32_t ReadBinaryEntry_0091CBB3(const cRZString &section, const cRZString &key, void **data);
	virtual uint32_t ReadBinaryEntry_0091CBB3(const cRZString &section, const cRZString &key, void *data, uint32_t size);
	virtual bool WriteEntry_0091CBB3(const cRZString &section, const cRZString &key, const cRZString &value);
	virtual bool WriteNumber_0091CBB3(const cRZString &section, const cRZString &key, int value);
	virtual bool WriteBinaryEntry_0091CBB3(const cRZString &section, const cRZString &key, const void *data, uint32_t size);
	virtual void Method13_0091CBB3();   // 0x0091D91C
	virtual bool EnumSections_0091CBB3(void (*callback)(cRZString *, cRZString *, void *), void *context);   // (name from the Mac build)
	virtual bool SectionExists_0091CBB3(const cIGZString &section);
	virtual bool SetLeaveFileOpenBetweenOperations_0091CBB3(bool value);
	virtual bool LoadSectionNames(bool create);   // 0x0091DB73
	virtual bool GetFileLine_0091CBB3(cRZString &line);
	virtual bool Open(bool forWriting);

	__forceinline bool SeekToSection_0091CBB3(const cRZString &name)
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
	cRZIniFileSections_0091CBB3 sections;    // +0x1C
	cRZIniFileEntries_0091CBB3 entries;      // +0x28
	cIGZFile *file;                 // +0x34
	bool flag38;                    // +0x38
};

#pragma code_seg(".text$0091CBB3")
bool cRZIniFile_0091CBB3::ReadEntry(const cRZString &section, const cRZString &key, cRZString &value)
{
	if (!dirty && !LoadSectionNames(false))
	{
		if (!flag18)
			Close();
		return false;
	}
	cRZString sectionName_0091CBB3(section);
	sectionName_0091CBB3.MakeLower();
	cRZString keyName_0091CBB3(key);
	keyName_0091CBB3.MakeLower();
	if (!SeekToSection_0091CBB3(sectionName_0091CBB3))
	{
		if (!flag18)
			Close();
		return false;
	}
	cRZString entryName;
	cRZString line;
	// the first line read is the section header itself
	if (GetFileLine_0091CBB3(line))
	{
		while (GetFileLine_0091CBB3(line))
		{
			line.LTrim();
			if (line.size() == 0 || line[0] == ';')
				continue;
			if (line[0] == '[')
			{
				line.resize(0, 0);
				break;
			}
			entryName = line.SplitToken("=");
			entryName.RTrim();
			entryName.MakeLower();
			if (static_cast<const std::string &>(entryName) == static_cast<const std::string &>(keyName_0091CBB3))
			{
				line.Trim();
				value = line;
				if (!flag18)
					Close();
				return true;
			}
		}
	}
	if (!flag18)
		Close();
	return false;
}
#pragma code_seg()
// submitted: f1-b; model claude-fable-5-2
// improves: 0091CBB3
// submitted: noratheexplora
