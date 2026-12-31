// flags: o1
// cRZRadio_008D319B (service id 0x1D07B39F, ctor 0x008D35AB, size 0x90): the radio service.
// Bases: cRZSystemService_008D319B (+0, cRZUnknown at +4), cIGZRadio_008D319B (+0x1C, vtable 0x00ACC310),
// cIGZMessageTarget (+0x20, vtable 0x00ACC2FC). Methods that override cIGZRadio_008D319B
// virtuals only are compiled with the secondary this. Names from the Mac build / gzcom.
#include <string>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include "cRZString.h"
#include "cIGZMessageTarget.h"
#include "cIGZSystemService.h"

struct sStr78_008D319B;

struct sStr78_008D319B   // a string temporary whose destructor is the plain one
{
	uint32_t vp;
	std::string s;
	uint32_t rc;
	sStr78_008D319B(const std::string &src);   // 0x00408B90
};

typedef unsigned char u8_008D319B;
typedef unsigned int u32_008D319B;

template <int N> struct Idx_008D319B {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_008D319B<N>) = 0; };
template <> struct Fill<0> { };

// a radio station (cRZDiskRadioStation): slots 0-2 cIGZUnknown, then
class cIGZRadio_008D319B;
class cIGZRadioStation_008D319B : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool OnIdle_008D319B() = 0;
	virtual bool SetRadio_008D319B(cIGZRadio_008D319B *radio) = 0;
	virtual bool SetStation_008D319B() = 0;
	virtual void UnsetStation_008D319B() = 0;
	virtual void GetStationCallSign_008D319B(char *out) = 0;
	virtual void GetStationDescription_008D319B(cIGZString *out) = 0;
	virtual bool IsOnTheAir_008D319B() = 0;
	virtual void SetPlaylistMode_008D319B(u32_008D319B mode) = 0;
	virtual void SetShuffleStrategy_008D319B(u32_008D319B strategy) = 0;
};

// the radio sound object (+0x6C) and the interface 0x09D002D2 of it
template <class B, int N> struct IdxB_008D319B {};
template <class B, int N> struct FillOn_008D319B : FillOn_008D319B<B, N - 1> { virtual void f(IdxB_008D319B<B, N>) = 0; };
template <class B> struct FillOn_008D319B<B, 0> : B { };
class cSnd0_008D319B : public cIGZUnknown
{
public:
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual void S5_008D319B() = 0;
	virtual void Play_008D319B(u32_008D319B volume, u32_008D319B b, u32_008D319B c) = 0;
	virtual bool IsReady() = 0;
	virtual void Stop() = 0;
};
class cSnd1_008D319B : public FillOn_008D319B<cSnd0_008D319B, 11>
{
public:
	virtual u32_008D319B Get20() = 0;
	virtual void SetVolume(u32_008D319B volume) = 0;
	virtual void Set22(u32_008D319B a, u32_008D319B b, u32_008D319B c) = 0;
	virtual bool Get23() = 0;
};
class cRadioSound_008D319B : public FillOn_008D319B<cSnd1_008D319B, 12>
{
public:
	virtual void SetSong_008D319B(const cRZString *song, int flag) = 0;
};

// the message server (+0x68): slot 7 posts, slot 16 removes a target
class cMsgServer_008D319B : public cIGZUnknown
{
public:
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual bool PostData_008D319B(u32_008D319B id, void *data, u32_008D319B a, u32_008D319B b, u32_008D319B c, u32_008D319B d) = 0;
	virtual void S6_008D319B() = 0;
	virtual bool Post_008D319B(u32_008D319B id, u32_008D319B a, u32_008D319B b, u32_008D319B c, u32_008D319B d) = 0;
	virtual void S8() = 0;
	virtual void S9_008D319B() = 0;
	virtual void S10_008D319B() = 0;
	virtual void S11_008D319B() = 0;
	virtual void S12() = 0;
	virtual void S13_008D319B() = 0;
	virtual void S14_008D319B() = 0;
	virtual bool Add(void *target) = 0;
	virtual bool Remove(void *target) = 0;
};

