//@@block 00449C70
// near misses for cSC4App (see w26_app1.cpp for the class)
#include <algorithm>
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"

class cGZMessage; class cIGZCheatCodeManager; class cIGZGimexFactory; class cIGZWin; class cISC4City;
class cISC4FeatureManager; class cISC4Nation; class cISC4Region; class cISC4RegionalCity;
class cISC4RenderProperties; class cISCLua; class cISCStringDetokenizer; class cISLWinLocationSaver;
class SC4NewCitySpecification; class SC4Preferences; class SC4String; struct SC4VideoPreferences;
template <typename T> class cRZAutoRefCount;

// cISC4App (0x26CE01C0), vtable 0xA86AF0 (71 slots, header order)
class cISC4App : public cIGZUnknown
{
public:
	virtual bool OnIdle(uint32_t unknown1) = 0;
	virtual void RunMessageServerPump(uint32_t dwMinMessages, uint32_t dwMaxMessages, uint32_t dwMaxTime) = 0;
	virtual void RunMessageServer2Pump(uint32_t dwMinMessages, uint32_t dwMaxMessages, uint32_t dwMaxTime) = 0;
	virtual bool RequestNewCity(cRZAutoRefCount<cISC4RegionalCity> *pCity) = 0;
	virtual bool RequestLoadCity(void) = 0;
	virtual bool RequestCloseCity(bool bShowConfirmPrompt) = 0;
	virtual bool RequestSaveCity(bool bShowNotif, bool bFastSave) = 0;
	virtual bool RequestQuit(bool bShowDialog, bool bSaveFirst) = 0;
	virtual bool RequestQuitFromRegion(bool bShowDialog) = 0;
	virtual bool RequestGoToRegionView(bool bShowDialog) = 0;
	virtual bool LoadCity(const cIGZString &szSaveFilePath, cRZAutoRefCount<cISC4RegionalCity> *pRegionalCity) = 0;
	virtual bool CloseCity(void) = 0;
	virtual bool SaveCity(bool bFastSave) = 0;
	virtual bool SaveCity(const cIGZString &szSaveFilePath, bool bFastSave) = 0;
	virtual bool SavePreferences(void) = 0;
	virtual void EnableFullGamePauseOnAppFocusLoss(bool bEnable) = 0;
	virtual void ApplyVideoPreferences(const SC4VideoPreferences &sPreferences) = 0;
	virtual void GetAutoVideoPreferences(SC4VideoPreferences &pPreferencesOut) = 0;
	virtual bool GetDebugFunctionalityEnabled(void) = 0;
	virtual void SetDebugFunctionalityEnabled(bool bEnabled) = 0;
	virtual bool GetPopupDialogsEnabled(void) = 0;
	virtual void SetPopupDialogsEnabled(bool bEnabled) = 0;
	virtual int32_t GetAppState(void) = 0;
	virtual cIGZWin *GetMainWindow(void) = 0;
	virtual void GetAppName(cIGZString &szNameOut) = 0;
	virtual void GetAppIniFileName(cIGZString &szPathOut) = 0;
	virtual void GetAppIniFilePath(cIGZString &szPathOut) = 0;
	virtual void GetAppPreferencesFileName(cIGZString &szPathOut) = 0;
	virtual void GetAppPreferencesFilePath(cIGZString &szPathOut) = 0;
	virtual cISC4FeatureManager *GetFeatureManager(void) = 0;
	virtual cIGZCheatCodeManager *GetCheatCodeManager(void) = 0;
	virtual cISC4Nation *GetNation(void) = 0;
	virtual cISC4Region *GetRegion(void) = 0;
	virtual cISC4RegionalCity *GetRegionalCity(void) = 0;
	virtual cISC4City *GetCity(void) = 0;
	virtual SC4Preferences *GetPreferences(void) = 0;
	virtual SC4NewCitySpecification *GetNewCitySpecification(void) = 0;
	virtual intptr_t GetDebugConsole(void) = 0;
	virtual cIGZGimexFactory *GetGimexFactory(void) = 0;
	virtual cISCStringDetokenizer *GetStringDetokenizer(void) = 0;
	virtual cISLWinLocationSaver *GetWinLocationSaver(void) = 0;
	virtual cISC4RenderProperties *GetRenderProperties(void) = 0;
	virtual SC4String *GetExceptionReportsDirectory2(void) const = 0;
	virtual intptr_t GetGlyphTextureManager(void) = 0;
	virtual cISCLua *GetLuaInterpreter(void) = 0;
	virtual SC4String *GetExceptionReportsDirectory3(void) const = 0;
	virtual intptr_t GetTutorialRegistry(void) = 0;
	virtual bool IsRunFirstTimeAfterInstall(void) = 0;
	virtual void GetAppDirectory(cIGZString &szPathOut) = 0;
	virtual void GetCDAppDirectory(cIGZString &szPathOut) = 0;
	virtual void GetDataDirectory(cIGZString &szPathOut, int32_t index) = 0;
	virtual void GetCDDataDirectory(cIGZString &szPathOut, int32_t index) = 0;
	virtual void GetPluginDirectory(cIGZString &szPathOut) = 0;
	virtual void GetCDPluginDirectory(cIGZString &szPathOut) = 0;
	virtual void GetSkuSpecificDirectory(cIGZString &szPathOut) = 0;
	virtual void GetUserDataDirectory(cIGZString &szPathOut) = 0;
	virtual void GetUserPluginDirectory(cIGZString &szPathOut) = 0;
	virtual void GetRegionsDirectory(cIGZString &szPathOut) = 0;
	virtual void GetMySimDirectory(cIGZString &szPathOut) = 0;
	virtual void GetAlbumDirectory(cIGZString &szPathOut) = 0;
	virtual void GetHTTPCacheDirectory(cIGZString &szPathOut) = 0;
	virtual void GetTempDirectory(cIGZString &szPathOut) = 0;
	virtual void GetExceptionReportsDirectory(cIGZString &szPathOut) = 0;
	virtual void GetTestScriptDirectory(cIGZString &szPathOut) = 0;
	virtual bool AddDynamicLibraryByName(const cIGZString &sName, cIGZString *pBasePath, bool bIgnoreINI) = 0;
	virtual bool AddDynamicLibraryByPath(const cIGZString &sPath, bool bIgnoreINI) = 0;
	virtual bool RegisterShutdownCallbackFunction(bool (*pfCallback)(void *), void *pUnknown) = 0;
	virtual bool UnregisterShutdownCallbackFunction(bool (*pfCallback)(void *), void *pUnknown) = 0;
};

