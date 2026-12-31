// flags: o1
// cHitMan_0093906D::UnloadHitFile (+0x28 of its second vtable, so `this` arrives adjusted):
// makes the name an absolute upper-case path, then deletes and drops the loaded
// file of that name.
#include <string>
#include <list>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZAutoRefCount.h"

class cRZPathParts_0093906D
{
public:
	cRZPathParts_0093906D(const cRZString &path);   // 0x0091C2C5
	~cRZPathParts_0093906D();                       // 0x0043AF80
	cRZString &GetDrive();                 // 0x0091C3CF
	char parts[0x64];
};
char *RZJoinPath_0093906D(char *dest, const char *path, int maxLength, const char *base);   // 0x00917E7C
void RZGetServiceE0203660String07_0093906D(cRZString &out);   // 0x00913DDE

struct cIGZHitFile_0093906D : cIGZUnknown
{
	virtual void *GetData() = 0;
	virtual void S4() = 0;
	virtual void S5_0093906D() = 0;
	virtual void GetName(cRZString *out) = 0;   // +0x18
};
// (its copy constructor is 0x00966956; the body is visible as in the matched 0093880A)

void __cdecl RZFree_0093906D(void *p);   // 0x005E5620

class cHitMan_0093906D
{
public:
	bool UnloadHitFile(const cIGZString &fileName);   // 0x0093906D
	unsigned char pad_0x00[0x60];
	std::list<cRZAutoRefCount<cIGZHitFile_0093906D> > hitFiles;   // +0x60
};

#pragma code_seg(".text$0093906D")
bool cHitMan_0093906D::UnloadHitFile(const cIGZString &fileName)
{
	cRZString path(fileName);
	cRZPathParts_0093906D parts(path);
	if (parts.GetDrive().Strlen() == 0)
	{
		cRZString directory;
		RZGetServiceE0203660String07_0093906D(directory);
		char fullPath[0x104];
		RZJoinPath_0093906D(fullPath, path.ToChar(), 0x104, directory.ToChar());
		cRZString fullPathString_0093906D(fullPath);   // (built and freed without a use in the original)
		cRZString absolutePath_0093906D(fullPath);
		path = absolutePath_0093906D;
	}
	path.MakeUpper();
	std::list<cRZAutoRefCount<cIGZHitFile_0093906D> >::iterator end = hitFiles.end();
	cRZString name;
	std::list<cRZAutoRefCount<cIGZHitFile_0093906D> >::iterator it = hitFiles.begin();
	for (; it != end; ++it)
	{
		cRZAutoRefCount<cIGZHitFile_0093906D> file(*it);
		file->GetName(&name);
		if (name == path)
			break;
	}
	if (it == end)
		return true;
	cRZAutoRefCount<cIGZHitFile_0093906D> file(*it);
	RZFree_0093906D(file->GetData());
	hitFiles.erase(it);
	return true;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