// the framework (0x008793EC): slots 9-12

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

class cRZSystemService_008D319B : public cIGZSystemService, public cRZUnknown
{
public:
	cRZSystemService_008D319B(uint32_t id, int32_t priority);
	virtual ~cRZSystemService_008D319B();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual uint32_t GetServiceID();
	virtual void SetServiceID(uint32_t dwServiceId);
	virtual int32_t GetServicePriority();
	virtual bool IsServiceRunning();
	virtual void SetServiceRunning(bool bRunning);
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick(uint32_t unknown1);
	virtual bool OnIdle(uint32_t unknown1);
	virtual int32_t GetServiceTickPriority();

protected:
	uint32_t serviceId;        // +0x0C
	int32_t servicePriority;   // +0x10
	int32_t tickPriority;      // +0x14
	bool running;              // +0x18
};

class cIGZRadio_008D319B : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool OnIdle_008D319B() = 0;
	virtual cRadioSound_008D319B *GetRadioSound_008D319B() = 0;
	virtual bool PlaySong_008D319B(const cIGZString &song) = 0;
	virtual void PlayNextSong_008D319B(bool toggle) = 0;
	virtual bool GetCurrentStation_008D319B(u32_008D319B &id) = 0;
	virtual bool GetCurrentStation_008D319B(char *name) = 0;
	virtual cIGZRadioStation_008D319B *GetStation_008D319B(u32_008D319B id) = 0;
	virtual bool SetStation_008D319B(u32_008D319B id) = 0;
	virtual cIGZRadioStation_008D319B *GetStation_008D319B(const char *name) = 0;
	virtual bool SetStation_008D319B(const char *name, void *fade) = 0;
	virtual int32_t GetVolume_008D319B() = 0;
	virtual bool SetVolume(u32_008D319B volume) = 0;
	virtual int32_t GetStationCount_008D319B() = 0;
	virtual bool IsStationAvailable_008D319B(const char *name) = 0;
	virtual bool AddStation_008D319B(cIGZRadioStation_008D319B *station) = 0;
	virtual bool RemoveStation_008D319B(cIGZRadioStation_008D319B *station, bool release) = 0;
	virtual bool RemoveStation_008D319B(const char *name, bool release) = 0;
	virtual bool RemoveAllStations_008D319B(bool release) = 0;
	virtual bool TurnOn_008D319B(bool toggle) = 0;
	virtual bool IsOn_008D319B() = 0;
	virtual void Mute_008D319B(bool toggle) = 0;
	virtual bool GetOption_008D319B(u32_008D319B option) = 0;
	virtual void SetOption_008D319B(bool value, u32_008D319B option) = 0;
	virtual bool GetRadioDirectory_008D319B(cIGZString &path) = 0;
	virtual cIGZString &SetRadioDirectory_008D319B(const cIGZString &path) = 0;
	virtual void SetOnDemandState_008D319B(bool state) = 0;
	virtual void StopPlayback_008D319B() = 0;
	virtual bool GetCurrentSong_008D319B(cRZString *song) = 0;
	virtual void SetCurrentSong_008D319B(const cRZString &song) = 0;
	virtual bool IsPlaying_008D319B() = 0;
	virtual void ReadSettings_008D319B(void *settings) = 0;
	virtual void WriteSettings_008D319B(void *settings) = 0;
};

// the language manager (+0x64): slot 15
class cLangMgr_008D319B : public Fill<15>
{
public:
	virtual bool GetLanguageDirectoryName_008D319B(cRZString *out, u32_008D319B lang) = 0;
};

