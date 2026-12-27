#include <vector>

// Written on the class layout of the integrated Shutdown() (0x004E1AB0) and constructor (0x004E1C20); member names
// without a Mac name are inferred.
struct cAudioSettings_004E2210
{
	int field_0x00;
	bool enabled;      // +0x04
	int volume;        // +0x08, in 1/1024
};
class cISC4App_004E2210
{
public:
	virtual void vfn_0x00_004E2210(); virtual void vfn_0x04_004E2210(); virtual void vfn_0x08_004E2210(); virtual void vfn_0x0C_004E2210(); virtual void vfn_0x10_004E2210(); virtual void vfn_0x14_004E2210(); virtual void vfn_0x18_004E2210(); virtual void vfn_0x1C_004E2210(); virtual void vfn_0x20_004E2210(); virtual void vfn_0x24_004E2210(); virtual void vfn_0x28_004E2210(); virtual void vfn_0x2C_004E2210(); virtual void vfn_0x30_004E2210(); virtual void vfn_0x34_004E2210(); virtual void vfn_0x38_004E2210(); virtual void vfn_0x3C_004E2210(); virtual void vfn_0x40_004E2210(); virtual void vfn_0x44_004E2210(); virtual void vfn_0x48_004E2210(); virtual void vfn_0x4C_004E2210(); virtual void vfn_0x50_004E2210(); virtual void vfn_0x54_004E2210(); virtual void vfn_0x58_004E2210(); virtual void vfn_0x5C_004E2210(); virtual void vfn_0x60_004E2210(); virtual void vfn_0x64_004E2210(); virtual void vfn_0x68_004E2210(); virtual void vfn_0x6C_004E2210(); virtual void vfn_0x70_004E2210(); virtual void vfn_0x74_004E2210(); virtual void vfn_0x78_004E2210(); virtual void vfn_0x7C_004E2210(); virtual void vfn_0x80_004E2210(); virtual void vfn_0x84_004E2210(); virtual void vfn_0x88_004E2210(); virtual void vfn_0x8C_004E2210(); virtual void vfn_0x90_004E2210(); virtual void vfn_0x94_004E2210();
	virtual cAudioSettings_004E2210 *GetPreferences();   // +0x98
};
class cIGZMessageServer2_004E2210
{
public:
	virtual void vfn_0x00_004E2210(); virtual void vfn_0x04_004E2210(); virtual void vfn_0x08_004E2210(); virtual void vfn_0x0C_004E2210(); virtual void vfn_0x10_004E2210();
	virtual bool AddNotification(void *target, unsigned long type);   // +0x14
};
class cIGZSoundSystem_004E2210
{
public:
	virtual void vfn_0x00_004E2210(); virtual void vfn_0x04_004E2210(); virtual void vfn_0x08_004E2210(); virtual void vfn_0x0C_004E2210(); virtual void vfn_0x10_004E2210(); virtual void vfn_0x14_004E2210(); virtual void vfn_0x18_004E2210(); virtual void vfn_0x1C_004E2210(); virtual void vfn_0x20_004E2210(); virtual void vfn_0x24_004E2210(); virtual void vfn_0x28_004E2210(); virtual void vfn_0x2C_004E2210(); virtual void vfn_0x30_004E2210(); virtual void vfn_0x34_004E2210(); virtual void vfn_0x38_004E2210();
	virtual bool RegisterEventSystem(void *eventSystem);   // +0x3C
};
class cGZSoundSystemPtr_004E2210
{
public:
	cGZSoundSystemPtr_004E2210();    // 0x004302E0
	~cGZSoundSystemPtr_004E2210();   // 0x00430310
	operator cIGZSoundSystem_004E2210 *() const { return p; }
	cIGZSoundSystem_004E2210 *operator->() const { return p; }
	cIGZSoundSystem_004E2210 *p;
};
struct cGZPersistResourceKey
{
	cGZPersistResourceKey(unsigned long k0, unsigned long k1, unsigned long k2) : key0_004E2210(k0), key1_004E2210(k1), key2_004E2210(k2) {}
	unsigned long key0_004E2210, key1_004E2210, key2_004E2210;
};
struct cSoundOptions_004E2210
{
	char pad_0x00[0xC0];
	void (*callback)();   // +0xC0
	char pad_0xC4[0x0C];
};

