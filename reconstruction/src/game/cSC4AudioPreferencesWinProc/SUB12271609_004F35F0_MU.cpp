// cSC4AudioPreferencesWinProc_004F2140::HandleControlMessage: the controls of the audio preferences dialog.
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include <vector>
#include <list>
#include "cRZString.h"
#include "cIGZWinSlider.h"
#include "cIGZMessageServer2.h"
#include "cIGZWin.h"
#include "cISC4App.h"

class cSLString_004F2140 : public cRZString
{
public:
	cSLString_004F2140(uint32_t group, uint32_t instance, bool load);   // 0x00603580
private:
	uint32_t mKey[3];
};

class cIGZMessage2 : public cIGZUnknown
{
public:
	cIGZMessage2();                         // 0x009134D6
	static void *operator new(unsigned int size);  // 0x009133DA
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType_004F2140() const;
	virtual void SetType(uint32_t type);           // +0x14
	virtual bool OpEq_004F2140(const cIGZMessage2 &other) const;
	virtual bool OpLess_004F2140(const cIGZMessage2 &other) const;
	virtual bool GetHasData1_004F2140() const;
	virtual uint32_t GetData1_004F2140() const;
	virtual void *GetVoid1_004F2140() const;
	virtual void SetData1(uint32_t data);          // +0x2c
	virtual void SetVoid1(void *data);             // +0x30
	virtual bool GetHasData2_004F2140() const;
	virtual uint32_t GetData2_004F2140() const;
	virtual void *GetVoid2_004F2140() const;
	virtual void SetData2_004F2140(uint32_t data);          // +0x40
	virtual void SetVoid2(void *data);             // +0x44
	virtual bool GetHasData3_004F2140() const;
	virtual uint32_t GetData3_004F2140() const;
	virtual void *GetVoid3_004F2140() const;
	virtual void SetData3(uint32_t data);          // +0x54
	char pad_0x04[0x2c - 4];
};

extern cIGZMessageServer2 *gMessageServer_004F2140;   // 0x00B43CCC

class cIGZWinBtn_004F2140 : public cIGZUnknown
{
public:
#define SLOT_004F2140(n) virtual void vfn_##n() = 0;
#define SLOT4_004F2140(n) SLOT_004F2140(n##0) SLOT_004F2140(n##4) SLOT_004F2140(n##8) SLOT_004F2140(n##c)
	SLOT_004F2140(0x0c) SLOT4_004F2140(0x1) SLOT4_004F2140(0x2) SLOT4_004F2140(0x3) SLOT4_004F2140(0x4) SLOT4_004F2140(0x5) SLOT4_004F2140(0x6) SLOT4_004F2140(0x7) SLOT4_004F2140(0x8)
	SLOT4_004F2140(0x9) SLOT4_004F2140(0xa) SLOT4_004F2140(0xb) SLOT4_004F2140(0xc) SLOT4_004F2140(0xd) SLOT4_004F2140(0xe) SLOT4_004F2140(0xf) SLOT_004F2140(0x100) SLOT_004F2140(0x104) SLOT_004F2140(0x108)
	virtual bool GetFlag(int state) = 0;              // +0x10c
	virtual void SetFlag(int state, int value) = 0;     // +0x110
};

class cSoundPlayer_004F2140 : public cIGZUnknown
{
public:
	SLOT_004F2140(0x0c) SLOT4_004F2140(0x1) SLOT_004F2140(0x20) SLOT_004F2140(0x24) SLOT_004F2140(0x28)
	virtual void Play(int count, uint32_t soundID, int arg3, int arg4, int arg5) = 0;   // +0x2c
};
extern cSoundPlayer_004F2140 *gSoundPlayer_004F2140;   // 0x00B43CB8

extern cISC4App *gApp_004F2140;   // 0x00B43C94

class cIGZFrameWork_004F2140 : public cIGZUnknown
{
public:
	SLOT_004F2140(0x0c) SLOT_004F2140(0x10)
	virtual bool GetSystemService(uint32_t serviceID, uint32_t iid, void **outPtr) = 0;   // +0x14
};
cIGZFrameWork_004F2140 *RZGetFrameWork_004F2140();   // 0x008793EC

