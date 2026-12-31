// codegen-only: plain form tested (596 B, rel 0.391: extra vtable stores).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZMessageTarget.h"
#include "cIGZSystemService.h"
#include "cISC4App.h"

bool RZFileExists_00450100(const cIGZString &path);                                          // 0x00919E96
bool RZSplitPathStrings_00450100(const cRZString *path, cRZString *parts, int *partCount);   // 0x0091958B

class cIGZFrameWorkHooks_00450100
{
public:
	virtual void vfn_0x00_00450100();
};
class cSC4App_00450100 : public cIGZFrameWorkHooks_00450100, public cIGZSystemService, public cIGZMessageTarget, public cISC4App
{
public:
	bool FindTestScript(cRZString &fileName);
};
#pragma code_seg(".text$00450100")
// looks for the script as named, then in the script directory, then below the second part of that path
bool cSC4App_00450100::FindTestScript(cRZString &fileName)
{
	if (RZFileExists_00450100(fileName))
		return true;
	cRZString name(fileName);
	cRZString directory;
	GetTestScriptDirectory(directory);
	fileName = directory + name;
	if (RZFileExists_00450100(fileName))
		return true;
	int partCount = 2;
	cRZString parts[2];
	RZSplitPathStrings_00450100(&directory, parts, &partCount);
	fileName = parts[1] + name;
	if (RZFileExists_00450100(fileName))
		return true;
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
