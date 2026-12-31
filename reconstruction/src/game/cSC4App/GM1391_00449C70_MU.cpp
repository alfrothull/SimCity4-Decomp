//@@block 00449C70
// near misses for cSC4App_00449C70 (see w26_app1.cpp for the class)
#include <algorithm>
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cRZTimer.h"
#include "cIGZMessageServer2.h"
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"

class cIGZMessage2 : public cIGZUnknown
{
public:
	cIGZMessage2();                    // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	char pad_0x4[0x2c - 4];
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType_00449C70() const;
	virtual void SetType(uint32_t type);                 // +0x14
	virtual bool OpEq_00449C70(const cIGZMessage2 &other) const;
	virtual bool OpLess_00449C70(const cIGZMessage2 &other) const;
	virtual bool GetHasData1_00449C70() const;
	virtual uint32_t GetData1_00449C70() const;
	virtual void *GetVoid1_00449C70() const;
	virtual void SetData1(uint32_t data);                // +0x2C
	virtual void SetVoid1_00449C70(void *data);
	virtual bool GetHasData2_00449C70() const;
	virtual uint32_t GetData2_00449C70() const;
	virtual void *GetVoid2_00449C70() const;
	virtual void SetData2_00449C70(uint32_t data);                // +0x40
	virtual void SetVoid2_00449C70(void *data);
	virtual bool GetHasData3_00449C70() const;
	virtual uint32_t GetData3_00449C70() const;
	virtual void *GetVoid3_00449C70() const;
	virtual void SetData3_00449C70(uint32_t data);                // +0x54
	virtual void SetVoid3_00449C70(void *data);
	virtual bool GetHasData4_00449C70() const;
	virtual uint32_t GetData4_00449C70() const;
	virtual void *GetVoid4_00449C70() const;
	virtual void SetData4_00449C70(uint32_t data);
	virtual void SetVoid4_00449C70(void *data);
	virtual bool GetHasString_00449C70() const;
	virtual bool GetString_00449C70(uint32_t iid, void **outPtr);
	virtual void SetString_00449C70(cIGZString *str);
	virtual bool GetHasIGZUnknown_00449C70() const;
	virtual cIGZUnknown *GetIGZUnknown_00449C70();
	virtual void SetIGZUnknown_00449C70(cIGZUnknown *unknown);    // +0x84
};
extern cIGZMessageServer2 *gMessageServer_00449C70;   // 0x00B43CCC

class cRZTimer_00449C70
{
public:
	cRZTimer_00449C70(int mode);
	~cRZTimer_00449C70();
	void Restart_00449C70();
	uint32_t GetElapsedTime();
	void Sub(unsigned __int64 a);   // 0x0089045A SetElapsedTime
	void Stop_00449C70();    // 0x008905F0
	void Reset();   // 0x0088FF0A
private:
	uint32_t data[6];
};
class cRZThread_00449C70 { public: static void SleepCurrentThread(uint32_t microseconds); };

