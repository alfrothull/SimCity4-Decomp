// cSC4WinAnimationRecorder_00795180::GetGXDirectory: finds the directory of the graphics tool gx.exe, in "Bin\GX\" below
// one of the parent directories of the game, and notes whether the tool is there.
// codegen-only: no vtable store for the string interfaces, both plain forms were tested in this file
#define GZ_UNKNOWN_NOVTABLE
#include <string>
#include "cRZString.h"
#include "cISC4App.h"
// codegen-only: the game's library copies char * ranges byte by byte (see its out-of-line range
// constructor at 0x00408420) and only const char * ranges with memmove (0x00407FA0).
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
#include "gzcom.h"

class cRZDirectory_00795180
{
public:
	static bool DoesDirectoryExist(const cRZString &path);   // 0x0091B6CA
};
bool RZFileExists_00795180(const cIGZString &path);                                          // 0x00919E96
bool RZSplitPathStrings_00795180(const cRZString *path, cRZString *parts, int *partCount);   // 0x0091958B

extern cISC4App *gSC4App_00795180;   // 0x00B43C94

class cSC4WinAnimationRecorder_00795180
{
public:
	bool GetGXDirectory();

	uint8_t pad_0x000[0x1a4];
	bool mFoundGX;            // +0x1a4
	cRZString mGXDirectory;   // +0x1a8
};

#pragma code_seg(".text$00795180")
bool cSC4WinAnimationRecorder_00795180::GetGXDirectory()
{
	if (mGXDirectory.empty() || !cRZDirectory_00795180::DoesDirectoryExist(mGXDirectory))
	{
		mGXDirectory = "<unknown>";
		cRZString directory;
		if (gSC4App_00795180)
		{
			gSC4App_00795180->GetAppDirectory(directory);
			cRZString parts[2];
			int partCount = 2;
			while (RZSplitPathStrings_00795180(&directory, parts, &partCount) && partCount == 2)
			{
				cRZString candidate_00795180(parts[1] + "Bin" + '\\' + "GX" + '\\');
				if (cRZDirectory_00795180::DoesDirectoryExist(candidate_00795180))
				{
					mGXDirectory = candidate_00795180;
					break;
				}
				directory = parts[1];
			}
		}
	}
	cRZString program(mGXDirectory + "gx.exe");
	mFoundGX = RZFileExists_00795180(program);
	return mFoundGX;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
