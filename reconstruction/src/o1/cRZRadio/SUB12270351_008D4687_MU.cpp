// flags: o1
// cRZRadio_008D4687::Init with the declarations of its class.
// cRZRadio_008D4687 (service id 0x1D07B39F, ctor 0x008D35AB, size 0x90): the radio service.
// Bases: cRZSystemService_008D4687 (+0, cRZUnknown at +4), cIGZRadio_008D4687 (+0x1C, vtable 0x00ACC310),
// cIGZMessageTarget (+0x20, vtable 0x00ACC2FC). Methods that override cIGZRadio_008D4687
// virtuals only are compiled with the secondary this. Names from the Mac build / gzcom.
#include <string>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include "cRZString.h"
#include "cGZMessage.h"
#include "cRZUnknown.h"
#include "models/RZSysServPtr.h"
#include "cIGZCOM.h"
#include "cIGZMessageTarget.h"
#include "cIGZRadioStation.h"

typedef unsigned int u32_008D4687;

template <int N> struct Idx_008D4687 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_008D4687<N>) = 0; };
template <> struct Fill<0> { };

// a radio station (cRZDiskRadioStation): slots 0-2 cIGZUnknown, then
class cIGZRadio_008D4687;

// the radio sound object (+0x6C) and the interface 0x09D002D2 of it
template <class B, int N> struct IdxB_008D4687 {};
template <class B, int N> struct FillOn_008D4687 : FillOn_008D4687<B, N - 1> { virtual void f(IdxB_008D4687<B, N>) = 0; };
template <class B> struct FillOn_008D4687<B, 0> : B { };
class cSnd0_008D4687 : public cIGZUnknown
{
public:
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual void S5_008D4687() = 0;
	virtual void Play_008D4687(u32_008D4687 volume, u32_008D4687 b, u32_008D4687 c) = 0;
	virtual bool IsReady_008D4687() = 0;
	virtual void Stop_008D4687() = 0;
};
class cSnd1_008D4687 : public FillOn_008D4687<cSnd0_008D4687, 11>
{
public:
	virtual u32_008D4687 Get20_008D4687() = 0;
	virtual void SetVolume_008D4687(u32_008D4687 volume) = 0;
	virtual void Set22_008D4687(u32_008D4687 a, u32_008D4687 b, u32_008D4687 c) = 0;
	virtual bool Get23_008D4687() = 0;
};
class cRadioSound_008D4687 : public FillOn_008D4687<cSnd1_008D4687, 12>
{
public:
	virtual void SetSong_008D4687(const cRZString *song, int flag) = 0;
};

// the message server (+0x68): slot 7 posts, slot 16 removes a target
class cMsgServer_008D4687 : public cIGZUnknown
{
public:
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual bool PostData_008D4687(u32_008D4687 id, void *data, u32_008D4687 a, u32_008D4687 b, u32_008D4687 c, u32_008D4687 d) = 0;
	virtual void S6_008D4687() = 0;
	virtual bool Post_008D4687(u32_008D4687 id, u32_008D4687 a, u32_008D4687 b, u32_008D4687 c, u32_008D4687 d) = 0;
	virtual void S8() = 0;
	virtual void S9_008D4687() = 0;
	virtual void S10_008D4687() = 0;
	virtual void S11_008D4687() = 0;
	virtual void S12() = 0;
	virtual void S13_008D4687() = 0;
	virtual void S14_008D4687() = 0;
	virtual bool Add(void *target) = 0;
	virtual bool Remove(void *target) = 0;
};

// the framework (0x008793EC): slots 9-12
class cIGZSystemService;
class cIGZFramework2_008D4687
{
public:
	virtual void s00_008D4687() {}
	virtual void s01_008D4687() {}
	virtual void s02_008D4687() {}
	virtual void s03_008D4687() {}
	virtual void s04_008D4687() {}
	virtual void s05_008D4687() {}
	virtual void s06_008D4687() {}
	virtual void s07_008D4687() {}
	virtual void s08_008D4687() {}
	virtual void AddToTick(cIGZSystemService *service) {}
	virtual void RemoveFromTick_008D4687(cIGZSystemService *service) {}
	virtual void AddToOnIdle(cIGZSystemService *service) {}
	virtual void RemoveFromOnIdle_008D4687(cIGZSystemService *service) {}
};
cIGZFramework2_008D4687 *RZGetFramework();  // 0x008793EC