class cIGZRadio_004F2140 : public cIGZUnknown
{
public:
	SLOT_004F2140(0x0c) SLOT4_004F2140(0x1) SLOT4_004F2140(0x2) SLOT4_004F2140(0x3) SLOT4_004F2140(0x4) SLOT4_004F2140(0x5) SLOT4_004F2140(0x6) SLOT4_004F2140(0x7)
	virtual bool GetCurrentSong(cRZString &name) = 0;   // +0x80
#undef SLOT4
#undef SLOT
};

// Holds the radio service for as long as it lives.
class cRadioPtr_004F2140
{
public:
	cRadioPtr_004F2140() : mService_004F2140(0)
	{
		cIGZFrameWork_004F2140 *frameWork = RZGetFrameWork_004F2140();
		if (frameWork)
			frameWork->GetSystemService(0x1d07b39f, 0xe0510260, (void **)&mService_004F2140);
	}
	~cRadioPtr_004F2140();   // 0x004EDF00
	operator cIGZRadio_004F2140 *() const { return mService_004F2140; }
	cIGZRadio_004F2140 *operator->() const { return mService_004F2140; }
private:
	cIGZRadio_004F2140 *mService_004F2140;
};

struct cSongEntry_004F2140
{
	int field_0x00;
	uint32_t titleID;
	int field_0x08;
	int field_0x0c;
};
struct cPlaylistInfo_004F2140
{
	int field_0x00;
	int field_0x04;
	std::vector<cSongEntry_004F2140> songs;       // +0x08
	int field_0x14;
	std::list<cRZString> excludedSongs;  // +0x18
	cRZString directory;                 // +0x1c
};
extern cPlaylistInfo_004F2140 gPlaylists_004F2140[2];      // 0x00B21A88
extern bool gPlaylistsRead_004F2140;              // 0x00B21A39
extern bool gPlaylistsChanged_004F2140;           // 0x00B21A38
extern uint32_t gMinSoundVolume_004F2140;         // 0x00B21A40
extern uint32_t gMinMusicVolume_004F2140;         // 0x00B21A3C
extern uint32_t kFirstSongButton_004F2140[2];     // 0x00B0987C

struct cAudioSettings_004F2140
{
	bool enabled;             // +0x00
	uint32_t soundVolume;     // +0x04
	uint32_t musicVolume;     // +0x08
	int quality;              // +0x0c
	char pad_0x10[0x18];
	bool regionSongs[0x1e];   // +0x28
	bool citySongs[0x1e];     // +0x46
	bool playListedSongs;     // +0x64
};
struct cAudioPreferences_004F2140
{
	int field_0x00;
	cAudioSettings_004F2140 settings;
};
extern cAudioPreferences_004F2140 *gAudioPreferences_004F2140;   // 0x00B43CD8

uint32_t SliderToVolume_004F2140(int position, int slider);          // 0x004F1F90
void StaticInit_004F2140();                                        // 0x004F2B70
void ReadPlaylistInfoFromExemplar_004F2140(int playlist);            // 0x004F2910
void SendPlaylistMessage_004F2140(uint32_t type, int data1, int data2);   // 0x004F20E0
cPlaylistInfo_004F2140 *GetPlaylistInfo_004F2140(int playlist);               // 0x004F1F70

inline void ReadPlaylists_004F2140()
{
	if (!gPlaylistsRead_004F2140)
	{
		gPlaylistsRead_004F2140 = true;
		gPlaylistsChanged_004F2140 = false;
		StaticInit_004F2140();
		ReadPlaylistInfoFromExemplar_004F2140(0);
		ReadPlaylistInfoFromExemplar_004F2140(1);
	}
}

// The flags of the songs of one playlist, one per song.
inline bool *GetSongFlags_004F2140(int playlist)
{
	bool *songFlags = 0;
	switch (playlist)
	{
	case 1:
		songFlags = gAudioPreferences_004F2140->settings.regionSongs;
		break;
	case 0:
		songFlags = gAudioPreferences_004F2140->settings.citySongs;
		break;
	}
	return songFlags;
}

