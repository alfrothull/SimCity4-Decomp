// cSCResManager_00681DA0: adds one input file or directory to the list and opens it if asked (0x00681DA0).
#include <vector>
#include <map>
#include <string>
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZCOM.h"

// Smart pointer that keeps a reference while it holds an object.

cIGZCOM *RZGetCOM_00681DA0();   // 0x0090DDF1

struct cInputListener_00681DA0
{
	int pad_0x00[4];
};
class cIGZDirectoryScanner_00681DA0
{
public:
	virtual void vfn_0x00_00681DA0();
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_00681DA0();
	virtual bool Init();                                            // +0x10
	virtual void vfn_0x14_00681DA0();
	virtual bool Start();                                           // +0x18
	virtual void vfn_0x1c_00681DA0();
	virtual void SetListener(cInputListener_00681DA0 &listener);             // +0x20
	virtual void vfn_0x24_00681DA0();
	virtual void SetPath(const cIGZString &path, uint32_t flags, bool recursive);   // +0x28
};

struct cInputPath_00681DA0
{
	cInputPath_00681DA0();                          // 0x00680BE0
	cInputPath_00681DA0(const cInputPath_00681DA0 &other);   // 0x00680D20
	cRZString directory;
	cRZString path;
	bool searchSubdirectories;             // +0x28
};
void FindParentDirectory_00681DA0(const char *path, std::string &directory);   // 0x00680E30

class cSCResManager_00681DA0
{
public:
	void AddInputFilePath(const char *path, unsigned char flags);

	int pad_0x00;
	cInputListener_00681DA0 mListener;                 // +0x04
	std::vector<cInputPath_00681DA0> mInputPaths;      // +0x14
	int pad_0x20[5];
	bool mChanged;                            // +0x34
	std::map<cRZString, cRZAutoRefCount<cIGZDirectoryScanner_00681DA0> > mScanners;   // +0x38
};

#pragma code_seg(".text$00681DA0")
void cSCResManager_00681DA0::AddInputFilePath(const char *path, unsigned char flags)
{
	cInputPath_00681DA0 input;
	input.path = cRZString(path);
	input.searchSubdirectories = (flags & 1) != 0;
	FindParentDirectory_00681DA0(path, input.directory);
	mInputPaths.push_back(input);
	if ((flags & 2) && mScanners.find(input.directory) == mScanners.end())
	{
		cRZAutoRefCount<cIGZDirectoryScanner_00681DA0> scanner;
		RZGetCOM_00681DA0()->GetClassObject(0xe953da68, 0xe953da64, scanner.AsPPVoid());
		if (scanner)
		{
			scanner->Init();
			scanner->SetListener(mListener);
			scanner->SetPath(input.directory, 0x18, true);
			scanner->Start();
			mScanners[input.directory] = scanner;
		}
	}
	mChanged = true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