class cIGZSystemService : public cIGZUnknown
{
public:
	virtual uint32_t GetServiceID_008D4687() = 0;
	virtual void SetServiceID_008D4687(uint32_t id) = 0;
	virtual int32_t GetServicePriority_008D4687() = 0;
	virtual bool IsServiceRunning_008D4687() = 0;
	virtual void SetServiceRunning_008D4687(bool running) = 0;
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool OnTick_008D4687(int32_t totalTickFrames) = 0;
	virtual bool OnIdle_008D4687(int32_t totalIdleFrames) = 0;
	virtual int32_t GetServiceTickPriority_008D4687() = 0;
};

class cRZSystemService_008D4687 : public cIGZSystemService, public cRZUnknown
{
public:
	cRZSystemService_008D4687(uint32_t id, int32_t priority);
	virtual ~cRZSystemService_008D4687();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual uint32_t GetServiceID_008D4687();
	virtual void SetServiceID_008D4687(uint32_t id);
	virtual int32_t GetServicePriority_008D4687();
	virtual bool IsServiceRunning_008D4687();
	virtual void SetServiceRunning_008D4687(bool running);
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick_008D4687(int32_t totalTickFrames);
	virtual bool OnIdle_008D4687(int32_t totalIdleFrames);
	virtual int32_t GetServiceTickPriority_008D4687();

protected:
	uint32_t serviceId;        // +0x0C
	int32_t servicePriority;   // +0x10
	int32_t tickPriority;      // +0x14
	bool running;              // +0x18
};

class cIGZRadio_008D4687 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool OnIdle_008D4687() = 0;
	virtual cRadioSound_008D4687 *GetRadioSound_008D4687() = 0;
	virtual bool PlaySong_008D4687(const cIGZString &song) = 0;
	virtual void PlayNextSong_008D4687(bool toggle) = 0;
	virtual bool GetCurrentStation_008D4687(u32_008D4687 &id) = 0;
	virtual bool GetCurrentStation_008D4687(char *name) = 0;
	virtual cIGZRadioStation *GetStation_008D4687(u32_008D4687 id) = 0;
	virtual bool SetStation_008D4687(u32_008D4687 id) = 0;
	virtual cIGZRadioStation *GetStation_008D4687(const char *name) = 0;
	virtual bool SetStation_008D4687(const char *name, void *fade) = 0;
	virtual int32_t GetVolume_008D4687() = 0;
	virtual bool SetVolume_008D4687(u32_008D4687 volume) = 0;
	virtual int32_t GetStationCount_008D4687() = 0;
	virtual bool IsStationAvailable_008D4687(const char *name) = 0;
	virtual bool AddStation_008D4687(cIGZRadioStation *station) = 0;
	virtual bool RemoveStation_008D4687(cIGZRadioStation *station, bool release) = 0;
	virtual bool RemoveStation_008D4687(const char *name, bool release) = 0;
	virtual bool RemoveAllStations_008D4687(bool release) = 0;
	virtual bool TurnOn_008D4687(bool toggle) = 0;
	virtual bool IsOn_008D4687() = 0;
	virtual void Mute_008D4687(bool toggle) = 0;
	virtual bool GetOption_008D4687(u32_008D4687 option) = 0;
	virtual void SetOption_008D4687(bool value, u32_008D4687 option) = 0;
	virtual bool GetRadioDirectory_008D4687(cIGZString &path) = 0;
	virtual cIGZString &SetRadioDirectory_008D4687(const cIGZString &path) = 0;
	virtual void SetOnDemandState_008D4687(bool state) = 0;
	virtual void StopPlayback_008D4687() = 0;
	virtual bool GetCurrentSong_008D4687(cRZString *song) = 0;
	virtual void SetCurrentSong_008D4687(const cRZString &song) = 0;
	virtual bool IsPlaying_008D4687() = 0;
	virtual void ReadSettings_008D4687(void *settings) = 0;
	virtual void WriteSettings_008D4687(void *settings) = 0;
};

