// codegen-only: novtable on both interface bases, because the two string locals are built without the interface vtable
// stores; plain forms tested in this file: 0.010 (two extra stores).
#define GZ_UNKNOWN_NOVTABLE
#include <string>
#include <list>
#include "gzcom.h"
#include "cRZFile.h"

// One entry of the list at +0x40.
struct cFileRecord_004DFCB0
{
	cFileRecord_004DFCB0(int first, int second);        // 0x004DE7F0
	cFileRecord_004DFCB0(const cFileRecord_004DFCB0 &other);     // 0x004DE910
	~cFileRecord_004DFCB0();                            // 0x004DE8B0

	int first, second;
	cRZString name;          // +0x08
	cRZString path;          // +0x1c
	cRZString newPath;       // +0x30
	cRZString pattern;       // +0x44
};

class cFileRecordOwner_004DFCB0
{
public:
	bool MakeNewFileName_004DFCB0(const cRZString *base, cRZString *newPath, cRZString *pattern);   // 0x004DF0A0
	bool Add(const cRZString *name, const cRZString *path, int first, int second);

private:
	char pad_0x00[0x40];
	std::list<cFileRecord_004DFCB0> mRecords;           // +0x40
};

#pragma code_seg(".text$004DFCB0")
bool cFileRecordOwner_004DFCB0::Add(const cRZString *name, const cRZString *path, int first, int second)
{
	bool added = false;
	cRZString newPath;
	cRZString pattern;
	if (MakeNewFileName_004DFCB0(path, &newPath, &pattern))
	{
		if (cRZFile::FileExists(*path))
		{
			if (cRZFile::FileExists(newPath))
				cRZFile::Remove(newPath);
		}
		else
		{
			cFileRecord_004DFCB0 record(first, second);
			record.name = *name;
			record.path = *path;
			record.newPath = newPath;
			record.pattern = pattern;
			mRecords.push_back(record);
			added = true;
		}
	}
	return added;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
