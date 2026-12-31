// flags: o1
// Temporary file names: a unique name is created as an empty file.
#include <windows.h>
#include <time.h>
#include <vector>
#include <string>
#include "cRZFile.h"

bool RZGetTempPath(cRZString *path);              // 0x00918D35
uint32_t __cdecl NextCharLenB(const char *text, uint32_t length, int mode);   // 0x009106A9
extern int gRZMaxNameBytes;                      // 0x00B16994

// (cut a name to at most maxBytes, on a character boundary; takes the string in a register)
#pragma code_seg(".text$00918852")
static __declspec(noinline) void TruncateName(cRZString &name, uint32_t maxBytes)
{
	uint32_t i = 0;
	uint32_t size = name.length();
	const char *data = name.c_str();
	while (i < size)
	{
		uint32_t n = NextCharLenB(data + i, size - i, -2);
		if (n == 0 || n + i > maxBytes)
			break;
		i += n;
	}
	if (i < size)
		name.erase(i);
}

// (creates an empty file <temp directory><name><time><suffix>, counting the time down until the name is free)
#pragma code_seg(".text$0091A497")
bool __cdecl MakeTempPathName(cIGZString &name, const cIGZString *suffix)
{
	time_t seed = time(0);
	cRZString tempName;
	cRZString prefix(name);
	cRZString directory;
	cRZString suffixString;
	RZGetTempPath(&directory);
	if (suffix)
		suffixString = *suffix;
	else
		suffixString = ".tmp";
	TruncateName(prefix, gRZMaxNameBytes);
	if (prefix.empty())
		prefix = "RZ_";
	for (int i = 0; i < 10000; i++)
	{
		cRZString unused;   // (constructed and destroyed by the original, never read)
		tempName.Sprintf("%s%s%d%s", directory.c_str(), prefix.c_str(), seed, suffixString.c_str());
		cRZFile file(tempName);
		if (file.Open(3, 0, 0))
		{
			file.Close();
			name.FromChar(tempName.c_str(), tempName.size());
			return true;
		}
		seed--;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/o1/std/F170_tmpname.cpp
// merge-vas: 0091A497

// creates an empty file with an unused name in a directory; the name gets the given or the ".tmp" suffix
#pragma code_seg(".text$0091A686")
bool __cdecl MakeTempFileName(const cIGZString &directory, cIGZString &name, const cIGZString *suffix)
{
	time_t seed = time(0);
	cRZString tempName;
	cRZString prefix(name);
	cRZString suffixString;
	if (suffix)
		suffixString = *suffix;
	else
		suffixString = ".tmp";
	TruncateName(prefix, gRZMaxNameBytes);
	if (prefix.empty())
		prefix = "RZ_";
	for (int i = 0; i < 10000; i++)
	{
		cRZString unused;   // (constructed and destroyed by the original, never read)
		tempName.Sprintf("%s%s%d%s", directory.ToChar(), prefix.c_str(), seed, suffixString.c_str());
		cRZFile file(tempName);
		if (file.Open(3, 0, 0))
		{
			file.Close();
			name.FromChar(tempName.c_str(), tempName.size());
			return true;
		}
		seed--;
	}
	return false;
}
#pragma code_seg()
