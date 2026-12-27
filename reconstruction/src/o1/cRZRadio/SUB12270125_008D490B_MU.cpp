// flags: o1
// cRZRadio_008D490B::SetStation(name): plays the radio station with the given four letter call sign.
// Class and method names as in the integrated file RZRadio122.cpp.
#include <vector>
#include "gzcom.h"
// cRZString: the framework's cIGZString implementation over an STLport string.
// Layout (from the inline constructors in game code): cIGZString vptr
// (vtable 0x00A80810), the string at +4, the reference count at +0x10.
#include <string.h>
#include <string>
#include "cIGZString.h"

class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1)
		: std::string(src, position, count), refCount(0) {}   // inline (ix1, 26 Nov): out-of-line COMDAT copy at 0x408BE0
	// (inline, with an inline operator=: the original's temporaries built
	// from const char * drop the destructor's vptr store, which only an
	// inline body lets cl do; the game-code copies at 0x408480 and
	// 0x4D7ED0 are out-of-line copies of these)
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);   // 0x00408B90
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	virtual ~cRZString() {}

	void MakeLower();

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};

typedef unsigned int u32_008D490B;
class cIGZRadio_008D490B;
class cRadioSound_008D490B;
class cLangMgr_008D490B;
class cMsgServer_008D490B;
class cGZMessage;
class cIGZService0054B7D5_008D490B;

class cIGZRadioStation_008D490B : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool OnIdle_008D490B() = 0;
	virtual bool SetRadio_008D490B(cIGZRadio_008D490B *radio) = 0;
	virtual bool SetStation() = 0;
	virtual void UnsetStation_008D490B() = 0;
	virtual void GetStationCallSign(char *out) = 0;
	virtual void GetStationDescription_008D490B(cIGZString *out) = 0;
	virtual bool IsOnTheAir_008D490B() = 0;
	virtual void SetPlaylistMode_008D490B(u32_008D490B mode) = 0;
	virtual void SetShuffleStrategy_008D490B(u32_008D490B strategy) = 0;
};

class cIGZSystemService : public cIGZUnknown
{
public:
	virtual uint32_t GetServiceID_008D490B() = 0;
	virtual void SetServiceID_008D490B(uint32_t id) = 0;
	virtual int32_t GetServicePriority_008D490B() = 0;
	virtual bool IsServiceRunning_008D490B() = 0;
	virtual void SetServiceRunning_008D490B(bool running) = 0;
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool OnTick_008D490B(int32_t totalTickFrames) = 0;
	virtual bool OnIdle_008D490B(int32_t totalIdleFrames) = 0;
	virtual int32_t GetServiceTickPriority_008D490B() = 0;
};

class cRZUnknown : public cIGZUnknown
{
public:
	cRZUnknown();             // 0x0090DA1E
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual ~cRZUnknown();    // 0x0090D990
	virtual uint32_t RemoveRef();
	virtual uint32_t RefCount() const;
protected:
	uint32_t refCount;
};

class cRZSystemService_008D490B : public cIGZSystemService, public cRZUnknown
{
public:
	cRZSystemService_008D490B(uint32_t id, int32_t priority);
	virtual ~cRZSystemService_008D490B();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual uint32_t GetServiceID_008D490B();
	virtual void SetServiceID_008D490B(uint32_t id);
	virtual int32_t GetServicePriority_008D490B();
	virtual bool IsServiceRunning_008D490B();
	virtual void SetServiceRunning_008D490B(bool running);
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick_008D490B(int32_t totalTickFrames);
	virtual bool OnIdle_008D490B(int32_t totalIdleFrames);
	virtual int32_t GetServiceTickPriority_008D490B();

protected:
	uint32_t serviceId;        // +0x0C
	int32_t servicePriority;   // +0x10
	int32_t tickPriority;      // +0x14
	bool running;              // +0x18
};