class cGlobalCA8_00449C70 : public cIGZUnknown { public: virtual void S3(); virtual void S4(); virtual void S5_00449C70(); virtual void S6_00449C70(); virtual void S7_00449C70(); virtual void S8(); virtual void S9_00449C70(); virtual void S10_00449C70(); virtual void S11_00449C70(); virtual void S12(); virtual void S13_00449C70(); virtual void S14_00449C70(); virtual void S15_00449C70(); virtual void S16(); virtual void S17_00449C70(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30_00449C70(); virtual void S31_00449C70(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37_00449C70(); virtual void S38(); virtual void S39_00449C70(); virtual void S40(); virtual void S41_00449C70(); virtual void S42();  virtual void Slot43(); };
extern cGlobalCA8_00449C70 *gGlobalCA8_00449C70;   // 0x00B43CA8
class cGZMessage; class cIGZCheatCodeManager_00449C70; class cIGZGimexFactory_00449C70; class cIGZWin; class cISC4City_00449C70;
class cISC4FeatureManager_00449C70; class cISC4Nation_00449C70; class cISC4Region_00449C70; class cISC4RegionalCity_00449C70;
class cISC4RenderProperties_00449C70; class cISCLua_00449C70; class cISCStringDetokenizer_00449C70; class cISLWinLocationSaver_00449C70;
class SC4NewCitySpecification_00449C70; class SC4Preferences_00449C70; class SC4String_00449C70; struct SC4VideoPreferences_00449C70;
template <typename T> class cRZAutoRefCount;

// cISC4App_00449C70 (0x26CE01C0), vtable 0xA86AF0 (71 slots, header order)
class cISC4App_00449C70 : public cIGZUnknown
{
public:
	virtual bool OnIdle(uint32_t unknown1) = 0;
	virtual void RunMessageServerPump_00449C70(uint32_t dwMinMessages, uint32_t dwMaxMessages, uint32_t dwMaxTime) = 0;
	virtual void RunMessageServer2Pump_00449C70(uint32_t dwMinMessages, uint32_t dwMaxMessages, uint32_t dwMaxTime) = 0;
	virtual bool RequestNewCity_00449C70(cRZAutoRefCount<cISC4RegionalCity_00449C70> *pCity) = 0;
	virtual bool RequestLoadCity_00449C70(void) = 0;
	virtual bool RequestCloseCity_00449C70(bool bShowConfirmPrompt) = 0;
	virtual bool RequestSaveCity_00449C70(bool bShowNotif, bool bFastSave) = 0;
	virtual bool RequestQuit_00449C70(bool bShowDialog, bool bSaveFirst) = 0;
	virtual bool RequestQuitFromRegion_00449C70(bool bShowDialog) = 0;
	virtual bool RequestGoToRegionView_00449C70(bool bShowDialog) = 0;
	virtual bool LoadCity_00449C70(const cIGZString &szSaveFilePath, cRZAutoRefCount<cISC4RegionalCity_00449C70> *pRegionalCity) = 0;
	virtual bool CloseCity_00449C70(void) = 0;
	virtual bool SaveCity_00449C70(bool bFastSave) = 0;
	virtual bool SaveCity_00449C70(const cIGZString &szSaveFilePath, bool bFastSave) = 0;
	virtual bool SavePreferences(void) = 0;
	virtual void EnableFullGamePauseOnAppFocusLoss_00449C70(bool bEnable) = 0;
	virtual void ApplyVideoPreferences_00449C70(const SC4VideoPreferences_00449C70 &sPreferences) = 0;
	virtual void GetAutoVideoPreferences_00449C70(SC4VideoPreferences_00449C70 &pPreferencesOut) = 0;
	virtual bool GetDebugFunctionalityEnabled_00449C70(void) = 0;
	virtual void SetDebugFunctionalityEnabled_00449C70(bool bEnabled) = 0;
	virtual bool GetPopupDialogsEnabled_00449C70(void) = 0;
	virtual void SetPopupDialogsEnabled_00449C70(bool bEnabled) = 0;
	virtual int32_t GetAppState_00449C70(void) = 0;
	virtual cIGZWin *GetMainWindow(void) = 0;
	virtual void GetAppName_00449C70(cIGZString &szNameOut) = 0;
	virtual void GetAppIniFileName_00449C70(cIGZString &szPathOut) = 0;
	virtual void GetAppIniFilePath_00449C70(cIGZString &szPathOut) = 0;
	virtual void GetAppPreferencesFileName_00449C70(cIGZString &szPathOut) = 0;
	virtual void GetAppPreferencesFilePath_00449C70(cIGZString &szPathOut) = 0;
	virtual cISC4FeatureManager_00449C70 *GetFeatureManager_00449C70(void) = 0;
	virtual cIGZCheatCodeManager_00449C70 *GetCheatCodeManager_00449C70(void) = 0;
	virtual cISC4Nation_00449C70 *GetNation_00449C70(void) = 0;
	virtual cISC4Region_00449C70 *GetRegion_00449C70(void) = 0;
	virtual cISC4RegionalCity_00449C70 *GetRegionalCity_00449C70(void) = 0;
	virtual cISC4City_00449C70 *GetCity_00449C70(void) = 0;
	virtual SC4Preferences_00449C70 *GetPreferences_00449C70(void) = 0;
	virtual SC4NewCitySpecification_00449C70 *GetNewCitySpecification_00449C70(void) = 0;
	virtual intptr_t GetDebugConsole_00449C70(void) = 0;
	virtual cIGZGimexFactory_00449C70 *GetGimexFactory_00449C70(void) = 0;
	virtual cISCStringDetokenizer_00449C70 *GetStringDetokenizer_00449C70(void) = 0;
	virtual cISLWinLocationSaver_00449C70 *GetWinLocationSaver_00449C70(void) = 0;
	virtual cISC4RenderProperties_00449C70 *GetRenderProperties_00449C70(void) = 0;
	virtual SC4String_00449C70 *GetExceptionReportsDirectory2_00449C70(void) const = 0;
	virtual intptr_t GetGlyphTextureManager_00449C70(void) = 0;
	virtual cISCLua_00449C70 *GetLuaInterpreter_00449C70(void) = 0;
	virtual SC4String_00449C70 *GetExceptionReportsDirectory3_00449C70(void) const = 0;
	virtual intptr_t GetTutorialRegistry_00449C70(void) = 0;
	virtual bool IsRunFirstTimeAfterInstall_00449C70(void) = 0;
	virtual void GetAppDirectory_00449C70(cIGZString &szPathOut) = 0;
	virtual void GetCDAppDirectory_00449C70(cIGZString &szPathOut) = 0;
	virtual void GetDataDirectory_00449C70(cIGZString &szPathOut, int32_t index) = 0;
	virtual void GetCDDataDirectory_00449C70(cIGZString &szPathOut, int32_t index) = 0;
	virtual void GetPluginDirectory_00449C70(cIGZString &szPathOut) = 0;
	virtual void GetCDPluginDirectory_00449C70(cIGZString &szPathOut) = 0;
	virtual void GetSkuSpecificDirectory_00449C70(cIGZString &szPathOut) = 0;
	virtual void GetUserDataDirectory_00449C70(cIGZString &szPathOut) = 0;
	virtual void GetUserPluginDirectory_00449C70(cIGZString &szPathOut) = 0;
	virtual void GetRegionsDirectory_00449C70(cIGZString &szPathOut) = 0;
	virtual void GetMySimDirectory_00449C70(cIGZString &szPathOut) = 0;
	virtual void GetAlbumDirectory_00449C70(cIGZString &szPathOut) = 0;
	virtual void GetHTTPCacheDirectory_00449C70(cIGZString &szPathOut) = 0;
	virtual void GetTempDirectory_00449C70(cIGZString &szPathOut) = 0;
	virtual void GetExceptionReportsDirectory_00449C70(cIGZString &szPathOut) = 0;
	virtual void GetTestScriptDirectory_00449C70(cIGZString &szPathOut) = 0;
	virtual bool AddDynamicLibraryByName_00449C70(const cIGZString &sName, cIGZString *pBasePath, bool bIgnoreINI) = 0;
	virtual bool AddDynamicLibraryByPath_00449C70(const cIGZString &sPath, bool bIgnoreINI) = 0;
	virtual bool RegisterShutdownCallbackFunction_00449C70(bool (*pfCallback)(void *), void *pUnknown) = 0;
	virtual bool UnregisterShutdownCallbackFunction_00449C70(bool (*pfCallback)(void *), void *pUnknown) = 0;
};

class cIGZWinMessageTarget_00449C70 : public cIGZUnknown { public: virtual bool DoMessage(cIGZWin *win, cGZMessage &msg) = 0; };
class cGZAppBase_00449C70 { public: virtual ~cGZAppBase_00449C70(); char pad_0xad[0x1c + 0x14 - 4]; };

// Field offsets in the cISC4App_00449C70-override functions are relative to the cISC4App_00449C70 subobject
// (full object + 0xC); the compiler adjusts them: AT is written in that frame.
#define AT(T, off) (*(T *)((char *)this + 0xC + (off)))
#define OB(T, off) (*(T *)((char *)this + (off)))
#define mAppName AT(cRZString, 0x58)
#define mAppDir AT(cRZString, 0x6C)
#define mCDAppDir AT(cRZString, 0x80)
#define mPluginDir AT(cRZString, 0xBC)
#define mCDPluginDir AT(cRZString, 0xD0)
#define mSkuDir AT(cRZString, 0xF8)
#define mUserDataDir AT(cRZString, 0x10C)
#define mUserPluginDir AT(cRZString, 0x120)
#define mRegionsDir AT(cRZString, 0x134)
#define mMySimDir AT(cRZString, 0x148)
#define mAlbumDir AT(cRZString, 0x15C)
#define mHTTPCacheDir AT(cRZString, 0x170)
#define mTempDir AT(cRZString, 0x184)
#define mExceptionDir AT(cRZString, 0x198)
#define mTestScriptDir AT(cRZString, 0x1AC)

// cSC4App_00449C70: bases cIGZMessageTarget (+0, vtable 0xA86C2C), cIGZMessageTarget2 (+4), cIGZWinMessageTarget_00449C70 (+8),
// cISC4App_00449C70 (+0xC, 0xA86AF0), cGZApp (+0x10).
class cSC4App_00449C70 : public cIGZMessageTarget, public cIGZMessageTarget2, public cIGZWinMessageTarget_00449C70, public cISC4App_00449C70, public cGZAppBase_00449C70
{
public:
	char data[0x700];
	virtual void GetAppName_00449C70(cIGZString &szNameOut);
	virtual void GetAppDirectory_00449C70(cIGZString &szPathOut);
	virtual void GetCDAppDirectory_00449C70(cIGZString &szPathOut);
	virtual void GetPluginDirectory_00449C70(cIGZString &szPathOut);
	virtual void GetCDPluginDirectory_00449C70(cIGZString &szPathOut);
	virtual void GetSkuSpecificDirectory_00449C70(cIGZString &szPathOut);
	virtual void GetUserDataDirectory_00449C70(cIGZString &szPathOut);
	virtual void GetUserPluginDirectory_00449C70(cIGZString &szPathOut);
	virtual void GetRegionsDirectory_00449C70(cIGZString &szPathOut);
	virtual void GetMySimDirectory_00449C70(cIGZString &szPathOut);
	virtual void GetAlbumDirectory_00449C70(cIGZString &szPathOut);
	virtual void GetHTTPCacheDirectory_00449C70(cIGZString &szPathOut);
	virtual void GetTempDirectory_00449C70(cIGZString &szPathOut);
	virtual void GetExceptionReportsDirectory_00449C70(cIGZString &szPathOut);
	virtual void GetTestScriptDirectory_00449C70(cIGZString &szPathOut);
	virtual void GetAppIniFileName_00449C70(cIGZString &szPathOut);
	virtual void GetAppPreferencesFileName_00449C70(cIGZString &szPathOut);
	virtual bool GetDebugFunctionalityEnabled_00449C70(void);
	virtual void SetDebugFunctionalityEnabled_00449C70(bool b);
	virtual bool GetPopupDialogsEnabled_00449C70(void);
	virtual void SetPopupDialogsEnabled_00449C70(bool b);
	virtual SC4Preferences_00449C70 *GetPreferences_00449C70(void);
	virtual SC4NewCitySpecification_00449C70 *GetNewCitySpecification_00449C70(void);
	virtual intptr_t GetDebugConsole_00449C70(void);
	virtual cIGZGimexFactory_00449C70 *GetGimexFactory_00449C70(void);
	virtual cISCStringDetokenizer_00449C70 *GetStringDetokenizer_00449C70(void);
	virtual cISLWinLocationSaver_00449C70 *GetWinLocationSaver_00449C70(void);
	virtual SC4String_00449C70 *GetExceptionReportsDirectory2_00449C70(void) const;
	virtual SC4String_00449C70 *GetExceptionReportsDirectory3_00449C70(void) const;
	virtual intptr_t GetGlyphTextureManager_00449C70(void);
	virtual intptr_t GetTutorialRegistry_00449C70(void);
	virtual bool IsRunFirstTimeAfterInstall_00449C70(void);
	virtual cISC4RenderProperties_00449C70 *GetRenderProperties_00449C70(void);
	virtual cISCLua_00449C70 *GetLuaInterpreter_00449C70(void);
	virtual cISC4Region_00449C70 *GetRegion_00449C70(void);
	virtual void EnableFullGamePauseOnAppFocusLoss_00449C70(bool bEnable);
	void PostCityMessage_00449C70(cISC4City_00449C70 *city, uint32_t type, uint32_t d1, uint32_t d2, bool post);
	void PostSC4AppMessage_00449C70(uint32_t type, bool post);
	virtual void RunMessageServerPump_00449C70(uint32_t dwMinMessages, uint32_t dwMaxMessages, uint32_t dwMaxTime);
	virtual void RunMessageServer2Pump_00449C70(uint32_t dwMinMessages, uint32_t dwMaxMessages, uint32_t dwMaxTime);
	virtual bool OnIdle(uint32_t unknown1);
	virtual void ApplyVideoPreferences_00449C70(const SC4VideoPreferences_00449C70 &sPreferences);
	virtual void GetAutoVideoPreferences_00449C70(SC4VideoPreferences_00449C70 &pPreferencesOut);
	virtual void GetDataDirectory_00449C70(cIGZString &szPathOut, int32_t index);
	virtual void GetCDDataDirectory_00449C70(cIGZString &szPathOut, int32_t index);
	virtual void GetAppPreferencesFilePath_00449C70(cIGZString &szPathOut);
	virtual bool RegisterShutdownCallbackFunction_00449C70(bool (*pfCallback)(void *), void *pUnknown);
	virtual bool UnregisterShutdownCallbackFunction_00449C70(bool (*pfCallback)(void *), void *pUnknown);
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool WindowSetup_00449C70();
	virtual bool WindowShutdown_00449C70();
	virtual void ReadPreferences_00449C70();
	virtual bool ReadCommandLine_00449C70();
	virtual void SetupWinCtrlMgr_00449C70();
	virtual void P9_00449C70();
	virtual void SetupFontSet_00449C70();
	virtual void FullGamePause_00449C70(bool b);
	virtual void GainLoseFocus_00449C70(bool b);
};
#pragma code_seg(".text$00449C70")
bool cSC4App_00449C70::OnIdle(uint32_t)
{
	if (AT(cRZTimer, 0x354).GetElapsedTime() > 1000)
	{
		AT(cRZTimer, 0x354).Restart();
		uint32_t value;
		cRZTimer *t384 = &AT(cRZTimer, 0x384);
		if (t384->GetElapsedTime() >= 300)
		{
			value = 60;
			AT(cRZTimer, 0x36C).Restart();
		}
		else
		{
			value = AT(cRZTimer, 0x36C).GetElapsedTime();
			uint32_t limit = AT(uint32_t, 0x39C);
			if (value <= limit)
				goto skip;

			AT(cRZTimer, 0x36C).SetElapsedTime((unsigned __int64)(limit - AT(uint32_t, 0x3A0)));
		}
		t384->Restart();
		if (cIGZMessageServer2 *server = gMessageServer_00449C70)
		{
			cIGZMessage2 *msg = new cIGZMessage2;
			if (msg)
				msg->AddRef();
			msg->SetType(0xBA44EB51);
			msg->SetData1(value);
			server->MessagePost(msg, false);
			msg->Release();
		}
	skip:
		if (AT(cRZTimer, 0x314).GetElapsedTime() > AT(uint32_t, 0x32C))
		{
			AT(cRZTimer, 0x314).Restart();
			this->SavePreferences();
		}
		if (AT(cRZTimer, 0x334).GetElapsedTime() > AT(uint32_t, 0x34C))
		{
			AT(cRZTimer, 0x334).Restart();
			if (cGlobalCA8_00449C70 *x = gGlobalCA8_00449C70)
				x->Slot43();
		}
	}
	if (AT(bool, 0x5C5))
		cRZThread_00449C70::SleepCurrentThread(250000);
	return false;
}


#pragma code_seg()














