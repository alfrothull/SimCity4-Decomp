// flags: o1
// cGZPlayList_008D64E3: the readers of the radio's playlist files (Open, extended .m3u).
#include <string.h>
#include <string>
#include <vector>
#include <stdlib.h>
#include "gzcom.h"
#include "cRZFile.h"

// one playlist entry (Mac: cGZPlayListEntry_008D64E3): title, path, length
class cGZPlayListEntry_008D64E3
{
public:
	cGZPlayListEntry_008D64E3(const cGZPlayListEntry_008D64E3 &o);                          // 0x008D3C38
	cGZPlayListEntry_008D64E3(uint32_t length, const cIGZString &title, const cIGZString &path);   // 0x008D6171
	cGZPlayListEntry_008D64E3 &operator=(const cGZPlayListEntry_008D64E3 &o);               // 0x008D50DB
	// (no user destructor: the implicit one is inlined here; its out-of-line copy is 0x0091C947)
	cRZString title;
	cRZString path;
	uint32_t length;
};

// playlist path / line helpers (the Mac names: cGZPlayList_008D64E3::_FindNotOneOf ...)
class cGZPlayList_008D64E3
{
public:
	cGZPlayList_008D64E3();    // 0x008D569F
	~cGZPlayList_008D64E3();   // 0x008D56C8
	bool ParseExtM3UFormat();   // 0x008D64E3
	bool ParseM3UFormat_008D64E3();      // 0x008D66C9
	bool ParsePLSFormat_008D64E3();      // 0x008D6824
	bool Open(const cIGZString &file);   // 0x008D6B22
	bool FindNotOneOf_008D64E3(cRZString &s, cRZString &set, uint32_t *pos);       // 0x008D5F5B
	bool FindOneOf_008D64E3(cRZString &s, cRZString &set, uint32_t *pos);          // 0x008D5FDC
	bool GrabSegment_008D64E3(cRZString &s, cRZString &out, uint32_t start);       // 0x008D6056
	bool StripEndSegment_008D64E3(cRZString &s);                                   // 0x008D60C4
	bool IsSpec_008D64E3(cRZString &s, cRZString &out);                            // 0x008D6123
	void AddNextPathSegment_008D64E3(cRZString &s, cRZString &out);                // 0x008D6196
	bool GetLine_008D64E3(cRZString &src, cRZString &out);                         // 0x008D6258
	bool MakeAbsolutePath_008D64E3(cRZString &base, cRZString &rel, cRZString &out);   // 0x008D6352

	std::vector<cGZPlayListEntry_008D64E3> entries;   // +0x00
	cRZString path;                          // +0x0C
	cRZString dir;                           // +0x20
	cRZString text;                          // +0x34
};

bool RZPathAbsolute_008D64E3(const cIGZString &src, cRZString *dst);   // 0x0091AA3B (cdecl)
void RZPathDirectory_008D64E3(cRZString *path, cRZString *dir);        // 0x0091A847 (cdecl)

#pragma code_seg(".text$008D64E3")
bool cGZPlayList_008D64E3::ParseExtM3UFormat()
{
	for (;;)
	{
		cRZString line;
		if (!GetLine_008D64E3(text, line))
			return true;
		if (!line.BeginsWith("#EXTINF:", 8))
			return false;
		cRZString a(line.SplitToken(":"));
		cRZString b(line.SplitToken(","));
		int len = atoi(b.ToChar());
		cRZString name;
		if (!GetLine_008D64E3(text, name))
			return false;
		MakeAbsolutePath_008D64E3(dir, name, name);
		entries.push_back(cGZPlayListEntry_008D64E3(len, line, name));
	}
}

#pragma code_seg(".text$008D6B22")
bool cGZPlayList_008D64E3::Open(const cIGZString &file)
{
	if (!RZPathAbsolute_008D64E3(file, &path))
		static_cast<cIGZString &>(path) = file;
	RZPathDirectory_008D64E3(&path, &dir);
	cRZFile f(file);
	if (!f.Open(1, 2, 1))
		return false;
	int32_t size = f.Length();
	text.Resize(size);
	char *buf = new char[size];
	bool ok = f.Read(buf, size);
	f.Close();
	if (!ok)
		return false;
	for (uint32_t i = 0; i < (uint32_t)(size - 1); ++i)
		if (buf[i] == 0)
			buf[i] = ' ';
	text.Strncpy(buf, size);
	delete[] buf;
	cRZString whole(text);
	cRZString line;
	GetLine_008D64E3(text, line);
	if (line == cRZString("#EXTM3U"))
		return ParseExtM3UFormat();
	if (line == cRZString("[playlist]"))
		return ParsePLSFormat_008D64E3();
	text = whole;
	return ParseM3UFormat_008D64E3();
}

#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