// The integrated 0x004F3410, expanded here for both playlists.
inline void UpdateExclusionList_004F2140(int playlist)
{
	ReadPlaylists_004F2140();
	cPlaylistInfo_004F2140 *info = 0;
	if (playlist >= 0 && playlist < 2)
		info = &gPlaylists_004F2140[playlist];
	bool *songFlags = GetSongFlags_004F2140(playlist);
	bool playListed = gAudioPreferences_004F2140->settings.playListedSongs;
	if (info && songFlags)
	{
		int count = info->songs.size();
		info->excludedSongs.clear();
		for (int i = 0; i < count; i++)
		{
			if (playListed != songFlags[i])
			{
				cRZString title_004F2140(cSLString_004F2140(0x8a635d24, info->songs[i].titleID, true));
				info->excludedSongs.push_back(title_004F2140);
			}
		}
		cIGZMessage2 *message = new cIGZMessage2();
		message->AddRef();
		message->SetType(0xa611b34);
		switch (playlist)
		{
		case 1:
			message->SetData1(0);
			break;
		case 0:
			message->SetData1(1);
			break;
		}
		message->SetVoid2(&info->excludedSongs);
		message->SetData3(playListed);
		gMessageServer_004F2140->MessagePost(message, 0);
		message->Release();
	}
}

struct tGridCell_004F2140 { int column, row; };
// The list of songs in the dialog.
class cIGZWinGrid_004F2140
{
public:
	virtual void vfn_0x00_004F2140(); virtual void vfn_0x04_004F2140(); virtual void vfn_0x08_004F2140(); virtual void vfn_0x0c_004F2140();
	virtual void vfn_0x10_004F2140(); virtual void vfn_0x14_004F2140(); virtual void vfn_0x18_004F2140(); virtual void vfn_0x1c_004F2140();
	virtual void vfn_0x20_004F2140(); virtual void vfn_0x24_004F2140(); virtual void vfn_0x28_004F2140(); virtual void vfn_0x2c_004F2140();
	virtual void vfn_0x30_004F2140(); virtual void vfn_0x34_004F2140(); virtual void vfn_0x38_004F2140(); virtual void vfn_0x3c_004F2140();
	virtual void vfn_0x40_004F2140(); virtual void vfn_0x44_004F2140(); virtual void vfn_0x48_004F2140(); virtual void vfn_0x4c_004F2140();
	virtual void vfn_0x50_004F2140(); virtual void vfn_0x54_004F2140(); virtual void vfn_0x58_004F2140(); virtual void vfn_0x5c_004F2140();
	virtual void vfn_0x60_004F2140(); virtual void vfn_0x64_004F2140(); virtual void vfn_0x68_004F2140(); virtual void vfn_0x6c_004F2140();
	virtual void vfn_0x70_004F2140(); virtual void vfn_0x74_004F2140(); virtual void vfn_0x78_004F2140(); virtual void vfn_0x7c_004F2140();
	virtual void vfn_0x80_004F2140(); virtual void vfn_0x84_004F2140(); virtual void vfn_0x88_004F2140(); virtual void vfn_0x8c_004F2140();
	virtual void vfn_0x90_004F2140(); virtual void vfn_0x94_004F2140(); virtual void vfn_0x98_004F2140(); virtual void vfn_0x9c_004F2140();
	virtual int GetSelectionCount();                          // +0xa0
	virtual void GetSelection(tGridCell_004F2140 *cells, int *count);  // +0xa4
};
class cSC4AudioPreferencesWinProc_004F2140
{
public:
	virtual bool QueryInterface(uint32_t riid, void **outPtr);
	bool HandleControlMessage(uint32_t controlID, cIGZWin *window, int value);
	void UpdateSoundSys_004F2140();                          // 0x004F2230
	void UpdatePreferences_004F2140(cAudioSettings_004F2140 *settings);  // 0x004F2520
	void EndDialog_004F2140();                                  // 0x004F2480
	bool IsSongEnabled_004F2140(cIGZString *name);              // 0x004F2D70