class cIGZWinMessageTarget : public cIGZUnknown { public: virtual bool DoMessage(cIGZWin *win, cGZMessage &msg) = 0; };
class cGZAppBase { public: virtual ~cGZAppBase(); char pad_0xad[0x1c + 0x14 - 4]; };

// Field offsets in the cISC4App-override functions are relative to the cISC4App subobject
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

// cSC4App: bases cIGZMessageTarget (+0, vtable 0xA86C2C), cIGZMessageTarget2 (+4), cIGZWinMessageTarget (+8),
// cISC4App (+0xC, 0xA86AF0), cGZApp (+0x10).
class cSC4App : public cIGZMessageTarget, public cIGZMessageTarget2, public cIGZWinMessageTarget, public cISC4App, public cGZAppBase
{
public:
	char data[0x700];
	virtual void GetAppName(cIGZString &szNameOut);
	virtual void GetAppDirectory(cIGZString &szPathOut);
	virtual void GetCDAppDirectory(cIGZString &szPathOut);
	virtual void GetPluginDirectory(cIGZString &szPathOut);
	virtual void GetCDPluginDirectory(cIGZString &szPathOut);
	virtual void GetSkuSpecificDirectory(cIGZString &szPathOut);
	virtual void GetUserDataDirectory(cIGZString &szPathOut);
	virtual void GetUserPluginDirectory(cIGZString &szPathOut);
	virtual void GetRegionsDirectory(cIGZString &szPathOut);
	virtual void GetMySimDirectory(cIGZString &szPathOut);
	virtual void GetAlbumDirectory(cIGZString &szPathOut);
	virtual void GetHTTPCacheDirectory(cIGZString &szPathOut);
	virtual void GetTempDirectory(cIGZString &szPathOut);
	virtual void GetExceptionReportsDirectory(cIGZString &szPathOut);
	virtual void GetTestScriptDirectory(cIGZString &szPathOut);
	virtual void GetAppIniFileName(cIGZString &szPathOut);
	virtual void GetAppPreferencesFileName(cIGZString &szPathOut);
	virtual bool GetDebugFunctionalityEnabled(void);
	virtual void SetDebugFunctionalityEnabled(bool b);
	virtual bool GetPopupDialogsEnabled(void);
	virtual void SetPopupDialogsEnabled(bool b);
	virtual SC4Preferences *GetPreferences(void);
	virtual SC4NewCitySpecification *GetNewCitySpecification(void);
	virtual intptr_t GetDebugConsole(void);
	virtual cIGZGimexFactory *GetGimexFactory(void);
	virtual cISCStringDetokenizer *GetStringDetokenizer(void);
	virtual cISLWinLocationSaver *GetWinLocationSaver(void);
	virtual SC4String *GetExceptionReportsDirectory2(void) const;
	virtual SC4String *GetExceptionReportsDirectory3(void) const;
	virtual intptr_t GetGlyphTextureManager(void);
	virtual intptr_t GetTutorialRegistry(void);
	virtual bool IsRunFirstTimeAfterInstall(void);
	virtual cISC4RenderProperties *GetRenderProperties(void);
	virtual cISCLua *GetLuaInterpreter(void);
	virtual cISC4Region *GetRegion(void);
	virtual void EnableFullGamePauseOnAppFocusLoss(bool bEnable);
	void PostCityMessage(cISC4City *city, uint32_t type, uint32_t d1, uint32_t d2, bool post);
	void PostSC4AppMessage(uint32_t type, bool post);
	virtual void RunMessageServerPump(uint32_t dwMinMessages, uint32_t dwMaxMessages, uint32_t dwMaxTime);
	virtual void RunMessageServer2Pump(uint32_t dwMinMessages, uint32_t dwMaxMessages, uint32_t dwMaxTime);
	virtual bool OnIdle(uint32_t unknown1);
	virtual void ApplyVideoPreferences(const SC4VideoPreferences &sPreferences);
	virtual void GetAutoVideoPreferences(SC4VideoPreferences &pPreferencesOut);
	virtual void GetDataDirectory(cIGZString &szPathOut, int32_t index);
	virtual void GetCDDataDirectory(cIGZString &szPathOut, int32_t index);
	virtual void GetAppPreferencesFilePath(cIGZString &szPathOut);
	virtual bool RegisterShutdownCallbackFunction(bool (*pfCallback)(void *), void *pUnknown);
	virtual bool UnregisterShutdownCallbackFunction(bool (*pfCallback)(void *), void *pUnknown);
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool WindowSetup();
	virtual bool WindowShutdown();
	virtual void ReadPreferences();
	virtual bool ReadCommandLine();
	virtual void SetupWinCtrlMgr();
	virtual void P9();
	virtual void SetupFontSet();
	virtual void FullGamePause(bool b);
	virtual void GainLoseFocus(bool b);
};

#pragma code_seg(".text$00449340")
void cSC4App::GainLoseFocus(bool b)
{
	if (OB(bool, 0x5D0))
	{
		bool p = !b;
		if (OB(bool, 0x5D1) != p)
			FullGamePause(p);
	}
}

#pragma code_seg()