// message data (slots 9, 14, 28, 29 used) and the message itself
class cMD0_008D319B : public cIGZUnknown
{
public:
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual void S5_008D319B() = 0;
	virtual void S6_008D319B() = 0;
	virtual void S7_008D319B() = 0;
	virtual void S8() = 0;
	virtual u32_008D319B Get9() = 0;
};
class cMD1_008D319B : public FillOn_008D319B<cMD0_008D319B, 4>
{
public:
	virtual u32_008D319B Get14(u32_008D319B a) = 0;
};
class cMD2_008D319B : public FillOn_008D319B<cMD1_008D319B, 13>
{
public:
	virtual bool Is28() = 0;
};
class cMsgData_008D319B : public cMD2_008D319B
{
public:
	virtual void Get29(u32_008D319B iid, void **out) = 0;
	struct BusyState_008D319B { bool active; operator bool() const { return active; } };
    BusyState_008D319B IsBusy() { BusyState_008D319B state = { Get9() != 0 }; return state; }
};
class cGZMessage : public cIGZUnknown
{
public:
	virtual void S3() = 0;
	virtual u32_008D319B GetType() = 0;
	virtual void S5_008D319B() = 0;
	virtual cMsgData_008D319B *GetData() = 0;
};
// a station seen through slot 23 (start playing a selection of a kind)
class cStationX_008D319B : public FillOn_008D319B<cIGZRadioStation_008D319B, 9>
{
public:
	virtual void PlayKind(u32_008D319B kind) = 0;
};

class cIGZService0054B7D5_008D319B;

class cRZRadio_008D319B : public cRZSystemService_008D319B, public cIGZRadio_008D319B, public cIGZMessageTarget
{
public:
	cRZRadio_008D319B();
	virtual ~cRZRadio_008D319B();

	// cIGZUnknown (all three bases)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	// cIGZSystemService / cIGZRadio_008D319B (shared)
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick_008D319B(int32_t totalTickFrames);

	// new virtuals (primary vtable, slots 13-19)
	virtual void SetField64_008D319B(cIGZService0054B7D5_008D319B *v);
	virtual void SetSoundSystem_008D319B(cMsgServer_008D319B *server) { messages = server; }
	virtual bool IsFading_008D319B();
	virtual bool SetupDiskStations_008D319B();
	virtual bool DoesAtLeastOneSoundEntryExistForTheGivenDirectory_008D319B(const cRZString &dir);
	virtual bool GetLanguageDirectoryName_008D319B(u32_008D319B lang, cRZString *out);
	virtual void FinalRelease_008D319B();

	// cIGZRadio_008D319B
	virtual bool OnIdle_008D319B();
	virtual cRadioSound_008D319B *GetRadioSound_008D319B() { return sound; }
	virtual bool PlaySong_008D319B(const cIGZString &song);
	virtual void PlayNextSong_008D319B(bool toggle);
	virtual bool GetCurrentStation_008D319B(u32_008D319B &id);
	virtual bool GetCurrentStation_008D319B(char *name);
	virtual cIGZRadioStation_008D319B *GetStation_008D319B(u32_008D319B id);
	virtual bool SetStation_008D319B(u32_008D319B id);
	virtual cIGZRadioStation_008D319B *GetStation_008D319B(const char *name);
	virtual bool SetStation_008D319B(const char *name, void *fade);
	virtual int32_t GetVolume_008D319B() { return volume; }
	virtual bool SetVolume(u32_008D319B volume);
	virtual int32_t GetStationCount_008D319B();
	virtual bool IsStationAvailable_008D319B(const char *name);
	virtual bool AddStation_008D319B(cIGZRadioStation_008D319B *station);
	virtual bool RemoveStation_008D319B(cIGZRadioStation_008D319B *station, bool release);
	virtual bool RemoveStation_008D319B(const char *name, bool release);
	virtual bool RemoveAllStations_008D319B(bool release);
	virtual bool TurnOn_008D319B(bool toggle);
	virtual bool IsOn_008D319B();
	virtual void Mute_008D319B(bool toggle);
	virtual bool GetOption_008D319B(u32_008D319B option);
	virtual void SetOption_008D319B(bool value, u32_008D319B option);
	virtual bool GetRadioDirectory_008D319B(cIGZString &path);
	virtual cIGZString &SetRadioDirectory_008D319B(const cIGZString &path);
	virtual void SetOnDemandState_008D319B(bool state) { b70 = state; }
	virtual void StopPlayback_008D319B();
	virtual bool GetCurrentSong_008D319B(cRZString *song);
	virtual void SetCurrentSong_008D319B(const cRZString &song);
	virtual bool IsPlaying_008D319B();
	virtual void ReadSettings_008D319B(void *settings);
	virtual void WriteSettings_008D319B(void *settings);

