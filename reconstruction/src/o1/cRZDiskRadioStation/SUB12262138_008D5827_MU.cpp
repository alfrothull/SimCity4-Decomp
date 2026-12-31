// flags: o1
// Radio / playlist code of the framework. Names inferred from the Mac build (cRZDiskRadioStation_008D5827, cGZPlayList_008D5827).
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cRZFile.h"

class cGZPlayListEntry_008D5827
{
public:
	cGZPlayListEntry_008D5827(const cGZPlayListEntry_008D5827 &o);                          // 0x008D3C38
	cGZPlayListEntry_008D5827 &operator=(const cGZPlayListEntry_008D5827 &o);               // 0x008D50DB
	~cGZPlayListEntry_008D5827();                                                  // 0x0091C947
	cRZString title;
	cRZString path;
	uint32_t length;
};

class cGZPlayList_008D5827
{
public:
	cGZPlayList_008D5827();    // 0x008D569F
	~cGZPlayList_008D5827();   // 0x008D56C8
	bool Open(const cIGZString &file);   // 0x008D6B22

	std::vector<cGZPlayListEntry_008D5827> entries;   // +0x00
	cRZString path;                          // +0x0C
	cRZString dir;                           // +0x20
	cRZString text;                          // +0x34
};

extern const char *DAT_00b16060_008D5827;   // comma separated playlist extensions

class cRZDiskRadioStation_008D5827
{
public:
	void ExpandPlayLists(cRZString &dir, std::list<cRZString> &items);
};

#pragma code_seg(".text$008D5827")
void cRZDiskRadioStation_008D5827::ExpandPlayLists(cRZString &dir, std::list<cRZString> &items)
{
	std::list<cRZString>::iterator it = items.begin();
	if (it == items.end())
		return;
	do
	{
		cRZString &entry = *it;
		cRZString ext;
		cRZString tail;
		cRZString extensions(DAT_00b16060_008D5827);
		bool more;
		do
		{
			more = extensions.SplitTokenDelimited(',', ext);
			ext.Erase(0, 1);
			tail = entry.Right(ext.Strlen());
			if (tail.IsEqual(&ext, false))
			{
				cGZPlayList_008D5827 playList;
				cRZString path;
				cRZFile file(entry);
				if (cRZFile::FileExists(entry))
					path = entry;
				else
					path = dir + entry;
				if (playList.Open(path))
				{
					std::vector<cGZPlayListEntry_008D5827> songs;
					songs = playList.entries;
					for (uint32_t i = 0; i < songs.size(); i++)
					{
						cRZString song;
						static_cast<cIGZString &>(song) = songs[i].path;
						items.push_back(song);
					}
				}
				it = items.erase(it);
				--it;
			}
		} while (more);
		++it;
	} while (it != items.end());
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
