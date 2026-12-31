// cSC4App::Init (0x0044C320) with its two file-static helpers 0x0044AC30 and 0x004497E0 (arguments in
// registers, so they only compile this way next to their caller). Names of interfaces marked as a guess
// are not known from the binary.
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>

#include <stdlib.h>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZCanvas.h"
#include "cIGZCOM.h"

#define SLOT(n) virtual void vfn_##n();
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)
#define UNKNOWN_IMPL \
	virtual bool QueryInterface(uint32_t riid, void **object); \
	virtual uint32_t AddRef(); \
	virtual uint32_t Release();
class cIGZMessageTarget_0044C320 : public cIGZUnknown { public: virtual bool DoMessage(class cGZMessage &message) = 0; };
class cIGZMessageTarget2_0044C320 : public cIGZUnknown { public: virtual bool DoMessage(class cIGZMessage2_0044C320 *message) = 0; };
class cIGZWin;
class cIGZWinMessageTarget_0044C320 : public cIGZUnknown { public: virtual bool DoMessage(cIGZWin *win, class cGZMessage &message) = 0; };

class cRZCmdLine_0044C320
{
public:
	cRZCmdLine_0044C320(const cRZCmdLine_0044C320 &cmdLine);        // 0x00914A30 (takes the cIGZCmdLine interface)
	~cRZCmdLine_0044C320();                                // 0x00419490
	char data[0x3c];
};

class cIGZSystemService : public cIGZUnknown
{
public:
	virtual uint32_t GetServiceID() = 0;
	virtual void SetServiceID(uint32_t id) = 0;
	virtual int32_t GetServicePriority() = 0;
	virtual bool IsServiceRunning() = 0;
	virtual void SetServiceRunning(bool running) = 0;
	virtual bool Init() = 0;                      // +0x20
	virtual bool Shutdown() = 0;
	virtual bool OnTick(int32_t totalTickFrames) = 0;
	virtual bool OnIdle(int32_t totalIdleFrames) = 0;
	virtual int32_t GetServiceTickPriority() = 0;
};

class cIGZFramework : public cIGZUnknown
{
public:
	virtual bool AddSystemService(cIGZSystemService *service) = 0;
	virtual bool RemoveSystemService(cIGZSystemService *service) = 0;
	virtual bool GetSystemService(uint32_t serviceId, uint32_t iid, void **outPtr) = 0;
	virtual bool EnumSystemServices(void *enumerator, cIGZUnknown *context, uint32_t iid) = 0;
	virtual bool AddHook(void *hook) = 0;
	virtual bool RemoveHook(void *hook) = 0;
	virtual bool AddToTick(cIGZSystemService *service) = 0;
	virtual bool RemoveFromTick(cIGZSystemService *service) = 0;
	virtual bool AddToOnIdle(cIGZSystemService *service) = 0;
	virtual bool RemoveFromOnIdle(cIGZSystemService *service) = 0;
	virtual int32_t GetOnIdleInterval() const = 0;
	virtual void SetOnIdleInterval(int32_t idleFrameInterval) = 0;
	virtual void OnTick(uint32_t totalTickFrames) = 0;
	virtual void OnIdle() = 0;
	virtual bool IsTickEnabled() const = 0;
	virtual void ToggleTick(bool toggle) = 0;
	virtual void Quit(int exitCode) = 0;
	virtual void AbortiveQuit(int exitCode) = 0;
	virtual cRZCmdLine_0044C320 *CommandLine() = 0;        // +0x54
};
cIGZFramework *RZGetFramework();                  // 0x008793EC

cIGZCOM *GZCOM();                                 // 0x0090DDF1

// the service pointer of the game code; its destructor is out of line
template <class T, uint32_t iid, uint32_t srvid> class cRZSysServPtrGame
{
public:
	cRZSysServPtrGame()
	{
		service = 0;
		if (cIGZFramework *framework = RZGetFramework())
			framework->GetSystemService(srvid, iid, (void **)&service);
	}
	~cRZSysServPtrGame();                         // 0x004495C0
	operator T *() const { return service; }
	T *operator->() const { return service; }
protected:
	T *service;
};

