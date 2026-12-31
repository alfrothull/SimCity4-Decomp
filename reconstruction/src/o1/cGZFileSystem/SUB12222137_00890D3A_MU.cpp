// flags: o1
// cGZFileSystem_00890D3A (the Mac symbols name it; cIGZFileSystem, service 0x2073215D,
// vtables 0x00AC5190 / 0x00AC5178 / 0x00AC5120). A system service that also
// implements cIGZFileSystem at +0x1C. The cIGZFileSystem methods are compiled
// with `this` = that +0x1C sub-object (no adjustor thunks), so they are
// members of a view class (cFSView) that holds the interface data; the
// service's own methods are in cGZFileSystem_00890D3A.
#include <windows.h>
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZString.h"
#include "cIGZFileSystem.h"
#include "cIGZSystemService.h"

class cRZSystemService_00890D3A : public cIGZSystemService, public cRZUnknown
{
public:
	cRZSystemService_00890D3A(uint32_t serviceId, int32_t servicePriority);   // 0x0091DE0F
	virtual ~cRZSystemService_00890D3A();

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

class cGZFileSystem_00890D3A;

void RZGetAppPath_00890D3A(char *buf, uint32_t size);   // 0x00912513
void RZSplitFileName_00890D3A(const char *path, char *drive, char *dir, char *name, char *ext);   // 0x00917BCB
bool RZIsPathSeparator_00890D3A(char c);   // 0x005F8FE0

class cGZFileSystem_00890D3A : public cRZSystemService_00890D3A, public cIGZFileSystem
{
public:
	cGZFileSystem_00890D3A();
	virtual ~cGZFileSystem_00890D3A();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual const char *AppDrive_00890D3A();
	virtual const char *AppDirectory_00890D3A();
	virtual const char *AppName_00890D3A();
	virtual const char *AppExtension_00890D3A();
	virtual const char *DataDirectory_00890D3A();
	virtual const char *PlugInDirectory_00890D3A();
	virtual const char *CDAppDrive_00890D3A();
	virtual const char *CDAppDirectory_00890D3A();
	virtual const char *CDDataDirectory_00890D3A();
	virtual const char *CDPlugInDirectory_00890D3A();
	virtual bool FindCDDrive_00890D3A();
	virtual void UseCDIniFile_00890D3A(bool);
	virtual void AllowRecursiveCDSearch_00890D3A(bool);
	virtual void SetExpectedCDName_00890D3A(const cIGZString &);
	virtual void SetExpectedCDAppPath_00890D3A(const cIGZString &);
	virtual bool SetDataDirectory_00890D3A(const cIGZString &);
	virtual bool SetPluginDirectory_00890D3A(const cIGZString &);
	virtual void GetPluginDirectoryName_00890D3A(cIGZString &);
	virtual void SetPluginDirectoryName_00890D3A(const cIGZString &);
	virtual void SplitAppPath();       // slot 13 (0x00890D3A)
	virtual bool ValidateCDPath_00890D3A();     // slot 14 (0x00890FC4)

	bool dataDone;           // +0x04
	bool plugDone;           // +0x05
	bool appSplit;           // +0x06
	cRZString appDrive;      // +0x08
	cRZString appDir;        // +0x1C
	cRZString appName;       // +0x30
	cRZString appExt;        // +0x44
	cRZString dataDir;       // +0x58
	cRZString plugDir;       // +0x6C
	cRZString plugName;      // +0x80
	bool cdValid;            // +0x94
	cRZString cdDrive;       // +0x98
	cRZString cdAppDir;      // +0xAC
	cRZString cdDataDir;     // +0xC0
	cRZString cdPlugDir;     // +0xD4
	cRZString expCDName;     // +0xE8
	cRZString expCDApp;      // +0xFC
	bool useCDIni;           // +0x110
	bool recursiveCD;        // +0x111
};

#pragma code_seg(".text$00890D3A")
void cGZFileSystem_00890D3A::SplitAppPath()
{
	char drive[4];
	char dir[256];
	char ext[256];
	char name[256];
	char path[264];
	RZGetAppPath_00890D3A(path, 260);
	RZSplitFileName_00890D3A(path, drive, dir, name, ext);
	appDrive = drive;
	if (!RZIsPathSeparator_00890D3A(appDrive[appDrive.size() - 1]))
		appDrive.push_back(0x5c);
	appDir = cRZString(drive) + dir;
	appName = name;
	appExt = ext;
	appSplit = true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
