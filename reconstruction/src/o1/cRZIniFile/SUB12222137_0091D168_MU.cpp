// flags: o1
// cRZIniFile_0091D168::SetString: writes or replaces "key = value" in one section of the file.
// An INI-style settings file over a cIGZFile (vtable 0x00ACF150; a derived
// class has 0x00AD23B8): "[section]" lines and "key = value" entries. The
// class name and the method names are not known.
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <string>
#include <map>
#include <vector>
#include "gzcom.h"
#include "cRZFile.h"

void RZStringToCharString_0091D168(const cRZString &string, std::string &result);   // 0x0090F31B

// The second map is a std::map<cRZString, cRZString> as well. It is declared by hand because the
// build already binds pair<const cRZString, cRZString>'s constructor to another copy (0x0091C9C6,
// STLInstances6.cpp), while this function calls the copy at 0x006004B0.
struct cRZIniName_0091D168
{
	const cRZString first;
	cRZString second;
	cRZIniName_0091D168(const cRZString &a, const cRZString &b);   // 0x006004B0
};
struct cRZIniNameNode_0091D168;
class cRZIniNameMap_0091D168
{
public:
	cRZIniNameMap_0091D168();    // 0x0081D200
	~cRZIniNameMap_0091D168();   // 0x0081D1B0
	std::pair<cRZIniNameNode_0091D168 *, bool> insert(const cRZIniName_0091D168 &value);   // 0x0081D300
private:
	cRZIniNameNode_0091D168 *header;
	uint32_t count;
	uint32_t compare;
};

class cRZIniFile_0091D168
{
public:
	cRZIniFile_0091D168();
	cRZIniFile_0091D168(const cRZString &path);
	cRZIniFile_0091D168(cIGZFile *file);
	virtual ~cRZIniFile_0091D168();

	virtual const cIGZString &GetPath() const;      // (0x0091C570, shared with cRZFile)
	virtual void SetPath(const cRZString &path);
	virtual cIGZFile *GetFile_0091D168() const;              // (0x009DB800, shared)
	virtual bool SetFile_0091D168(cIGZFile *file);
	virtual bool Close();
	virtual bool ReadEntry_0091D168(const cRZString &section, const cRZString &key, cRZString &value);
	virtual bool ReadNumber_0091D168(const cRZString &section, const cRZString &key, int *value);
	virtual uint32_t ReadBinaryEntry_0091D168(const cRZString &section, const cRZString &key, void **data);
	virtual uint32_t ReadBinaryEntry_0091D168(const cRZString &section, const cRZString &key, void *data, uint32_t size);
	virtual bool WriteEntry(const cRZString &section, const cRZString &key, const cRZString &value);
	virtual bool WriteNumber_0091D168(const cRZString &section, const cRZString &key, int value);
	virtual bool WriteBinaryEntry_0091D168(const cRZString &section, const cRZString &key, const void *data, uint32_t size);
	virtual bool EnumEntries_0091D168(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context);   // (name from the Mac build)
	virtual bool EnumSections_0091D168(void (*callback)(cRZString *, cRZString *, void *), void *context);   // (name from the Mac build)
	virtual bool SectionExists_0091D168(const cIGZString &section);
	virtual bool SetLeaveFileOpenBetweenOperations_0091D168(bool value);
	virtual bool LoadSectionNames(bool create);   // 0x0091DB73
	virtual bool GetFileLine_0091D168(cRZString &line);
	virtual bool Open(bool forWriting);

protected:
	cRZString path;                 // +0x04
	bool flag18;                    // +0x18
	bool dirty;                     // +0x19
	std::map<cRZString, uint32_t> sections;    // +0x1C (lower-cased name, file position of the header line)
	cRZIniNameMap_0091D168 names;                       // +0x28 (lower-cased name, name as written)
	cIGZFile *file;                 // +0x34
	bool flag38;                    // +0x38
};