	// cIGZMessageTarget
	virtual bool DoMessage(cGZMessage &message);

	void NotifyStop_008D319B();                 // 0x008D2C20
	void NotifyPlayNext_008D319B(bool toggle);  // 0x008D2C39
	void NotifyVolume_008D319B(u32_008D319B volume);     // 0x008D2C5F
	void NotifyChanged_008D319B();              // 0x008D2C7D
	void NotifyStation_008D319B(u32_008D319B a, u32_008D319B b);  // 0x008D2BFF
	void ApplyVolume_008D319B(const cRZString *song);   // 0x008D3132
	void PostSong_008D319B(const cRZString &song);       // 0x008D3BF8

protected:
	bool initialized;                  // +0x24
	u32_008D319B refs;                          // +0x28
	u32_008D319B f2c;                           // +0x2C
	std::vector<cIGZRadioStation_008D319B *> stations;   // +0x30
	u32_008D319B volume;                        // +0x3C
	u32_008D319B muteCount;                     // +0x40
	bool on;                           // +0x44
	u32_008D319B current;                       // +0x48
	bool opt0, opt1, opt2;             // +0x4C..+0x4E
	cRZString directory;               // +0x50
	cLangMgr_008D319B *languageManager;        // +0x64
	cMsgServer_008D319B *messages;              // +0x68
	cRadioSound_008D319B *sound;                // +0x6C
	bool b70, b71;                     // +0x70, +0x71
	cRZString f74;                     // +0x74
	bool playing;                      // +0x88
	bool b89;                          // +0x89
	u32_008D319B savedVolume;                   // +0x8C
};

#pragma code_seg(".text$008D319B")
bool cRZRadio_008D319B::DoMessage(cGZMessage &message)
{
	bool handled = false;
	cMsgData_008D319B *data = message.GetData();
	switch (message.GetType())
	{
	case 0xab186e5:
		sound->Stop();
		handled = true;
		break;
	case 0xab1a61e:
		{
			u32_008D319B v = data->Get9();
			volume = v;
			if (sound && !b89)
				sound->SetVolume(v);
			handled = true;
		}
		break;
	case 0x4ab186e9:
		if (sound && sound->IsReady())
		{
			u32_008D319B x = sound->Get20();
			sound->Set22(x, data->Get9(), data->Get14(1));
			b71 = true;
		}
		handled = true;
		break;
	case 0x6ab1a480:
		if (sound && (data->IsBusy() || !sound->IsReady()))
		{
			sound->Stop();
			if (!stations.empty())
			{
				cIGZRadioStation_008D319B *st = stations[current];
				*((u8_008D319B *)st + 0x24) = 0;
				((cStationX_008D319B *)st)->PlayKind(0);
			}
			handled = true;
		}
		break;
	case 0xeab186df:
		if (data->Is28())
		{
			sound->Stop();
			cRZString *s = 0;
			data->Get29(0x89b7dc8, (void **)&s);
			ApplyVolume_008D319B(s);
			if (s)
				s->Release();
		}
		handled = true;
		break;
	case 0xeab1a483:
		if (sound)
		{
			playing = sound->IsReady();
			b89 = sound->Get23();
		}
		handled = true;
		break;
	}
	return handled;
}

#pragma code_seg()
// submitted: noratheexplora; model GPT-6