	// The integrated 0x004F2370 and 0x004F23D0: cl has to see that they leave the playlist and the row alone.
	bool GetSelectedRow_004F2140(int *row)
	{
		bool found = false;
		if (mSongGrid && mSongGrid->GetSelectionCount() > 0)
		{
			int count = 1;
			tGridCell_004F2140 cell;
			mSongGrid->GetSelection(&cell, &count);
			if (count > 0)
			{
				*row = cell.row;
				found = true;
			}
		}
		return found;
	}
	cSongEntry_004F2140 *GetSongAtRow_004F2140(int *row, int *playlist)
	{
		cSongEntry_004F2140 *song = 0;
		if (*row >= 0)
		{
			int count = gPlaylists_004F2140[0].songs.size();
			if (*row < count)
			{
				*playlist = 0;
				return &gPlaylists_004F2140[0].songs[*row];
			}
			*row -= count;
			if ((uint32_t)*row < gPlaylists_004F2140[1].songs.size())
			{
				*playlist = 1;
				song = &gPlaylists_004F2140[1].songs[*row];
			}
		}
		return song;
	}
private:
	int field_0x04;
	cRZAutoRefCount<cIGZWinGrid_004F2140> mSongGrid;   // +0x08
	bool mPreviewing;                // +0x0c
	int field_0x10;
	cAudioSettings_004F2140 mSavedSettings;   // +0x14
};

// The ID of the button of the first song of a playlist; the other songs follow it.
inline uint32_t FirstSongButton_004F2140(int playlist)
{
	return kFirstSongButton_004F2140[playlist];
}