class cIGZGDriver;
class cIGZDriverUser_0044C320 : public cIGZUnknown { public: virtual void SetGDriver(cIGZGDriver *driver) = 0; };   // interface 0xfac0e219, the name is a guess
struct sGDriverInfo_0044C320
{
	char pad_0x00[0x30];
	bool hardware;                                // +0x30
};
class cIGZGDriver : public cIGZUnknown
{
public:
	SLOT(0x0c) SLOT4(0x1) SLOT4(0x2) SLOT4(0x3) SLOT4(0x4) SLOT4(0x5) SLOT4(0x6) SLOT4(0x7) SLOT4(0x8) SLOT4(0x9) SLOT4(0xa) SLOT4(0xb) SLOT4(0xc) SLOT4(0xd) SLOT4(0xe) SLOT4(0xf)
	virtual void GetDriverInfo(sGDriverInfo_0044C320 &info) = 0;               // +0x100
};
class cIGZGraphicSystem2_0044C320 : public cIGZUnknown
{
public:
	virtual cIGZGDriver *GetGDriver() = 0;        // +0x0c
	virtual int GetGDriverCount() = 0;            // +0x10
	virtual cIGZGDriver *GetGDriverAt(int index) = 0;   // +0x14
	SLOT(0x18)
	virtual void SetGDriver(cIGZGDriver *driver) = 0; // +0x1c
	SLOT4(0x2) SLOT4(0x3) SLOT(0x40) SLOT(0x44)
	virtual void SetDisplayAdjustment(bool enable, float amount) = 0;   // the name is a guess, +0x48
};
struct cGZDisplayMode_0044C320 { int width, height, depth; char pad_0x0c[0x10]; };
class cIGZGraphicSystem : public cIGZUnknown
{
public:
	SLOT(0x0c) SLOT4(0x1) SLOT(0x20) SLOT(0x24)
	virtual void GetDesktopMode(cGZDisplayMode_0044C320 &mode) = 0;            // +0x28
	virtual void GetWindowMode(cGZDisplayMode_0044C320 &mode) = 0;             // +0x2c
	SLOT(0x30) SLOT(0x34)
	virtual cIGZCanvas *GetCanvas() = 0;          // +0x38
};
cIGZGraphicSystem *RZGetGraphicSystem();          // 0x00913C1A

class cIGZMainWindow_0044C320 : public cIGZUnknown
{
public:
	SLOT(0x0c) SLOT4(0x1) SLOT4(0x2) SLOT4(0x3) SLOT4(0x4) SLOT4(0x5) SLOT4(0x6) SLOT4(0x7) SLOT4(0x8) SLOT4(0x9) SLOT4(0xa) SLOT4(0xb) SLOT4(0xc) SLOT4(0xd) SLOT4(0xe) SLOT4(0xf) SLOT4(0x10) SLOT4(0x11) SLOT(0x120) SLOT(0x124)
	virtual void SetCaption(const cIGZString &caption) = 0;           // +0x128
};
class cIGZWinMgr : public cIGZUnknown { public: virtual cIGZMainWindow_0044C320 *GetMainWindow() = 0; };
cIGZWinMgr *RZGetWindowManager_0044C320();                 // 0x00913C46

class cIGZFont;
class cIGZFontSystem_0044C320 : public cIGZUnknown
{
public:
	SLOT(0x0c) SLOT(0x10)
	virtual cIGZFont *GetFont(uint32_t id) = 0;   // +0x14
	virtual bool SetFont(uint32_t id, cIGZFont *font) = 0;            // +0x18
};
cIGZFontSystem_0044C320 *RZGetFontSystem_0044C320();                // 0x00913C72

class cIGZServiceC1085722_0044C320 : public cIGZUnknown
{
public:
	SLOT(0x0c) SLOT(0x10)
	virtual bool AddNotification(cIGZMessageTarget_0044C320 *target, uint32_t type) = 0;   // +0x14
};
cIGZServiceC1085722_0044C320 *RZGetServiceC1085722_0044C320();      // 0x00913B97
class cIGZErrorService_0044C320 : public cIGZUnknown { public: SLOT(0x0c) SLOT(0x10) SLOT(0x14) SLOT(0x18) virtual int GetLastError() = 0; };
cIGZErrorService_0044C320 *RZGetService0054B7D5_0044C320();         // 0x00913D7A