// the language manager (+0x64): slot 15
class cLangMgr_008D4687 : public Fill<15>
{
public:
	virtual bool GetLanguageDirectoryName_008D4687(cRZString *out, u32_008D4687 lang) = 0;
};

// message data (slots 9, 14, 28, 29 used) and the message itself

// smart pointers to services (game code instantiations, bound by address)
struct cSvcPtr91_008D4687
{
	cSvcPtr91_008D4687();    // 0x004302E0
	~cSvcPtr91_008D4687();   // 0x00430310
	cMsgServer_008D4687 *p;
};
class cIFinder_008D4687 : public cIGZUnknown
{
public:
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual void S5_008D4687() = 0;
	virtual void S6_008D4687() = 0;
	virtual void S7_008D4687() = 0;
	virtual void S8() = 0;
	virtual bool GetClassId(u32_008D4687 *out) = 0;
};
struct cFinderPtr_008D4687
{
	cFinderPtr_008D4687();    // 0x004EDFD0
	~cFinderPtr_008D4687();   // 0x004EDF00
	cIFinder_008D4687 *p;
};
cIGZCOM *GZCOM();class cIGZService0054B7D5_008D4687;
class cIServiceE0203660_008D4687 : public Fill<7>
{
public:
	virtual const char *GetPath() = 0;
};

class cRZRadio_008D4687 : public cRZSystemService_008D4687, public cIGZRadio_008D4687, public cIGZMessageTarget
{
public:
	cRZRadio_008D4687();
	virtual ~cRZRadio_008D4687();

	// cIGZUnknown (all three bases)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	// cIGZSystemService / cIGZRadio_008D4687 (shared)
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick_008D4687(int32_t totalTickFrames);

	// new virtuals (primary vtable, slots 13-19)
	virtual void vfn_0x34_008D4687(cIGZService0054B7D5_008D4687 *v);
	virtual void SetSoundSystem_008D4687(cMsgServer_008D4687 *server) { messages = server; }
	virtual bool IsFading_008D4687();
	virtual bool SetupDiskStations_008D4687();
	virtual bool DoesAtLeastOneSoundEntryExistForTheGivenDirectory_008D4687(const cRZString &dir);
	virtual bool GetLanguageDirectoryName_008D4687(u32_008D4687 lang, cRZString *out);
	virtual void FinalRelease_008D4687();

	// cIGZRadio_008D4687
	virtual bool OnIdle_008D4687();
	virtual cRadioSound_008D4687 *GetRadioSound_008D4687() { return sound; }
	virtual bool PlaySong_008D4687(const cIGZString &song);
	virtual void PlayNextSong_008D4687(bool toggle);
	virtual bool GetCurrentStation_008D4687(u32_008D4687 &id);
	virtual bool GetCurrentStation_008D4687(char *name);
	virtual cIGZRadioStation *GetStation_008D4687(u32_008D4687 id);
	virtual bool SetStation_008D4687(u32_008D4687 id);
	virtual cIGZRadioStation *GetStation_008D4687(const char *name);
	virtual bool SetStation_008D4687(const char *name, void *fade);
	virtual int32_t GetVolume_008D4687() { return volume; }
	virtual bool SetVolume_008D4687(u32_008D4687 volume);
	virtual int32_t GetStationCount_008D4687();
	virtual bool IsStationAvailable_008D4687(const char *name);
	virtual bool AddStation_008D4687(cIGZRadioStation *station);
	virtual bool RemoveStation_008D4687(cIGZRadioStation *station, bool release);
	virtual bool RemoveStation_008D4687(const char *name, bool release);
	virtual bool RemoveAllStations_008D4687(bool release);
	virtual bool TurnOn_008D4687(bool toggle);
	virtual bool IsOn_008D4687();
	virtual void Mute_008D4687(bool toggle);
	virtual bool GetOption_008D4687(u32_008D4687 option);
	virtual void SetOption_008D4687(bool value, u32_008D4687 option);
	virtual bool GetRadioDirectory_008D4687(cIGZString &path);
	virtual cIGZString &SetRadioDirectory_008D4687(const cIGZString &path);
	virtual void SetOnDemandState_008D4687(bool state) { b70 = state; }
	virtual void StopPlayback_008D4687();
	virtual bool GetCurrentSong_008D4687(cRZString *song);
	virtual void SetCurrentSong_008D4687(const cRZString &song);
	virtual bool IsPlaying_008D4687();
	virtual void ReadSettings_008D4687(void *settings);
	virtual void WriteSettings_008D4687(void *settings);

