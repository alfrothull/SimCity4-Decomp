// flags: o1
// cRZDiskRadioStation (vtable 0x00ACC290, ctor 0x008D376E, size 0x100). Names from the Mac build.
#include <string.h>
#include <string>
#include <list>
#include <algorithm>
#include "gzcom.h"
#include "cRZFile.h"
#include "cIGZRadio.h"

#define SC4_ASSERT(name, c) typedef char name[(c) ? 1 : -1]

typedef cIGZRadio cIGZRadioX;

class cIRadioStation : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool OnIdle() = 0;
	virtual bool SetRadio(cIGZRadioX *radio) = 0;
	virtual void SetStation() = 0;
	virtual void UnsetStation() = 0;
	virtual void GetStationCallSign(uint8_t *out) = 0;
	virtual void GetStationDescription(cIGZString *out) = 0;
	virtual bool IsOnTheAir() = 0;
	virtual void SetPlaylistMode(uint32_t v) = 0;
	virtual void SetShuffleStrategy(uint32_t v) = 0;
	virtual void Slot14(std::list<cRZString> *src) = 0;
};

class cRZDiskRadioStation : public cIRadioStation
{
public:
	virtual ~cRZDiskRadioStation();
	virtual void LoadAllPlaylists();
	virtual void ShufflePlaylist(uint32_t kind);   // +0x44
	virtual void ShufflePlayList(cRZString &directory, std::list<cRZString> &files, int strategy);
	virtual void ShuffleCycle();
	virtual bool IsCycleTypePresent(uint32_t kind);
	virtual void MoveToNextPlaylistItem(uint32_t kind);
	virtual bool vfn_0x58();
	virtual bool StartPlayingNextSelectionOfGivenType(uint32_t kind);
	virtual void ReadCallSignFromDisk();
	virtual void ExpandPlayLists(cRZString &directory, std::list<cRZString> &files);
	virtual bool PlayNextSelectionNotOnExclusionList();

	bool DoesFileExist(const cIGZString &name);   // 0x008D3EE0

	char pad_0x04[0x3c];
	cIGZRadio *radio;                          // +0x40
	void *sound;                               // +0x44
	cRZString field_0x48, field_0x5c, field_0x70;
	// one directory, file list and last played file per kind of selection (songs first)
	cRZString songDirectory;                                    // +0x84
	std::list<cRZString> songs;                                 // +0x98
	std::list<cRZString>::iterator currentSong;                 // +0x9c
	cRZString directory_0xa0;                                   // +0xa0
	std::list<cRZString> files_0xb4;                            // +0xb4
	std::list<cRZString>::iterator current_0xb8;                // +0xb8
	cRZString directory_0xbc;                                   // +0xbc
	std::list<cRZString> files_0xd0;                            // +0xd0
	std::list<cRZString>::iterator current_0xd4;                // +0xd4
	cRZString directory_0xd8;                                   // +0xd8
	std::list<cRZString> files_0xec;                            // +0xec
	std::list<cRZString>::iterator current_0xf0;                // +0xf0
	std::list<cRZString> filter;               // +0xf4
	uint32_t filterMode;                       // +0xf8 (1: skip the listed files, otherwise play only these)
	uint32_t field_0xfc;                       // +0xfc
};
SC4_ASSERT(assert_directory, offsetof(cRZDiskRadioStation, songDirectory) == 0x84);
SC4_ASSERT(assert_filter, offsetof(cRZDiskRadioStation, filter) == 0xf4);

#pragma code_seg(".text$008D3F8E")
bool cRZDiskRadioStation::PlayNextSelectionNotOnExclusionList()
{
	if (!songs.empty())
	{
		std::list<cRZString>::iterator start = currentSong;
		bool wrapped = false;
		for (++currentSong; currentSong != start; ++currentSong)
		{
			if (currentSong == songs.end())
			{
				if (wrapped)
					break;
				wrapped = true;
				currentSong = songs.begin();
			}
			// both are read before the mode is tested (0x8D3FE7), used in both branches and, for the
			// name, again after the search
			const cRZString &name = *currentSong;
			std::list<cRZString>::iterator end = filter.end();
			// each branch ends with its own DoesFileExist call; the compiler merges the two calls (0x8D4034)
			if (filterMode == 1)
			{
				if (end != std::find(filter.begin(), end, name) || !DoesFileExist(name))
					continue;
			}
			else
			{
				if (end == std::find(filter.begin(), end, name) || !DoesFileExist(name))
					continue;
			}
			cRZString path;
			path = *currentSong;
			if (!cRZFile::FileExists(path))
				path = songDirectory + path;
			radio->PlaySong(path);
			return true;
		}
		if (currentSong == start)
			ShufflePlaylist(field_0xfc);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