class cIGZRadio_008D490B : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool OnIdle_008D490B() = 0;
	virtual cRadioSound_008D490B *GetRadioSound_008D490B() = 0;
	virtual bool PlaySong_008D490B(const cIGZString &song) = 0;
	virtual void PlayNextSong_008D490B(bool toggle) = 0;
	virtual bool GetCurrentStation_008D490B(u32_008D490B &id) = 0;
	virtual bool GetCurrentStation_008D490B(char *name) = 0;
	virtual cIGZRadioStation_008D490B *GetStation_008D490B(u32_008D490B id) = 0;
	virtual bool SetStation(u32_008D490B id) = 0;
	virtual cIGZRadioStation_008D490B *GetStation_008D490B(const char *name) = 0;
	virtual bool SetStation(const char *name, void *fade) = 0;
	virtual int32_t GetVolume_008D490B() = 0;
	virtual bool SetVolume_008D490B(u32_008D490B volume) = 0;
	virtual int32_t GetStationCount_008D490B() = 0;
	virtual bool IsStationAvailable_008D490B(const char *name) = 0;
	virtual bool AddStation_008D490B(cIGZRadioStation_008D490B *station) = 0;
	virtual bool RemoveStation_008D490B(cIGZRadioStation_008D490B *station, bool release) = 0;
	virtual bool RemoveStation_008D490B(const char *name, bool release) = 0;
	virtual bool RemoveAllStations_008D490B(bool release) = 0;
	virtual bool TurnOn_008D490B(bool toggle) = 0;
	virtual bool IsOn_008D490B() = 0;
	virtual void Mute_008D490B(bool toggle) = 0;
	virtual bool GetOption_008D490B(u32_008D490B option) = 0;
	virtual void SetOption_008D490B(bool value, u32_008D490B option) = 0;
	virtual bool GetRadioDirectory_008D490B(cIGZString &path) = 0;
	virtual cIGZString &SetRadioDirectory_008D490B(const cIGZString &path) = 0;
	virtual void SetOnDemandState_008D490B(bool state) = 0;
	virtual void StopPlayback_008D490B() = 0;
	virtual bool GetCurrentSong_008D490B(cRZString *song) = 0;
	virtual void SetCurrentSong_008D490B(const cRZString &song) = 0;
	virtual bool IsPlaying_008D490B() = 0;
	virtual void ReadSettings_008D490B(void *settings) = 0;
	virtual void WriteSettings_008D490B(void *settings) = 0;
};

class cIGZMessageTarget_008D490B : public cIGZUnknown
{
public:
	virtual bool DoMessage(cGZMessage &message) = 0;
};

struct sFadeOptions_008D490B
{
	u32_008D490B a, b;
};

class cRZRadio_008D490B : public cRZSystemService_008D490B, public cIGZRadio_008D490B, public cIGZMessageTarget_008D490B
{
public:
	cRZRadio_008D490B();
	virtual ~cRZRadio_008D490B();

	// cIGZUnknown (all three bases)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	// cIGZSystemService / cIGZRadio_008D490B (shared)
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick_008D490B(int32_t totalTickFrames);

	// new virtuals (primary vtable, slots 13-19)
	virtual void vfn_0x34_008D490B(cIGZService0054B7D5_008D490B *v);
	virtual void SetSoundSystem_008D490B(cMsgServer_008D490B *server) { messages = server; }
	virtual bool IsFading_008D490B();
	virtual bool SetupDiskStations_008D490B();
	virtual bool DoesAtLeastOneSoundEntryExistForTheGivenDirectory_008D490B(const cRZString &dir);
	virtual bool GetLanguageDirectoryName_008D490B(u32_008D490B lang, cRZString *out);
	virtual void FinalRelease_008D490B();

