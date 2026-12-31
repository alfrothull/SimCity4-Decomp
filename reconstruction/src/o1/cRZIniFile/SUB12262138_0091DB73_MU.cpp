// flags: o1
#include <string>
#include <map>
#include <set>
#include "gzcom.h"
#include "cRZFile.h"

// The second map is a std::map<cRZString, cRZString> as well (a file with it gives the same bytes). It is declared as a
// set of pairs ordered by the first string because the build already binds pair<const cRZString, cRZString>'s
// constructor to another copy (0x0091C9C6, STLInstances6.cpp), while this function calls the copy at 0x006004B0
// (integrated neighbour 0091D168 has the same problem). A tree class with insert_unique only declared is not enough:
// both insert results share one stack slot, so the compiler had seen insert_unique's body.
struct cRZIniName_0091DB73
{
	const cRZString first;
	cRZString second;
	cRZIniName_0091DB73(const cRZString &a, const cRZString &b) : first(a), second(b) {}   // 0x006004B0 (not byte-verified)
};
struct cRZIniNameLess_0091DB73
{
	bool operator()(const cRZIniName_0091DB73 &a, const cRZIniName_0091DB73 &b) const { return a.first < b.first; }
};

class cRZIniFile_0091DB73
{
public:
	virtual ~cRZIniFile_0091DB73();

	virtual const cIGZString &GetPath() const;
	virtual void SetPath(const cRZString &path);
	virtual cIGZFile *GetFile_0091DB73() const;
	virtual bool SetFile_0091DB73(cIGZFile *file);
	virtual bool Close();
	virtual bool ReadEntry_0091DB73(const cRZString &section, const cRZString &key, cRZString &value);
	virtual bool ReadNumber_0091DB73(const cRZString &section, const cRZString &key, int *value);
	virtual uint32_t ReadBinaryEntry_0091DB73(const cRZString &section, const cRZString &key, void **data);
	virtual uint32_t ReadBinaryEntry_0091DB73(const cRZString &section, const cRZString &key, void *data, uint32_t size);
	virtual bool WriteEntry_0091DB73(const cRZString &section, const cRZString &key, const cRZString &value);
	virtual bool WriteNumber_0091DB73(const cRZString &section, const cRZString &key, int value);
	virtual bool WriteBinaryEntry_0091DB73(const cRZString &section, const cRZString &key, const void *data, uint32_t size);
	virtual bool EnumEntries_0091DB73(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context);
	virtual bool EnumSections_0091DB73(void (*callback)(cRZString *, cRZString *, void *), void *context);
	virtual bool SectionExists_0091DB73(const cIGZString &section);
	virtual bool SetLeaveFileOpenBetweenOperations_0091DB73(bool value);
	virtual bool LoadSectionNames(bool create);   // 0x0091DB73
	virtual bool GetFileLine_0091DB73(cRZString &line);
	virtual bool Open(bool forWriting);

protected:
	cRZString path;                 // +0x04
	bool flag18;                    // +0x18
	bool dirty;                     // +0x19
	std::map<cRZString, uint32_t> sections;    // +0x1C, lower-cased name -> file position of the first line after the header
	std::set<cRZIniName_0091DB73, cRZIniNameLess_0091DB73> sectionNames;    // +0x28, lower-cased name -> name as written
	cIGZFile *file;    // +0x34
	bool flag38;                    // +0x38
};

#pragma code_seg(".text$0091DB73")
bool cRZIniFile_0091DB73::LoadSectionNames(bool create)
{
	sections.clear();
	if (!file->IsOpen())
	{
		file->SetPath(path);
		if (!Open(create))
			return false;
	}
	cRZString line;
	cRZString name;
	cRZString key;
	file->SeekToBegin();
	uint32_t position = file->Position();
	while (GetFileLine_0091DB73(line))
	{
		line.LTrim();
		int length = line.size();
		if (length != 0 && line[0] == '[')
		{
			for (int close = 1; close < length; close++)
			{
				if (line[close] == ']')
				{
					if (close >= 2)
					{
						name.assign(line.Mid(1, (uint32_t)-1).ToChar(), close - 1);
						key = name;
						key.MakeLower();
						sections.insert(std::map<cRZString, uint32_t>::value_type(key, position));
						sectionNames.insert(cRZIniName_0091DB73(key, name));
					}
					break;
				}
			}
		}
		position = file->Position();
	}
	dirty = true;
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