class cRZMessage2Standard_0044C320 : public cIGZUnknown
{
public:
	cRZMessage2Standard_0044C320();                        // 0x009134D6
	static void *operator new(unsigned int size); // 0x009133DA
	UNKNOWN_IMPL
	char data[0x2c - 4];
	SLOT(0x0c) SLOT(0x10)
	virtual void SetType(uint32_t type);       // +0x14
	SLOT(0x18) SLOT(0x1c) SLOT4(0x2)
	virtual void SetVoid1(void *data);         // +0x30
	SLOT(0x34) SLOT(0x38) SLOT(0x3c) SLOT4(0x4) SLOT4(0x5) SLOT4(0x6) SLOT4(0x7) SLOT(0x80)
	virtual void SetIGZUnknown(cIGZUnknown *unknown);              // +0x84
};
class cIGZMessageServer2_0044C320 : public cIGZUnknown
{
public:
	virtual bool MessageSend(cRZMessage2Standard_0044C320 *message) = 0;
	virtual bool MessagePost(cRZMessage2Standard_0044C320 *message, bool pushFront) = 0;
	virtual bool AddNotification(cIGZMessageTarget2_0044C320 *target, uint32_t type) = 0;   // +0x14
};
typedef cRZSysServPtrGame<cIGZMessageServer2_0044C320, 0x652294c7, 0x04fa845b> cMessageServer2Ptr_0044C320;

struct SurfaceFormat_0044C320
{
	int format, bitDepth;
	SurfaceFormat_0044C320(int format);                    // 0x0044A490
};
class cIGZTextureFont_0044C320 : public cIGZUnknown        // interface 0x656ddc26, the name is a guess
{
public:
	SLOT(0x0c) SLOT4(0x1)
	virtual void SetFormat(SurfaceFormat_0044C320 format) = 0;                 // +0x20
};
class cIGZFontService : public cIGZUnknown        // service 0x056b906e, the name is a guess
{
public:
	SLOT(0x0c) SLOT4(0x1) SLOT4(0x2) SLOT4(0x3) SLOT4(0x4) SLOT(0x50)
	virtual bool GetClass(uint32_t clsid, void **outPtr) = 0;         // +0x54
};

