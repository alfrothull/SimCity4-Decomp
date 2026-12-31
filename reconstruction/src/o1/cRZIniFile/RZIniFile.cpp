// flags: o1
// An INI-style settings file over a cIGZFile (vtable 0x00ACF150; a derived
// class has 0x00AD23B8): "[section]" lines and "key = value" entries. The
// class name and the method names are not known. Its containers are declared
// opaquely: their members are game-code template instantiations.
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <string>
#include "gzcom.h"
#include "cRZFile.h"

extern "C" void __cdecl RZStringSprintf(cRZString *string, const char *format, ...);
void RZBinaryToHex(const void *data, uint32_t size, char *hex);        // 0x0090FEF4
bool RZHexToBinary(const char *hex, uint32_t length, void *data);      // 0x0090FF33

// +0x1C: the sections (12 bytes)
class cRZIniFileSections
{
public:
	cRZIniFileSections();    // 0x00671890
	~cRZIniFileSections();   // 0x00662B30
	void clear();            // 0x00662AF0
	void *find(const cRZString &name);   // 0x00662840 (the node, or the header)
	void *header;
private:
	void *data[2];
};

// +0x28: the entries, (key, value) string pairs (12 bytes)
class cRZIniFileEntries
{
public:
	cRZIniFileEntries();    // 0x0081D200
	~cRZIniFileEntries();   // 0x0081D1B0
private:
	void *data[3];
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
	virtual void Method13();
	virtual void Method14();
	virtual bool SectionExists(const cIGZString &section);
	virtual bool SetLeaveFileOpenBetweenOperations(bool value);
	virtual bool LoadSectionNames(bool create);
	virtual void Method18();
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

#pragma code_seg(".text$0091C574")
bool cRZIniFile::SetFile(cIGZFile *newFile)
{
	if (newFile != file)
	{
		Close();
		if (newFile)
			newFile->AddRef();
		if (file)
			file->Release();
		file = newFile;
		if (!newFile)
		{
			file = (cIGZFile *)new cRZFile;
			file->AddRef();
			file->SetPath(path);
		}
	}
	return true;
}

#pragma code_seg(".text$0091C699")
bool cRZIniFile::SetLeaveFileOpenBetweenOperations(bool value)
{
	if (flag18 != value)
	{
		flag18 = value;
		if (!value)
			Close();
	}
	return true;
}

#pragma code_seg(".text$0091CB95")
void cRZIniFile::SetPath(const cRZString &newPath)
{
	if (dirty)
		Close();
	path = newPath;
}

#pragma code_seg(".text$0091CDE3")
cRZIniFile::~cRZIniFile()
{
	if (file->IsOpen())
		file->Close();
	if (file)
	{
		file->Release();
		file = NULL;
	}
}

#pragma code_seg(".text$0091CE29")
bool cRZIniFile::Close()
{
	if (file->IsOpen())
		file->Close();
	sections.clear();
	dirty = false;
	return true;
}

#pragma code_seg(".text$0091CE6E")
cRZIniFile::cRZIniFile() : flag18(true), dirty(false), file(NULL), flag38(false)
{
	file = (cIGZFile *)new cRZFile;
	file->AddRef();
}

#pragma code_seg(".text$0091CEE3")
cRZIniFile::cRZIniFile(const cRZString &newPath) : path(newPath), flag18(true), dirty(false), file(NULL)
{
	file = (cIGZFile *)new cRZFile(newPath);
	file->AddRef();
}

#pragma code_seg(".text$0091CF46")
cRZIniFile::cRZIniFile(cIGZFile *newFile) : flag18(true), dirty(false)
{
	file = newFile;
	if (!file)
		file = (cIGZFile *)new cRZFile;
	file->AddRef();
}

#pragma code_seg(".text$0091C6B3")
bool cRZIniFile::WriteNumber(const cRZString &section, const cRZString &key, int value)
{
	if (section.size() && key.size())
	{
		cRZString text;
		RZStringSprintf(&text, "%ld", value);
		return WriteEntry(section, key, text);
	}
	return false;
}

// (binary data is stored as hexadecimal text)
#pragma code_seg(".text$0091C722")
bool cRZIniFile::WriteBinaryEntry(const cRZString &section, const cRZString &key, const void *data, uint32_t size)
{
	bool result = false;
	if (section.size() && key.size())
	{
		char *hex = new char[size * 2 + 1];
		RZBinaryToHex(data, size, hex);
		hex[size * 2] = 0;
		bool stored;
		{
			cRZString text(hex);
			stored = WriteEntry(section, key, text);
		}
		if (stored)
			result = true;
		delete[] hex;
	}
	return result;
}

#pragma code_seg(".text$0091C7B5")
uint32_t cRZIniFile::ReadBinaryEntry(const cRZString &section, const cRZString &key, void **data)
{
	cRZString text;
	if (ReadEntry(section, key, text))
	{
		*data = new char[text.size() / 2];
		if (!RZHexToBinary(text.data(), text.size(), *data))
		{
			delete[] (char *)*data;
			*data = NULL;
			return 0;
		}
	}
	return text.size() / 2;
}

#pragma code_seg(".text$0091C84F")
uint32_t cRZIniFile::ReadBinaryEntry(const cRZString &section, const cRZString &key, void *data, uint32_t size)
{
	cRZString text;
	if (ReadEntry(section, key, text))
	{
		uint32_t length = size * 2;
		if (length > text.size())
			length = text.size();
		if (RZHexToBinary(text.data(), length, data))
			return length / 2;
		return 0;
	}
	return 0;
}

#pragma code_seg(".text$0091C8D2")
bool cRZIniFile::ReadNumber(const cRZString &section, const cRZString &key, int *value)
{
	cRZString text;
	if (ReadEntry(section, key, text) && sscanf(text.data(), "%ld", value) == 1)
		return true;
	return false;
}

// (section names are not case-sensitive)
#pragma code_seg(".text$0091C95A")
bool cRZIniFile::SectionExists(const cIGZString &section)
{
	if (!dirty && !LoadSectionNames(false))
		return false;
	cRZString name(section);
	name.MakeLower();
	if (!flag18)
		Close();
	void *end = sections.header;
	return sections.find(name) != end;
}

// (Open, 0x0091C5DB, is a near miss: the original keeps the access mode in ebx)

#pragma code_seg()
