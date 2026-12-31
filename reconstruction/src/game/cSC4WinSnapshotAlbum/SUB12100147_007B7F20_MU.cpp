#include <string>
#include "cRZFile.h"

//@@block 007B7F20
#pragma code_seg(".text$007B7F20")
// Scrambles the text of source into dest.
bool FUN_007b7f20(cRZString *source, cRZString *dest)
{
	cRZString text(*source);
	for (unsigned i = 0; i < text.size(); i++)
		text[i] ^= 0x7b;
	*dest = text;
	return true;
}
#pragma code_seg()

class cSC4WinSnapshotAlbum
{
public:
	void FUN_007b9140(cRZString *name, cRZString *path);
	bool Save(cRZString *name, cRZString *text);
};

//@@block 007BA030
#pragma code_seg(".text$007BA030")
bool cSC4WinSnapshotAlbum::Save(cRZString *name, cRZString *text)
{
	cRZString path;
	cRZString scrambled;
	FUN_007b9140(name, &path);
	FUN_007b7f20(text, &scrambled);

	cRZFile file(path);
	if (file.Open(2, 3, 1))
	{
		file.SetLength(0);
		file.SeekToPosition(0);
		file.Write(scrambled.begin(), scrambled.size());
		file.Close();
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/cSC4WinSnapshotAlbum/SUB12100147_007B7F20_MU.cpp
// merge-vas: 007BA030