struct SC4VideoPreferences_0044C320
{
	bool automatic;                               // +0x00
	char pad_0x01[6];
	bool hardwareDriver;                          // +0x07, the hardware driver was in use
	char pad_0x08[8];
	int width, height, depth;                     // +0x10
};
struct SC4Preferences_0044C320
{
	bool fullScreen;                              // +0x00
	char pad_0x01[0xf0c - 1];
	SC4VideoPreferences_0044C320 video;                    // +0xf0c
};
struct cRenderSwitches_0044C320
{
	char pad_0x00[0x1c];
	bool useSoftwareDriver;                       // +0x1c
	char pad_0x1d[0x43c - 0x1d];
	bool adjustDisplay;                           // +0x43c, the name is a guess
};
struct cRenderSettings_0044C320 { char pad_0x00[0x24c]; float displayAdjustment; };   // +0x24c
class cISC4RenderProperties_0044C320
{
public:
	char pad_0x00[0xc];
	cRenderSwitches_0044C320 *switches;                    // +0x0c
	char pad_0x10[0x24 - 0x10];
	cRenderSettings_0044C320 *settings;                    // +0x24
};
class cIGZPropertySystem_0044C320 : public cIGZUnknown     // class 0x0a1d8285, the name is a guess
{
public:
	virtual void SetRenderProperties(cISC4RenderProperties_0044C320 *properties) = 0;   // +0x0c
	virtual void Init() = 0;                      // +0x10
	SLOT(0x14) SLOT(0x18)
	virtual int GetValue(int id) = 0;             // +0x1c
};
class cInitializable_0044C320 : public cIGZUnknown { public: virtual bool Init() = 0; };   // +0x0c
class cISC4AnimationCoordinator_0044C320 : public cInitializable_0044C320 {};
class cISC4Nation_0044C320 : public cInitializable_0044C320 {};
class cISCStringDetokenizer_0044C320 : public cInitializable_0044C320 {};
class cISLWinLocationSaver_0044C320 : public cInitializable_0044C320 {};
class cIGZGimexFactory_0044C320;
class cISCLua_0044C320 : public cIGZUnknown { public: virtual bool Init(uint32_t libraries) = 0; };   // +0x0c
class cIGZCheatCodeManager_0044C320 : public cIGZUnknown
{
public:
	virtual bool RegisterCheatCode(uint32_t id, const cIGZString &code) = 0;     // +0x0c
	SLOT(0x10)
	virtual bool AddNotification(cIGZMessageTarget_0044C320 *target, uint32_t id) = 0;    // +0x14
};
// the classes created here (each constructor is out of line)
class cGZCheatCodeManager_0044C320 : public cIGZCheatCodeManager_0044C320
{
public:
	cGZCheatCodeManager_0044C320();                        // 0x00921970
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool RegisterCheatCode(uint32_t id, const cIGZString &code);
	virtual void vfn_0x10();
	virtual bool AddNotification(cIGZMessageTarget_0044C320 *target, uint32_t id);
	char data[0x80 - 4];
};
class cISC4GlyphTextureManager_0044C320 : public cIGZUnknown {};
class cSC4GlyphTextureManager_0044C320 : public cISC4GlyphTextureManager_0044C320, public cIGZSystemService
{
public:
	cSC4GlyphTextureManager_0044C320();                    // 0x005D8CA0
	UNKNOWN_IMPL
	virtual uint32_t GetServiceID();
	virtual void SetServiceID(uint32_t id);
	virtual int32_t GetServicePriority();
	virtual bool IsServiceRunning();
	virtual void SetServiceRunning(bool running);
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick(int32_t totalTickFrames);
	virtual bool OnIdle(int32_t totalIdleFrames);
	virtual int32_t GetServiceTickPriority();
	char data[0x4c - 8];
};
class cSCStringDetokenizerDefault_0044C320 : public cISCStringDetokenizer_0044C320
{
public:
	cSCStringDetokenizerDefault_0044C320();                // 0x0044B990
	UNKNOWN_IMPL
	virtual bool Init();
	char data[0x94 - 4];
};
class cSLWinLocationSaver_0044C320 : public cISLWinLocationSaver_0044C320
{
public:
	cSLWinLocationSaver_0044C320();                        // 0x00603C80
	UNKNOWN_IMPL
	virtual bool Init();
	char data[0x1c - 4];
};
class cSC4AnimationCoordinator_0044C320 : public cISC4AnimationCoordinator_0044C320
{
public:
	cSC4AnimationCoordinator_0044C320();                   // 0x0046F8B0
	UNKNOWN_IMPL
	virtual bool Init();
	char data[0xc - 4];
};
class cSC4ToolTipManager_0044C320 : public cIGZUnknown
{
public:
	cSC4ToolTipManager_0044C320();                         // 0x007E9300
	UNKNOWN_IMPL
	virtual void vfn_0x0c();
	virtual void Init(cIGZFont *font, int a, int b);                  // +0x10
	char data[0x40 - 4];
};
class cClass48C1E0_0044C320 : public cIGZUnknown
{
public:
	cClass48C1E0_0044C320();                               // 0x0048C1E0
	UNKNOWN_IMPL
	void Load();                                  // 0x0048C100
	char data[0x14 - 4];
};
class cSC4Nation_0044C320 : public cISC4Nation_0044C320
{
public:
	cSC4Nation_0044C320();                                 // 0x00497670
	UNKNOWN_IMPL
	virtual bool Init();
	char data[0x3c - 4];
};
class cSC4TutorialRegistry_0044C320 { public: void Init(); };                      // 0x004B7720

// cISC4App: the slots up to the last one used here
class cISC4App_0044C320 : public cIGZUnknown
{
public:
	SLOT(0x0c) SLOT4(0x1) SLOT4(0x2) SLOT4(0x3) SLOT(0x40)
	virtual bool SavePreferences() = 0;                                       // +0x44
	virtual void EnableFullGamePauseOnAppFocusLoss(bool enable) = 0;
	virtual void ApplyVideoPreferences(const SC4VideoPreferences_0044C320 &preferences) = 0;   // +0x4c
	virtual void GetAutoVideoPreferences(SC4VideoPreferences_0044C320 &preferences) = 0;       // +0x50
};
class cGZApp_0044C320 : public cIGZSystemService {};