class cIGZAudioEventHandler_004E2210
{
public:
	virtual bool QueryInterface(unsigned long iid, void **object); virtual unsigned long AddRef(); virtual unsigned long Release();
	virtual bool DoEvent_004E2210(void *event);
};
struct SC4Percentage_004E2210
{
	SC4Percentage_004E2210() : v(0.0f) {}
	SC4Percentage_004E2210(float value) : v(value) {}
	float v;
};
class cISC4AudioAEMS_004E2210
{
public:
	virtual bool QueryInterface(unsigned long iid, void **object); virtual unsigned long AddRef(); virtual unsigned long Release();
	virtual bool LoadSoundBank_004E2210(const cGZPersistResourceKey &key); virtual bool UnloadSoundBank_004E2210(int bank);
	virtual int StartSound_004E2210(int a, int b); virtual bool EndSound_004E2210(int a);
	virtual bool SetParamVelocity_004E2210(SC4Percentage_004E2210 value);    // +0x1C
	virtual bool SetParamThrottle_004E2210(SC4Percentage_004E2210 value);    // +0x20
	virtual bool SetParamWobble_004E2210(SC4Percentage_004E2210 value);      // +0x24
};
class cIGZMessageTarget2_004E2210
{
public:
	virtual bool QueryInterface(unsigned long iid, void **object); virtual unsigned long AddRef(); virtual unsigned long Release();
	virtual bool DoMessage(void *message);
};
class cRZSystemService_004E2210
{
public:
	virtual void vfn_0x00_004E2210(); virtual void vfn_0x04_004E2210(); virtual void vfn_0x08_004E2210(); virtual void vfn_0x0C_004E2210(); virtual void vfn_0x10_004E2210(); virtual void vfn_0x14_004E2210(); virtual void vfn_0x18_004E2210(); virtual void vfn_0x1C_004E2210();
	virtual bool Init();       // +0x20
	virtual bool Shutdown();   // +0x24
	char pad_0x04[0x18];
};

extern bool gbInitialized_004E2210;                       // 0x00B21938
extern SC4Percentage_004E2210 DAT_00b2193c_004E2210;               // lowest value (0.0)
extern cISC4App_004E2210 *gpSC4App_004E2210;                       // 0x00B43C94
extern cIGZMessageServer2_004E2210 *gpMessageServer_004E2210;      // 0x00B43CCC
void OnSoundCallback_004E2210();                          // 0x004E13E0
int SNDSYS_getoptions_004E2210(cSoundOptions_004E2210 *options);   // 0x00867500
int SNDSYS_setoptions_004E2210(cSoundOptions_004E2210 *options);   // 0x00867560
int SNDSYS_init_004E2210(void *memory, int size, int rate);   // 0x008675B0
int SNDSYS_start_004E2210(int device, int sampleRate, int channels, int a, int b);   // 0x00867A00

class cSC4AudioAEMSEventSystem_004E2210 : public cIGZAudioEventHandler_004E2210, public cISC4AudioAEMS_004E2210, public cIGZMessageTarget2_004E2210, public cRZSystemService_004E2210
{
public:
	virtual bool Init();
	virtual bool Shutdown();
private:
	bool ReadTuning();                                   // 0x004E1EA0
	void UpdateVolume();                                 // 0x004E13F0
	bool LoadPatchBank(const cGZPersistResourceKey &key);   // 0x004E21A0

	std::vector<unsigned long> mHandles;    // +0x28
	std::vector<unsigned char> mWorkspace;  // +0x34
	cSoundOptions_004E2210 mOptions;                 // +0x40
	float mVolumeScale;                     // +0x110
	float mSampleRate;                      // +0x114
	int mChannels;                          // +0x118
	char pad_0x11C[0x20];
	float mVolume;                          // +0x13C
};

// vector::resize as this code has it: the fill value is a constant reference (see 0x004E2120), not a copy.
inline void Resize(std::vector<unsigned char> &bytes, unsigned int count, const unsigned char &value)
{
	if (count < bytes.size())
		bytes.erase(bytes.begin() + count, bytes.end());
	else
		bytes.insert(bytes.end(), count - bytes.size(), value);
}
#pragma code_seg(".text$004E2210")
bool cSC4AudioAEMSEventSystem_004E2210::Init()
{
	if (!gbInitialized_004E2210)
	{
		cSC4AudioAEMSEventSystem_004E2210 *system = this;
		gbInitialized_004E2210 = true;
		for (unsigned int i = 0; i < system->mHandles.size(); i++)
			system->mHandles[i] = 0;
		SC4Percentage_004E2210 lowest = DAT_00b2193c_004E2210;
		SetParamVelocity_004E2210(lowest);
		SetParamThrottle_004E2210(lowest);
		SetParamWobble_004E2210(lowest);
		cAudioSettings_004E2210 *settings = gpSC4App_004E2210->GetPreferences();
		if (settings->enabled)
			mVolume = settings->volume * (1.0f / 1024.0f);
		else
			mVolume = 0.0f;
		system->ReadTuning();
		Resize(mWorkspace, 200000, 0);
		if (SNDSYS_getoptions_004E2210(&mOptions) < 0)
		{
			Shutdown();
			return false;
		}
		mOptions.callback = OnSoundCallback_004E2210;
		if (SNDSYS_setoptions_004E2210(&mOptions) < 0)
		{
			Shutdown();
			return false;
		}
		if (SNDSYS_init_004E2210(mWorkspace.begin(), mWorkspace.size(), 0x72B00) < 0)
		{
			Shutdown();
			return false;
		}
		if (SNDSYS_start_004E2210(0, (int)mSampleRate, mChannels, 0, 0) < 0)
		{
			Shutdown();
			return false;
		}
		system->UpdateVolume();
		cGZSoundSystemPtr_004E2210 soundSystem;
		if (soundSystem)
			soundSystem->RegisterEventSystem(system);
		system->LoadPatchBank(cGZPersistResourceKey(0, 0x8A5971C5, 0x6B955C37));
		if (gpMessageServer_004E2210)
			gpMessageServer_004E2210->AddNotification(static_cast<cIGZMessageTarget2_004E2210 *>(this), 0xA6B79602);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