	// cIGZMessageTarget
	virtual bool DoMessage(cGZMessage &message);

	void NotifyStop_008D4687();                 // 0x008D2C20
	void NotifyPlayNext_008D4687(bool toggle);  // 0x008D2C39
	void NotifyVolume_008D4687(u32_008D4687 volume);     // 0x008D2C5F
	void NotifyChanged_008D4687();              // 0x008D2C7D
	void NotifyStation_008D4687(u32_008D4687 a, u32_008D4687 b);  // 0x008D2BFF
	void ApplyVolume_008D4687(const cRZString *song);   // 0x008D3132
	void PostSong_008D4687(const cRZString &song);       // 0x008D3BF8

protected:
	bool initialized;                  // +0x24
	u32_008D4687 refs;                          // +0x28
	u32_008D4687 f2c;                           // +0x2C
	std::vector<cIGZRadioStation *> stations;   // +0x30
	u32_008D4687 volume;                        // +0x3C
	u32_008D4687 muteCount;                     // +0x40
	bool on;                           // +0x44
	u32_008D4687 current;                       // +0x48
	bool opt0, opt1, opt2;             // +0x4C..+0x4E
	cRZString directory;               // +0x50
	cLangMgr_008D4687 *languageManager;        // +0x64
	cMsgServer_008D4687 *messages;              // +0x68
	cRadioSound_008D4687 *sound;                // +0x6C
	bool b70, b71;                     // +0x70, +0x71
	cRZString f74;                     // +0x74
	bool playing;                      // +0x88
	bool b89;                          // +0x89
	u32_008D4687 savedVolume;                   // +0x8C
};

#pragma code_seg()

#pragma code_seg()


#pragma code_seg()


#pragma code_seg()

#pragma code_seg(".text$008D4687")
bool cRZRadio_008D4687::Init()
{
	cSvcPtr91_008D4687 server;
	if (!server.p)
		return false;
	SetSoundSystem_008D4687(server.p);
	cRZSysServPtrGame<cIGZService0054B7D5_008D4687, 0x0054B7D5, 0x441E5070> langSvc;
	vfn_0x34_008D4687(langSvc);
	if (!initialized)
	{
		if (!sound && messages)
		{
			cFinderPtr_008D4687 finder;
			u32_008D4687 clsid;
			if (!finder.p)
				return false;
			if (!finder.p->GetClassId(&clsid))
				return false;
			if (GZCOM()->GetClassObject(clsid, 0x206077d2, (void **)&sound))
				sound->S3();
		}
		cRZSysServPtrGame<cIServiceE0203660_008D4687, 0xE0203660, 0x2073215D> pathSvc;
		if (pathSvc)
		{
			cRZString dir(pathSvc->GetPath());
			dir = dir + cRZString("Res\\Music\\Radio\\");
			SetRadioDirectory_008D4687(dir);
			SetupDiskStations_008D4687();
			bool wasOn = on;
			initialized = true;
			if (wasOn)
			{
				on = false;
				TurnOn_008D4687(true);
			}
		}
		if (messages)
			messages->Add(static_cast<cIGZMessageTarget *>(this));
	}
	RZGetFramework()->AddToTick(this);
	RZGetFramework()->AddToOnIdle(this);
	return true;
}

#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
