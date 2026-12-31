// flags: o1
// cGZFileSystem (the Mac symbols name it; cIGZFileSystem, service 0x2073215D,
// vtables 0x00AC5190 / 0x00AC5178 / 0x00AC5120). A system service that also
// implements cIGZFileSystem at +0x1C. The cIGZFileSystem methods are compiled
// with `this` = that +0x1C sub-object (no adjustor thunks), so they are
// members of a view class (cFSView) that holds the interface data; the
// service's own methods are in cGZFileSystem.
#include <windows.h>
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZString.h"
#include "cIGZFileSystem.h"
#include "cIGZSystemService.h"

class cRZSystemService : public cIGZSystemService, public cRZUnknown
{
public:
	cRZSystemService(uint32_t serviceId, int32_t servicePriority);   // 0x0091DE0F
	virtual ~cRZSystemService();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual uint32_t GetServiceID();
	virtual void SetServiceID(uint32_t id);
	virtual int32_t GetServicePriority();
	virtual bool IsServiceRunning();
	virtual void SetServiceRunning(bool running);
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

class cGZFileSystem;
bool __cdecl RZMakeFullPath(cRZString *out, const cRZString *path, const char *base);   // 0x00919738

class cRZIniFile
{
public:
	cRZIniFile(const cRZString &path);   // 0x0091CEE3
	virtual ~cRZIniFile();               // 0x0091CDE3
	virtual const cIGZString &GetPath() const;
	virtual void SetPath(const cRZString &path);
	virtual void *GetFile() const;
	virtual bool SetFile(void *file);
	virtual bool Close();
	virtual bool ReadEntry(const cRZString &section, const cRZString &key, cRZString &value);   // 0x0091CBB3
private:
	char data[0x3c - 4];
};

class cGZFileSystem : public cRZSystemService, public cIGZFileSystem
{
public:
	cGZFileSystem();
	virtual ~cGZFileSystem();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual const char *AppDrive();
	virtual const char *AppDirectory();
	virtual const char *AppName();
	virtual const char *AppExtension();
	virtual const char *DataDirectory();
	virtual const char *PlugInDirectory();
	virtual const char *CDAppDrive();
	virtual const char *CDAppDirectory();
	virtual const char *CDDataDirectory();
	virtual const char *CDPlugInDirectory();
	virtual bool FindCDDrive();
	virtual void UseCDIniFile(bool);
	virtual void AllowRecursiveCDSearch(bool);
	virtual void SetExpectedCDName(const cIGZString &);
	virtual void SetExpectedCDAppPath(const cIGZString &);
	virtual bool SetDataDirectory(const cIGZString &);
	virtual bool SetPluginDirectory(const cIGZString &);
	virtual void GetPluginDirectoryName(cIGZString &);
	virtual void SetPluginDirectoryName(const cIGZString &);
	virtual void SplitAppPath();       // slot 13 (0x00890D3A)
	virtual bool ValidateCDPath();     // slot 14 (0x00890FC4)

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

#pragma code_seg(".text$00890B8D")
const char *cGZFileSystem::PlugInDirectory()
{
	if (!plugDone)
	{
		cRZString base(AppDirectory());
		cRZString path(cRZString(AppDirectory()) + cRZString(AppName()) + ".ini");
		cRZIniFile ini(path);
		ini.ReadEntry("Directories", "PlugIn", plugDir);
		if (plugDir.empty())
		{
			plugDir = base;
			plugDir.append(plugName);
			plugDir.push_back(0x5c);
		}
		else
			RZMakeFullPath(&plugDir, &plugDir, (const char *)&base);
		plugDone = true;
	}
	return plugDir.std::string::c_str();
}
#pragma code_seg()
