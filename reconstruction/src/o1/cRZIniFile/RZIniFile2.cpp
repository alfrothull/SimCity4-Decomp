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
#include <vector>
#include "gzcom.h"
#include "cRZFile.h"

// (copies a plain string into a cRZString)
void RZCharStringToRZString(const std::string &text, cRZString &result);   // 0x0090FBE5

class cRZThread
{
public:
	static void SleepCurrentThread(uint32_t microseconds);   // 0x009205A0
};

// +0x1C: the sections (12 bytes)
class cRZIniFileSections
{
public:
	cRZIniFileSections();    // 0x00671890
	~cRZIniFileSections();   // 0x00662B30
	void clear();            // 0x00662AF0
	void *find(const cRZString &name);   // 0x00662840 (the node, or the header)
	void *header;
	void *data[2];   // (leftmost node is the header's +8)
};

// (the nodes of the red-black trees: STLport's _Rb_tree_node_base, then the key at +0x10)
struct cRZIniTreeNode
{
	int color;
	cRZIniTreeNode *parent, *left, *right;
	cRZString key;       // +0x10
	// the value follows at +0x24
	static cRZIniTreeNode *Increment(cRZIniTreeNode *node);   // 0x0040D4C0
};

// +0x28: the entries, (key, value) string pairs (12 bytes)
class cRZIniFileEntries
{
public:
	cRZIniFileEntries();    // 0x0081D200
	~cRZIniFileEntries();   // 0x0081D1B0
	void *find(const cRZString &name);   // 0x00662840 (same code as the sections' find)
	void *header;
	void *data[2];
};

class cRZIniFile
{
public:
	cRZIniFile();
	cRZIniFile(const cRZString &path);
	cRZIniFile(cIGZFile *file);
	virtual ~cRZIniFile();

	virtual const cIGZString &GetPath() const;      // (0x0091C570, shared with cRZFile)
	virtual void SetPath(const cRZString &path);
	virtual cIGZFile *GetFile() const;              // (0x009DB800, shared)
	virtual bool SetFile(cIGZFile *file);
	virtual bool Close();
	virtual bool ReadEntry(const cRZString &section, const cRZString &key, cRZString &value);
	virtual bool ReadNumber(const cRZString &section, const cRZString &key, int *value);
	virtual uint32_t ReadBinaryEntry(const cRZString &section, const cRZString &key, void **data);
	virtual uint32_t ReadBinaryEntry(const cRZString &section, const cRZString &key, void *data, uint32_t size);
	virtual bool WriteEntry(const cRZString &section, const cRZString &key, const cRZString &value);
	virtual bool WriteNumber(const cRZString &section, const cRZString &key, int value);
	virtual bool WriteBinaryEntry(const cRZString &section, const cRZString &key, const void *data, uint32_t size);
	virtual bool EnumEntries(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context);   // (name from the Mac build)
	virtual bool EnumSections(void (*callback)(cRZString *, cRZString *, void *), void *context);   // (name from the Mac build)
	virtual bool SectionExists(const cIGZString &section);
	virtual bool SetLeaveFileOpenBetweenOperations(bool value);
	virtual bool LoadSectionNames(bool create);   // 0x0091DB73
	virtual bool GetFileLine(cRZString &line);
	virtual bool Open(bool forWriting);

protected:
	cRZString path;                 // +0x04
	bool flag18;                    // +0x18
	bool dirty;                     // +0x19
	cRZIniFileSections sections;    // +0x1C
	cRZIniFileEntries entries;      // +0x28
	cIGZFile *file;                 // +0x34
	bool flag38;                    // +0x38
};

#pragma code_seg(".text$0091C5DB")
bool cRZIniFile::Open(bool forWriting)
{
	uint32_t access = forWriting ? 3 : 1;
	uint32_t creation = forWriting ? 3 : 2;
	uint32_t sharing = forWriting ? 0 : 1;
	if (file->IsOpen())
	{
		uint32_t openAccess = 0, openCreation = 0, openSharing = 0;
		file->GetOpenModes(openAccess, openCreation, openSharing);
		if (access == openAccess)
			return true;
	}
	time_t start = time(0);
	time_t now;
	do
	{
		if (file->Open(access, creation, sharing))
		{
			flag38 = forWriting;
			return true;
		}
		if (!file->Exists())
			break;
		now = time(0);
		cRZThread::SleepCurrentThread(250000);
	} while (now - start < 3);
	return false;
}

#pragma code_seg(".text$0091CA15")
bool cRZIniFile::GetFileLine(cRZString &line)
{
	std::string text;
	bool result = false;
	uint32_t position = file->Position();
	uint32_t remaining = file->Length() - position;
	bool terminated = false;
	line.resize(0, 0);
	char buffer[42];
	memset(buffer, 0, sizeof(buffer));
	while (remaining)
	{
		uint32_t chunk = remaining > 40 ? 40 : remaining;
		if (!file->Read(buffer, chunk))
			break;
		remaining -= chunk;
		result = true;
		uint32_t i;
		for (i = 0; i < chunk; i++)
		{
			if (buffer[i] == '\r' || buffer[i] == '\n')
			{
				buffer[i] = 0;
				terminated = true;
				file->SeekToPosition(position + i);
				char c;
				do
				{
					if (!file->Read(&c, 1))
						goto done;
				} while (c == '\r' || c == '\n');
				file->SeekToRelativePosition(-1);
			done:
				break;
			}
		}
		buffer[i] = 0;
		text.append(buffer);
		if (terminated)
			break;
		position = file->Position();
	}
	RZCharStringToRZString(text, line);
	return result;
}

#pragma code_seg(".text$0091CFA5")
bool cRZIniFile::EnumSections(void (*callback)(cRZString *, cRZString *, void *), void *context)
{
	if (!dirty && !LoadSectionNames(false))
	{
		if (!flag18)
			Close();
		return false;
	}
	cRZString name;
	std::list<cRZString> names;
	for (cRZIniTreeNode *node = ((cRZIniTreeNode *)sections.header)->left; node != sections.header; node = cRZIniTreeNode::Increment(node))
	{
		cRZIniTreeNode *found = (cRZIniTreeNode *)entries.find(node->key);
		if (found == entries.header)
			names.push_back(node->key);
		else
			names.push_back(*(cRZString *)((char *)found + 0x24));
	}
	for (std::list<cRZString>::iterator it = names.begin(); it != names.end(); ++it)
		callback(&*it, &name, context);
	if (!flag18)
		Close();
	return true;
}

#pragma code_seg()