class cSC4App : public cIGZMessageTarget_0044C320, public cIGZMessageTarget2_0044C320, public cIGZWinMessageTarget_0044C320, public cISC4App_0044C320, public cGZApp_0044C320
{
public:
	char pad_0x14[0x4c - 0x14];
	cIGZMainWindow_0044C320 *mainWindow;                   // +0x4c
	char pad_0x50[4];
	cISC4Nation_0044C320 *nation;                          // +0x54
	char pad_0x58[0x1cc - 0x58];
	cSC4TutorialRegistry_0044C320 tutorialRegistry;        // +0x1cc
	char pad_0x1cd[0x314 - 0x1cd];
	cISC4AnimationCoordinator_0044C320 *animationCoordinator;   // +0x314
	cIGZCheatCodeManager_0044C320 *cheatCodeManager;       // +0x318
	cSC4ToolTipManager_0044C320 *toolTipManager;           // +0x31c
	char pad_0x320[0x3b0 - 0x320];
	SC4Preferences_0044C320 *preferences;                  // +0x3b0
	char pad_0x3b4[0x5c0 - 0x3b4];
	cIGZGimexFactory_0044C320 *gimexFactory;               // +0x5c0
	cISCStringDetokenizer_0044C320 *stringDetokenizer;     // +0x5c4
	cISLWinLocationSaver_0044C320 *winLocationSaver;       // +0x5c8
	char pad_0x5cc[0x630 - 0x5cc];
	cISC4RenderProperties_0044C320 *renderProperties;      // +0x630
	cRZAutoRefCount<cIGZPropertySystem_0044C320> propertySystem;   // +0x634
	char pad_0x638[0x658 - 0x638];
	cClass48C1E0_0044C320 *object_0x658;                   // +0x658
	char pad_0x65c[4];
	cSC4GlyphTextureManager_0044C320 *glyphTextureManager; // +0x660
	cRZAutoRefCount<cISCLua_0044C320> luaInterpreter;      // +0x664

	virtual bool WindowSetup();                   // +0x10
	virtual bool WindowShutdown();
	virtual void ReadPreferences();
	virtual bool ReadCommandLine();
	virtual void SetupWinCtrlMgr();               // +0x20
	virtual bool Init();
	bool LoadResources();                         // 0x004572B0, the name is a guess
	void PostSC4AppMessage(uint32_t type, bool post);   // 0x00449BA0
};

extern const char *gGPCheatName_0044C320;                  // 0x00B07EB8 "GP"
extern const char *gCreateExceptionCheatName_0044C320;     // 0x00B07EBC "CreateException"
extern const char *gForceIdleCheatName_0044C320;           // 0x00B07EC0 "ForceIdle"
extern const char *gAppName_0044C320;                      // 0x00B07EC4 "SimCity 4"
// installKey is a function-local static of cSC4App::Init in the original (`static cRZString installKey("...")`
// compiles to the same bytes); its atexit destructor 0x00A7ACF0 is integrated as a separate function, so
// the guard, the object and the destructor are named here.
extern cRZString gInstallKey_0044C320;                     // 0x00B21430
extern unsigned int gInstallKeyGuard_0044C320;             // 0x00B21444
void __cdecl Dtor_00A7ACF0_0044C320();
extern bool g_b07ee0_0044C320;
extern int g_b21420_0044C320;

bool GetRegistryString_0044C320(const cRZString &key, cRZString &value);              // 0x005FAB10
void ShowMessageBox_0044C320(const cIGZString &text, const cIGZString &caption);      // 0x005F8950
bool SetupRendererCallback_0044C320(int unused);           // 0x007C3BB0
void SetRendererGDriver_0044C320(cIGZGDriver *driver);     // 0x007C3810
bool SetupTextureFonts_0044C320();                         // 0x00602290
bool SetupFrameCounter_0044C320();                         // 0x00602540