#pragma code_seg(".text$0091D168")
bool cRZIniFile_0091D168::WriteEntry(const cRZString &section, const cRZString &key, const cRZString &value)
{
	if (section.size() != 0 && key.size() != 0)
	{
		cRZString sectionLine;
		cRZString entryLine;
		std::string sectionText;
		std::string entryText;
		if (!path.empty())
			file->SetPath(path);
		if (!path.empty() && !file->Exists())
		{
			// a new file: the section header and the entry
			dirty = false;
			if (file->IsOpen())
				file->Close();
			if (Open(true))
			{
				sectionLine.Sprintf("[%s]%s", section.c_str(), "\r\n");
				RZStringToCharString_0091D168(sectionLine, sectionText);
				file->Write(sectionText.data(), sectionText.size());
				entryLine.Sprintf("%s = %s%s", key.c_str(), value.c_str(), "\r\n");
				RZStringToCharString_0091D168(entryLine, entryText);
				file->Write(entryText.data(), entryText.size());
				if (!flag18)
					Close();
				return true;
			}
			return false;
		}
		if (!dirty && !LoadSectionNames(true))
			return false;
		if (!flag38 && file->IsOpen())
			file->Close();
		if (file->IsOpen() || Open(true))
		{
			cRZString sectionName_0091D168(section);
			sectionName_0091D168.MakeLower();
			cRZString keyName_0091D168(key);
			keyName_0091D168.MakeLower();
			std::map<cRZString, uint32_t>::iterator found = sections.find(sectionName_0091D168);
			if (found == sections.end())
			{
				// a new section at the end of the file, on a line of its own
				file->SeekToEnd();
				if (file->Position() > 0)
				{
					char last = 0;
					file->SeekToRelativePosition(-1);
					if (file->Read(&last, 1) && (last == '\r' || last == '\n'))
						sectionLine.Sprintf("%s", "\r\n");
					else
						sectionLine.Sprintf("%s%s", "\r\n", "\r\n");
				}
				else
					sectionLine.Sprintf("%s%s", "\r\n", "\r\n");
				RZStringToCharString_0091D168(sectionLine, sectionText);
				file->Write(sectionText.data(), sectionText.size());
				uint32_t position = file->Position();
				sectionLine.Sprintf("[%s]%s", section.c_str(), "\r\n");
				RZStringToCharString_0091D168(sectionLine, sectionText);
				file->Write(sectionText.data(), sectionText.size());
				entryLine.Sprintf("%s = %s%s", key.c_str(), value.c_str(), "\r\n");
				RZStringToCharString_0091D168(entryLine, entryText);
				file->Write(entryText.data(), entryText.size());
				sections.insert(std::map<cRZString, uint32_t>::value_type(sectionName_0091D168, position));
				names.insert(cRZIniName_0091D168(sectionName_0091D168, section));
				if (!flag18)
					Close();
				return true;
			}
			if (file->SeekToPosition(found->second) < file->Length())
			{
				cRZString entryName;
				cRZString wantedName_0091D168(key);
				cRZString line;
				wantedName_0091D168.MakeLower();
				// the first line read is the section header itself
				if (GetFileLine_0091D168(line))
				{
					uint32_t position = file->Position();
					while (GetFileLine_0091D168(line))
					{
						line.LTrim();
						if (line.size() != 0 && line[0] != ';')
						{
							if (line[0] == '[')
							{
								// the next section begins: insert the entry before it
								uint32_t size = file->Length() - position;
								char *rest = new char[size];
								file->SeekToPosition(position);
								if (file->Read(rest, size))
								{
									file->SeekToPosition(position);
									entryLine.Sprintf("%s = %s%s", key.c_str(), value.c_str(), "\r\n");
									RZStringToCharString_0091D168(entryLine, entryText);
									file->Write(entryText.data(), entryText.size());
									file->Write(rest, size);
									file->SetLength(file->Position());
								}
								delete[] rest;
								dirty = false;
								if (!flag18)
									Close();
								return true;
							}
							entryName = line.SplitToken("=");
							entryName.RTrim();
							entryName.MakeLower();
							if (static_cast<const std::string &>(entryName) == static_cast<const std::string &>(wantedName_0091D168))
							{
								// replace this line
								uint32_t next = file->Position();
								uint32_t size = file->Length() - next;
								char *rest = new char[size];
								if (file->Read(rest, size))
								{
									file->SeekToPosition(position);
									entryLine.Sprintf("%s = %s%s", key.c_str(), value.c_str(), "\r\n");
									RZStringToCharString_0091D168(entryLine, entryText);
									file->Write(entryText.data(), entryText.size());
									file->Write(rest, size);
									file->SetLength(file->Position());
								}
								delete[] rest;
								dirty = false;
								if (!flag18)
									Close();
								return true;
							}
						}
						position = file->Position();
					}
					// the last section of the file: append the entry
					file->SeekToEnd();
					entryLine.Sprintf("%s = %s%s", key.c_str(), value.c_str(), "\r\n");
					RZStringToCharString_0091D168(entryLine, entryText);
					file->Write(entryText.data(), entryText.size());
					if (!flag18)
						Close();
					return true;
				}
			}
			if (!flag18)
				Close();
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