	// cIGZRadio_008D490B
	virtual bool OnIdle_008D490B();
	virtual cRadioSound_008D490B *GetRadioSound_008D490B() { return sound; }
	virtual bool PlaySong_008D490B(const cIGZString &song);
	virtual void PlayNextSong_008D490B(bool toggle);
	virtual bool GetCurrentStation_008D490B(u32_008D490B &id);
	virtual bool GetCurrentStation_008D490B(char *name);
	virtual cIGZRadioStation_008D490B *GetStation_008D490B(u32_008D490B id);
	virtual bool SetStation(u32_008D490B id);
	virtual cIGZRadioStation_008D490B *GetStation_008D490B(const char *name);
	virtual bool SetStation(const char *name, void *fade);
	virtual int32_t GetVolume_008D490B() { return volume; }
	virtual bool SetVolume_008D490B(u32_008D490B volume);
	virtual int32_t GetStationCount_008D490B();
	virtual bool IsStationAvailable_008D490B(const char *name);
	virtual bool AddStation_008D490B(cIGZRadioStation_008D490B *station);
	virtual bool RemoveStation_008D490B(cIGZRadioStation_008D490B *station, bool release);
	virtual bool RemoveStation_008D490B(const char *name, bool release);
	virtual bool RemoveAllStations_008D490B(bool release);
	virtual bool TurnOn_008D490B(bool toggle);
	virtual bool IsOn_008D490B();
	virtual void Mute_008D490B(bool toggle);
	virtual bool GetOption_008D490B(u32_008D490B option);
	virtual void SetOption_008D490B(bool value, u32_008D490B option);
	virtual bool GetRadioDirectory_008D490B(cIGZString &path);
	virtual cIGZString &SetRadioDirectory_008D490B(const cIGZString &path);
	virtual void SetOnDemandState_008D490B(bool state) { b70 = state; }
	virtual void StopPlayback_008D490B();
	virtual bool GetCurrentSong_008D490B(cRZString *song);
	virtual void SetCurrentSong_008D490B(const cRZString &song);
	virtual bool IsPlaying_008D490B();
	virtual void ReadSettings_008D490B(void *settings);
	virtual void WriteSettings_008D490B(void *settings);

	// cIGZMessageTarget_008D490B
	virtual bool DoMessage(cGZMessage &message);

	void NotifyStop_008D490B();                 // 0x008D2C20
	void NotifyPlayNext_008D490B(bool toggle);  // 0x008D2C39
	void NotifyVolume_008D490B(u32_008D490B volume);     // 0x008D2C5F
	void NotifyChanged_008D490B();              // 0x008D2C7D
	void NotifyStation_008D490B(u32_008D490B a, u32_008D490B b);  // 0x008D2BFF
	void ApplyVolume_008D490B(const cRZString *song);   // 0x008D3132
	void PostSong_008D490B(const cRZString &song);       // 0x008D3BF8

protected:
	bool initialized;                  // +0x24
	u32_008D490B refs;                          // +0x28
	u32_008D490B f2c;                           // +0x2C
	std::vector<cIGZRadioStation_008D490B *> stations;   // +0x30
	u32_008D490B volume;                        // +0x3C
	u32_008D490B muteCount;                     // +0x40
	bool on;                           // +0x44
	u32_008D490B current;                       // +0x48
	bool opt0, opt1, opt2;             // +0x4C..+0x4E
	cRZString directory;               // +0x50
	cLangMgr_008D490B *languageManager;        // +0x64
	cMsgServer_008D490B *messages;              // +0x68
	cRadioSound_008D490B *sound;                // +0x6C
	bool b70, b71;                     // +0x70, +0x71
	cRZString f74;                     // +0x74
	bool playing;                      // +0x88
	bool b89;                          // +0x89
	u32_008D490B savedVolume;                   // +0x8C
};

#pragma code_seg(".text$008D490B")
bool cRZRadio_008D490B::SetStation(const char *name, void *fade)
{
	cRZString wanted;
	cRZString callSign;
	if (fade)
	{
		sFadeOptions_008D490B *options = static_cast<sFadeOptions_008D490B *>(fade);
		b89 = true;
		NotifyStation_008D490B(options->a, options->b);
	}
	if (stations.empty())
		SetupDiskStations_008D490B();
	wanted.assign(name, 4);
	callSign.assign("????", 4);
	int count = stations.size();
	for (int i = 0; i < count; i++)
	{
		stations[i]->GetStationCallSign(const_cast<char *>(callSign.c_str()));
		if (wanted == callSign)
			return SetStation((u32_008D490B)i);
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
