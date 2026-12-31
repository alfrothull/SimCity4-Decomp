#ifndef SC4_CISC4APP_H
#define SC4_CISC4APP_H
// cISC4App (IID 0x26CE01C0): 71 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 4, 5 is not the one of gzcom-dll: the program returns something else, or nothing.
// Open: the function in slot 18 may return nothing; the result here is the one of gzcom-dll.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZCheatCodeManager;
class cIGZGimexFactory;
class cIGZString;
class cIGZWin;
class cISC4City;
class cISC4FeatureManager;
class cISC4Nation;
class cISC4Region;
class cISC4RegionalCity;
class cISC4RenderProperties;
class cISCLua;
class cISCStringDetokenizer;
class cISLWinLocationSaver;
template <class T> class cRZAutoRefCount;
class cRZString;
class SC4NewCitySpecification;
class SC4Preferences;
class SC4VideoPreferences;

class cISC4App : public cIGZUnknown
{
public:
	typedef bool (*ShutdownCallback)(void *);

	virtual bool OnIdle(uint32_t unknown1) = 0;   // slot 3
	virtual void RunMessageServerPump(uint32_t dwMinMessages, uint32_t dwMaxMessages, uint32_t dwMaxTime) = 0;
	virtual void RunMessageServer2Pump(uint32_t dwMinMessages, uint32_t dwMaxMessages, uint32_t dwMaxTime) = 0;
	virtual bool RequestNewCity(cRZAutoRefCount<cISC4RegionalCity> *pCity) = 0;
	virtual bool RequestLoadCity() = 0;
	virtual bool RequestCloseCity(bool bShowConfirmPrompt) = 0;
	virtual bool RequestSaveCity(bool bShowNotif, bool bFastSave) = 0;
	virtual bool RequestQuit(bool bShowDialog, bool bSaveFirst) = 0;   // slot 10
	virtual bool RequestQuitFromRegion(bool bShowDialog) = 0;
	virtual bool RequestGoToRegionView(bool bShowDialog) = 0;
	virtual bool LoadCity(const cRZString &szSaveFilePath, cRZAutoRefCount<cISC4RegionalCity> *pRegionalCity) = 0;
	virtual bool CloseCity() = 0;
	virtual bool SaveCity(bool bFastSave) = 0;   // slot 16
	virtual bool SaveCity(const cIGZString &szSaveFilePath, bool bFastSave) = 0;   // slot 15
	virtual void SavePreferences() = 0;
	virtual bool EnableFullGamePauseOnAppFocusLoss(bool bEnable) = 0;
	virtual bool ApplyVideoPreferences(const SC4VideoPreferences &sPreferences) = 0;
	virtual bool GetAutoVideoPreferences(SC4VideoPreferences &pPreferencesOut) = 0;   // slot 20
	virtual bool GetDebugFunctionalityEnabled() = 0;
	virtual void SetDebugFunctionalityEnabled(bool bEnabled) = 0;
	virtual bool GetPopupDialogsEnabled() = 0;
	virtual void SetPopupDialogsEnabled(bool bEnabled) = 0;
	virtual int32_t GetAppState() = 0;
	virtual cIGZWin *GetMainWindow() = 0;
	virtual bool GetAppName(cIGZString &szNameOut) = 0;
	virtual bool GetAppIniFileName(cIGZString &szPathOut) = 0;
	virtual bool GetAppIniFilePath(cIGZString &szPathOut) = 0;
	virtual bool GetAppPreferencesFileName(cIGZString &szPathOut) = 0;   // slot 30
	virtual bool GetAppPreferencesFilePath(cIGZString &szPathOut) = 0;
	virtual cISC4FeatureManager *GetFeatureManager() = 0;
	virtual cIGZCheatCodeManager *GetCheatCodeManager() = 0;
	virtual cISC4Nation *GetNation() = 0;
	virtual cISC4Region *GetRegion() = 0;
	virtual cISC4RegionalCity *GetRegionalCity() = 0;
	virtual cISC4City *GetCity() = 0;
	virtual SC4Preferences *GetPreferences() = 0;
	virtual SC4NewCitySpecification *GetNewCitySpecification() = 0;
	virtual void *GetDebugConsole() = 0;   // slot 40
	virtual cIGZGimexFactory *GetGimexFactory() = 0;
	virtual cISCStringDetokenizer *GetStringDetokenizer() = 0;
	virtual cISLWinLocationSaver *GetWinLocationSaver() = 0;
	virtual cISC4RenderProperties *GetRenderProperties() = 0;
	virtual cRZString *GetExceptionReportsDirectory2() const = 0;
	virtual void *GetGlyphTextureManager() = 0;
	virtual cISCLua *GetLuaInterpreter() = 0;
	virtual cRZString *GetExceptionReportsDirectory3() const = 0;
	virtual void *GetTutorialRegistry() = 0;
	virtual bool IsRunFirstTimeAfterInstall() = 0;   // slot 50
	virtual bool GetAppDirectory(cIGZString &szPathOut) = 0;
	virtual bool GetCDAppDirectory(cIGZString &szPathOut) = 0;
	virtual bool GetDataDirectory(cIGZString &szPathOut, int32_t index) = 0;
	virtual bool GetCDDataDirectory(cIGZString &szPathOut, int32_t index) = 0;
	virtual bool GetPluginDirectory(cIGZString &szPathOut) = 0;
	virtual bool GetCDPluginDirectory(cIGZString &szPathOut) = 0;
	virtual bool GetSkuSpecificDirectory(cIGZString &szPathOut) = 0;
	virtual bool GetUserDataDirectory(cIGZString &szPathOut) = 0;
	virtual bool GetUserPluginDirectory(cIGZString &szPathOut) = 0;
	virtual bool GetRegionsDirectory(cIGZString &szPathOut) = 0;   // slot 60
	virtual bool GetMySimDirectory(cIGZString &szPathOut) = 0;
	virtual bool GetAlbumDirectory(cIGZString &szPathOut) = 0;
	virtual bool GetHTTPCacheDirectory(cIGZString &szPathOut) = 0;
	virtual bool GetTempDirectory(cIGZString &szPathOut) = 0;
	virtual bool GetExceptionReportsDirectory(cIGZString &szPathOut) = 0;
	virtual bool GetTestScriptDirectory(cIGZString &szPathOut) = 0;
	virtual bool AddDynamicLibraryByName(const cIGZString &sName, cIGZString *pBasePath, bool bIgnoreINI) = 0;
	virtual bool AddDynamicLibraryByPath(const cIGZString &sPath, bool bIgnoreINI) = 0;
	virtual bool RegisterShutdownCallbackFunction(ShutdownCallback pfCallback, void *pUnknown) = 0;
	virtual bool UnregisterShutdownCallbackFunction(ShutdownCallback pfCallback, void *pUnknown) = 0;   // slot 70
};

#endif