#pragma code_seg(".text$0044AC30")
static void CheckGDriver_0044C320(cIGZGraphicSystem2_0044C320 *graphicSystem, SC4VideoPreferences_0044C320 &video)
{
	if (graphicSystem)
	{
		sGDriverInfo_0044C320 info;
		graphicSystem->GetGDriver()->GetDriverInfo(info);
		if (info.hardware)
			video.hardwareDriver = true;
		else if (video.hardwareDriver)
		{
			ShowMessageBox_0044C320(cRZString("Could not initialize the hardware driver. Using the software driver instead."), cRZString("SimCity 4"));
			video.hardwareDriver = false;
			video.automatic = true;
		}
	}
}
#pragma code_seg(".text$004497E0")
static void SelectSoftwareGDriver_0044C320(cIGZGraphicSystem2_0044C320 *graphicSystem)
{
	if (graphicSystem)
	{
		sGDriverInfo_0044C320 info;
		graphicSystem->GetGDriver()->GetDriverInfo(info);
		if (info.hardware)
		{
			int count = graphicSystem->GetGDriverCount();
			int i;
			cIGZGDriver *driver;
			for (i = 0; i < count; i++)
			{
				driver = graphicSystem->GetGDriverAt(i);
				driver->GetDriverInfo(info);
				if (!info.hardware)
					break;
			}
			if (i < count && driver != graphicSystem->GetGDriver())
			{
				graphicSystem->SetGDriver(driver);
				cRZSysServPtrGame<cIGZDriverUser_0044C320, 0xfac0e219, 0x1ac0e11a> user;
				if (user)
					user->SetGDriver(driver);
				SetRendererGDriver_0044C320(driver);
			}
		}
	}
}
#pragma code_seg(".text$0044C320")
bool cSC4App::Init()
{
	cIGZFramework *framework = RZGetFramework();
	cIGZWinMgr *windowManager = RZGetWindowManager_0044C320();
	cIGZFontSystem_0044C320 *fontSystem = RZGetFontSystem_0044C320();
	cIGZCanvas *canvas = RZGetGraphicSystem()->GetCanvas();
	cIGZCOM *com = GZCOM();
	cIGZGraphicSystem *graphicSystem = RZGetGraphicSystem();
	cIGZGraphicSystem2_0044C320 *graphicSystem2 = 0;
	cRZCmdLine_0044C320 commandLine(*framework->CommandLine());
	if (!(gInstallKeyGuard_0044C320 & 1))
	{
		gInstallKeyGuard_0044C320 |= 1;
		gInstallKey_0044C320.cRZString::cRZString("HKEY_LOCAL_MACHINE\\SOFTWARE\\Maxis\\SimCity 4\\Install Dir");
		atexit(Dtor_00A7ACF0_0044C320);
	}
	cRZString installDirectory;
	if (!GetRegistryString_0044C320(gInstallKey_0044C320, installDirectory))
		return false;
	if (canvas && canvas->IsInitialized())
	{
		graphicSystem->QueryInterface(0xc47b747c, (void **)&graphicSystem2);
		CheckGDriver_0044C320(graphicSystem2, preferences->video);
		SetupRendererCallback_0044C320(0);
		if (graphicSystem2)
			SetRendererGDriver_0044C320(graphicSystem2->GetGDriver());
		GZCOM()->GetClassObject(0x0a1d8285, 0x0a1d8284, propertySystem.AsPPVoid());
		propertySystem->SetRenderProperties(renderProperties);
		propertySystem->Init();
		if (preferences->video.automatic)
		{
			SC4VideoPreferences_0044C320 &video = preferences->video;
			GetAutoVideoPreferences(video);
			cGZDisplayMode_0044C320 windowMode;
			graphicSystem->GetWindowMode(windowMode);
			cGZDisplayMode_0044C320 desktopMode;
			graphicSystem->GetDesktopMode(desktopMode);
			video.width = windowMode.width;
			video.height = windowMode.height;
			video.depth = desktopMode.depth;
			if (propertySystem->GetValue(13) == 1)
				preferences->fullScreen = false;
			else
				preferences->fullScreen = true;
			preferences->video.automatic = false;
			SavePreferences();
		}
		if (renderProperties->switches->useSoftwareDriver)
			SelectSoftwareGDriver_0044C320(graphicSystem2);
		ApplyVideoPreferences(preferences->video);
		bool adjust = renderProperties->switches->adjustDisplay;
		graphicSystem2->SetDisplayAdjustment(adjust, adjust ? renderProperties->settings->displayAdjustment : 0.0f);
		graphicSystem2->Release();
		graphicSystem2 = 0;

		cMessageServer2Ptr_0044C320 messageServer;
		if (messageServer)
		{
			cRZMessage2Standard_0044C320 *message = new cRZMessage2Standard_0044C320;
			if (message)
				message->AddRef();
			message->SetType(0x28e9397a);
			message->SetVoid1(static_cast<cISC4App_0044C320 *>(this));
			message->SetIGZUnknown(static_cast<cISC4App_0044C320 *>(this));
			messageServer->MessageSend(message);
			message->Release();
		}
		cIGZServiceC1085722_0044C320 *service = RZGetServiceC1085722_0044C320();
		if (service)
			service->AddNotification(this, 0xc7aa61c6);
		if (messageServer)
		{
			messageServer->AddNotification(this, 0xfa0c6390);
			messageServer->AddNotification(this, 0x7a104750);
			messageServer->AddNotification(this, 0xba44eb51);
			messageServer->AddNotification(this, 0x49a780b2);
			messageServer->AddNotification(this, 0xea65224e);
			messageServer->AddNotification(this, 0xcbb5bb45);
			messageServer->AddNotification(this, 0x8bb5bb46);
			messageServer->AddNotification(this, 0xea8ae29a);
			messageServer->AddNotification(this, 0x26d31ec2);
		}
		cheatCodeManager = new cGZCheatCodeManager_0044C320;
		cheatCodeManager->AddRef();
		cheatCodeManager->AddNotification(this, 0);
		cheatCodeManager->RegisterCheatCode(0x2ab5c431, cRZString(gGPCheatName_0044C320));
		cheatCodeManager->RegisterCheatCode(0x2b60e45b, cRZString(gCreateExceptionCheatName_0044C320));
		cheatCodeManager->RegisterCheatCode(0x8b6d4f8d, cRZString(gForceIdleCheatName_0044C320));

		glyphTextureManager = new cSC4GlyphTextureManager_0044C320;
		glyphTextureManager->AddRef();
		glyphTextureManager->Init();
		if (!gimexFactory)
			com->GetClassObject(0xa2ffb5d3, 0x02ffbb60, (void **)&gimexFactory);
		if (!stringDetokenizer)
		{
			if (!com->GetClassObject(0xaa2c8c2a, 0x8a2c3240, (void **)&stringDetokenizer))
			{
				stringDetokenizer = new cSCStringDetokenizerDefault_0044C320;
				stringDetokenizer->AddRef();
			}
		}
		stringDetokenizer->Init();
		if (!luaInterpreter)
			com->GetClassObject(0xea10c4a2, 0xea10c4a2, luaInterpreter.AsPPVoid());
		luaInterpreter->Init(0x7e);
		if (!winLocationSaver)
		{
			if (!com->GetClassObject(0xaa601692, 0xaa6016b1, (void **)&winLocationSaver))
			{
				winLocationSaver = new cSLWinLocationSaver_0044C320;
				winLocationSaver->AddRef();
			}
		}
		winLocationSaver->Init();
		if (!LoadResources())
		{
			g_b07ee0_0044C320 = false;
			g_b21420_0044C320 = RZGetService0054B7D5_0044C320()->GetLastError();
			return false;
		}
		{
			cRZSysServPtrGame<cIGZFontService, 0x656b8efc, 0x056b906e> fontService;
			cRZAutoRefCount<cIGZUnknown> fontClass;
			cRZAutoRefCount<cIGZTextureFont_0044C320> textureFont;
			fontService->GetClass(0x856ddbac, fontClass.AsPPVoid());
			if (fontClass->QueryInterface(0x656ddc26, textureFont.AsPPVoid()))
				textureFont->SetFormat(1);
		}
		if (windowManager)
		{
			mainWindow = windowManager->GetMainWindow();
			if (mainWindow)
				mainWindow->SetCaption(cRZString(gAppName_0044C320));
		}
		if (canvas)
		{
			canvas->SetCaption(cRZString(gAppName_0044C320));
			canvas->ShowWindow();
		}

		animationCoordinator = new cSC4AnimationCoordinator_0044C320;
		animationCoordinator->AddRef();
		SetupTextureFonts_0044C320();
		animationCoordinator->Init();
		SetupWinCtrlMgr();
		fontSystem->SetFont(0xa2cae9df, fontSystem->GetFont(0x68963c4c));
		if (!toolTipManager)
		{
			toolTipManager = new cSC4ToolTipManager_0044C320;
			toolTipManager->AddRef();
			toolTipManager->Init(fontSystem->GetFont(0xa2cae9df), 3, 1);
		}
		object_0x658 = new cClass48C1E0_0044C320;
		object_0x658->AddRef();
		object_0x658->Load();
		WindowSetup();
		tutorialRegistry.Init();
		if (!nation)
		{
			nation = new cSC4Nation_0044C320;
			nation->AddRef();
			nation->Init();
		}
		SetupFrameCounter_0044C320();
		RZGetFramework()->AddToOnIdle(this);
		PostSC4AppMessage(0x28e9397b, false);
		return true;
	}
	preferences->video.hardwareDriver = false;
	preferences->video.automatic = true;
	SavePreferences();
	ShowMessageBox_0044C320(cRZString("SimCity 4 will run with the software driver when next launched."), cRZString("SimCity 4"));
	return false;
}
#pragma code_seg()