// Switches one song of a playlist on or off.
inline void SetSongFlag_004F2140(int playlist, int song, bool enabled)
{
	GetSongFlags_004F2140(playlist)[song] = enabled;
}
#pragma code_seg(".text$004F2140")
static __declspec(noinline) bool IsButtonChecked_004F2140(cIGZWin *window, uint32_t buttonID)
{
	bool checked = false;
	if (window)
	{
		cRZAutoRefCount<cIGZWinBtn_004F2140> button;
		if (window->GetChildAsRecursive(buttonID, 0x22ba0121, button.AsPPVoid()))
			checked = button->GetFlag(2);
		button = 0;
	}
	return checked;
}
#pragma code_seg(".text$004F21B0")
static __declspec(noinline) void CheckButton_004F2140(cIGZWin *window, uint32_t buttonID, int checked)
{
	if (window)
	{
		cRZAutoRefCount<cIGZWinBtn_004F2140> button;
		if (window->GetChildAsRecursive(buttonID, 0x22ba0121, button.AsPPVoid()))
			button->SetFlag(2, checked);
		button = 0;
	}
}
#pragma code_seg(".text$004F35F0")
bool cSC4AudioPreferencesWinProc_004F2140::HandleControlMessage(uint32_t controlID, cIGZWin *window, int value)
{
	cAudioSettings_004F2140 &settings = gAudioPreferences_004F2140->settings;
	switch (controlID)
	{
	case 0x8a550c53:
	{
		cIGZWinSlider *slider = 0;
		if (!window->GetChildAsRecursive(0x8a550c53, 0x21325207, (void **)&slider))
			break;
		int position = slider->GetValue();   // read before the slider is released
		slider->Release();
		uint32_t volume = SliderToVolume_004F2140(position, 0);
		settings.soundVolume = volume > gMinSoundVolume_004F2140 ? volume : 0;
		UpdateSoundSys_004F2140();
		return true;
	}
	case 0x8a550c51:
	{
		cIGZWinSlider *slider = 0;
		if (!window->GetChildAsRecursive(0x8a550c51, 0x21325207, (void **)&slider))
			break;
		int position = slider->GetValue();   // read before the slider is released
		slider->Release();
		uint32_t volume = SliderToVolume_004F2140(position, 1);
		settings.musicVolume = volume > gMinMusicVolume_004F2140 ? volume : 0;
		UpdateSoundSys_004F2140();
		return true;
	}
	case 0x8a550c52:
		settings.enabled = reinterpret_cast<bool &>(value);
		UpdateSoundSys_004F2140();
		return true;
	case 0x8a550c50:
		settings.quality = value;
		UpdateSoundSys_004F2140();
		UpdateExclusionList_004F2140(0);
		UpdateExclusionList_004F2140(1);
		return true;
	case 0x8a550c56:
	{
		CheckButton_004F2140(window, 0x8a550c57, 0);
		cRZAutoRefCount<cSoundPlayer_004F2140> player_004F2140(gSoundPlayer_004F2140);
		if (player_004F2140)
			player_004F2140->Play(1, 0x8a5c324a, 0, 0, 0);
		int row;
		int playlist;
		if (GetSelectedRow_004F2140(&row) && GetSongAtRow_004F2140(&row, &playlist) && IsButtonChecked_004F2140(window, FirstSongButton_004F2140(playlist) + row))
			CheckButton_004F2140(window, 0x8a550c57, 1);
		return true;
	}
	case 0x8a550c57:
	{
		if (!mPreviewing)
		{
			mPreviewing = true;
			SendPlaylistMessage_004F2140(0xaa650861, 1, 0);
		}
		int row = 1;
		int playlist;
		if (!GetSelectedRow_004F2140(&row) || !GetSongAtRow_004F2140(&row, &playlist))
			break;
		cPlaylistInfo_004F2140 *info = GetPlaylistInfo_004F2140(playlist);
		cRZString title_004F2140(cSLString_004F2140(0x8a635d24, info->songs[row].titleID, true));
		cRZString *path = new cRZString(info->directory + title_004F2140);
		path->AddRef();
		cIGZMessage2 *message = new cIGZMessage2();
		message->AddRef();
		message->SetType(0xaa611b6e);
		message->SetVoid1(path);
		gMessageServer_004F2140->MessagePost(message, 0);
		message->Release();
		return true;
	}
	case 0x8a550c58:
		if (!mPreviewing)
		{
			mPreviewing = true;
			SendPlaylistMessage_004F2140(0xaa650861, 1, 0);
		}
		SendPlaylistMessage_004F2140(0x2a611b51, 0, 0);
		return true;
	case 0x8a550c5a:
		settings.playListedSongs = reinterpret_cast<bool &>(value);
		return true;
	case 0xea5509e3:
	{
		UpdatePreferences_004F2140(&mSavedSettings);
		cIGZMessageServer2 *server = gMessageServer_004F2140;   // loaded before the message is allocated
		cRZAutoRefCount<cIGZMessage2> message(new cIGZMessage2());
		message->SetType(0x231bbf91);
		server->MessagePost(message, 0);
		EndDialog_004F2140();
		return true;
	}
	default:
		if (controlID >= FirstSongButton_004F2140(0) && controlID <= FirstSongButton_004F2140(0) + 0x1e)
		{
			uint32_t song = controlID - FirstSongButton_004F2140(0);
			SetSongFlag_004F2140(0, song, reinterpret_cast<bool &>(value));
			return true;
		}
		if (controlID >= FirstSongButton_004F2140(1) && controlID <= FirstSongButton_004F2140(1) + 0x1e)
		{
			uint32_t song = controlID - FirstSongButton_004F2140(1);
			SetSongFlag_004F2140(1, song, reinterpret_cast<bool &>(value));
			return true;
		}
		break;
	case 0xea5509e4:
	{
		cRZAutoRefCount<cISC4App> app(gApp_004F2140);
		if (app)
		{
			app->SavePreferences();
			app = 0;
		}
		UpdateExclusionList_004F2140(0);
		UpdateExclusionList_004F2140(1);
		cRadioPtr_004F2140 radio;
		if (radio)
		{
			cRZString song;
			if (radio->GetCurrentSong(song) && !IsSongEnabled_004F2140(&song))
				SendPlaylistMessage_004F2140(0x2a611b51, 0, 0);
		}
		cIGZMessageServer2 *server = gMessageServer_004F2140;   // loaded before the message is allocated
		cRZAutoRefCount<cIGZMessage2> message(new cIGZMessage2());
		message->SetType(0x231bbf91);
		server->MessagePost(message, 0);
		EndDialog_004F2140();
		break;
	}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
