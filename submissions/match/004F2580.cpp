#include <vector>
#include "gzcom.h"

struct cSongEntry
{
	uint32_t property;   // the exemplar property the entry comes from
	uint32_t titleID;    // +0x04
	int field_0x08;
	bool enabled;        // +0x0c, by default
};
struct cPlaylistInfo
{
	int field_0x00;
	int field_0x04;
	std::vector<cSongEntry> songs;   // +0x08
	char pad_0x14[0x1c];
};
extern cPlaylistInfo gPlaylists[2];   // 0x00B21A88: region, mayor (by their folders)

struct cAudioPreferences
{
	enum { kMaxSongs = 30 };
	char pad_0x00[0x2c];
	bool mayorSongs[kMaxSongs];    // +0x2c
	bool regionSongs[kMaxSongs];   // +0x4a
};
extern cAudioPreferences *gAudioPreferences;   // 0x00B43CD8

class cSC4AudioPreferencesWinProc
{
public:
	static void SetDefaultSongFlags();   // our name
};

// Fills the song flags of one playlist from the start.
// codegen-only: flags and count in one struct passed by reference, count set in the body; known only from the bytes
struct cSongFlagWriter
{
	int count;
	bool *flags;
	cSongFlagWriter(bool *songFlags) : flags(songFlags) { count = 0; }
};

__forceinline void CopySongFlags(const cSongEntry *song, const cSongEntry *end, cSongFlagWriter &writer)
{
	for (; song != end && writer.count < cAudioPreferences::kMaxSongs; ++song, ++writer.count)
		writer.flags[writer.count] = song->enabled;
}

// Sets the song flags in the audio preferences to the defaults of both playlists.
#pragma code_seg(".text$004F2580")
void cSC4AudioPreferencesWinProc::SetDefaultSongFlags()
{
	{
		cSongFlagWriter writer(gAudioPreferences->mayorSongs);
		CopySongFlags(gPlaylists[1].songs.begin(), gPlaylists[1].songs.end(), writer);
	}
	{
		cSongFlagWriter writer(gAudioPreferences->regionSongs);
		CopySongFlags(gPlaylists[0].songs.begin(), gPlaylists[0].songs.end(), writer);
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
