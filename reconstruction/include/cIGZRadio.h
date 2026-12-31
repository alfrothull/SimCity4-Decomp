#ifndef SC4_CIGZRADIO_H
#define SC4_CIGZRADIO_H
// cIGZRadio: 37 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 25, 26, 36 is not the one of gzcom-dll: the program returns something else, or nothing.
// Open: the function in slot 30 may return nothing; the result here is the one of gzcom-dll.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZRadioStation;
class cIGZString;

class cIGZRadio : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool OnIdle() = 0;
	virtual int32_t GetRadioSound() = 0;
	virtual bool PlaySong(const cIGZString &sSongName) = 0;
	virtual bool PlayNextSong(bool bUnknown) = 0;
	virtual bool GetCurrentStation(uint32_t &dwStationID) = 0;   // slot 10
	virtual bool GetCurrentStation(char *pszStationName) = 0;   // slot 9
	virtual cIGZRadioStation *GetStation(uint32_t dwStationID) = 0;   // slot 12
	virtual bool SetStation(uint32_t dwStationID) = 0;   // slot 14
	virtual cIGZRadioStation *GetStation(const char *pszStationName) = 0;   // slot 11
	virtual bool SetStation(const char *pszStationName, void **pFadeOptions) = 0;   // slot 13
	virtual int32_t GetVolume() = 0;
	virtual bool SetVolume(int32_t nVolume) = 0;
	virtual int32_t GetStationCount() = 0;
	virtual bool IsStationAvailable(const char *pszStationName) = 0;
	virtual bool AddStation(cIGZRadioStation *pStation) = 0;
	virtual bool RemoveStation(cIGZRadioStation *pStation, bool bRelease) = 0;   // slot 21
	virtual bool RemoveStation(const char *pszStationName, bool bRelease) = 0;   // slot 20
	virtual bool RemoveAllStations(bool bRelease) = 0;
	virtual bool TurnOn(bool bToggle) = 0;
	virtual bool IsOn() = 0;
	virtual void Mute(bool bToggle) = 0;
	virtual bool GetOption(int32_t nRadioOption) = 0;
	virtual void SetOption(bool bSet, int32_t nRadioOption) = 0;   // 0x008D2B74 pops 8 bytes
	virtual bool GetRadioDirectory(cIGZString &sPath) = 0;
	virtual bool SetRadioDirectory(const cIGZString &sPath) = 0;
	virtual bool SetOnDemandState(bool bState) = 0;   // slot 30
	virtual bool StopPlayback() = 0;
	virtual bool GetCurrentSong(cIGZString &sSongName) = 0;
	virtual bool SetCurrentSong(const cIGZString &sSongName) = 0;
	virtual bool IsPlaying() = 0;
	virtual bool ReadSettings(void *pRadioSettings) = 0;
	virtual void WriteSettings(void *pRadioSettings) = 0;
};

#endif
