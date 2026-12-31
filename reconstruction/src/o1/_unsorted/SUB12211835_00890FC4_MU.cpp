// flags: o1
// cGZFileSystem_00890FC4::ValidateCDPath (vtable 0x00AC5190 slot 14): checks the CD
// drive found by FindCDDrive_00890FC4 and fills the CD app/data/plug-in paths, from
// Maxis.ini_00890FC4 on the CD or by searching the drive for the application file.
// Declarations as GZFileSystem.cpp; the std::string constructor of cRZString
// is inline here (the original drops the destructor's vptr store on the
// temporaries built with it).
#include <windows.h>
#include <string.h>
#include <string>
#include <list>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZFile.h"
#include "cIGZFramework.h"
#include "cIGZSystemService.h"
#include "cIGZApp.h"

class cRZSystemService_00890FC4 : public cIGZSystemService, public cRZUnknown
{
public:
	cRZSystemService_00890FC4(uint32_t serviceId, int32_t servicePriority);   // 0x0091DE0F
	virtual ~cRZSystemService_00890FC4();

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

class cIGZFileSystem_00890FC4 : public cIGZUnknown
{
public:
	virtual const char *AppDrive_00890FC4() = 0;
	virtual const char *AppDirectory_00890FC4() = 0;
	virtual const char *AppName_00890FC4() = 0;
	virtual const char *AppExtension_00890FC4() = 0;
	virtual const char *DataDirectory_00890FC4() = 0;
	virtual const char *PlugInDirectory_00890FC4() = 0;
	virtual const char *CDAppDrive_00890FC4() = 0;
	virtual const char *CDAppDirectory_00890FC4() = 0;
	virtual const char *CDDataDirectory_00890FC4() = 0;
	virtual const char *CDPlugInDirectory_00890FC4() = 0;
	virtual bool FindCDDrive_00890FC4() = 0;
	virtual void UseCDIniFile_00890FC4(bool) = 0;
	virtual void AllowRecursiveCDSearch_00890FC4(bool) = 0;
	virtual void SetExpectedCDName_00890FC4(const cIGZString &) = 0;
	virtual void SetExpectedCDAppPath_00890FC4(const cIGZString &) = 0;
	virtual bool SetDataDirectory_00890FC4(const cIGZString &) = 0;
	virtual bool SetPluginDirectory_00890FC4(const cIGZString &) = 0;
	virtual void GetPluginDirectoryName_00890FC4(cIGZString &) = 0;
	virtual void SetPluginDirectoryName_00890FC4(const cIGZString &) = 0;
};

class cGZFileSystem_00890FC4;

class cRZIniFile_00890FC4
{
public:
	cRZIniFile_00890FC4(const cRZString &path);   // 0x0091CEE3
	virtual ~cRZIniFile_00890FC4();               // 0x0091CDE3
	virtual const cIGZString &GetPath() const;
	virtual void SetPath(const cRZString &path);
	virtual void *GetFile_00890FC4() const;
	virtual bool SetFile_00890FC4(void *file);
	virtual bool Close();
	virtual bool ReadEntry(const cRZString &section, const cRZString &key, cRZString &value);   // 0x0091CBB3
private:
	char data[0x3c - 4];
};

cIGZFramework *RZGetFramework();   // 0x008793EC

bool __cdecl RZPathDirectory_00890FC4(const cIGZString &path, cIGZString &out);   // 0x0091A847
bool RZGetVolumeName_00890FC4(const cIGZString &path, cIGZString &label);   // 0x00918E00

class cRZDirectory_00890FC4
{
public:
	cRZDirectory_00890FC4(const cRZString &path, bool readDirEntriesImmediately, bool includeCurrentDotDir, bool includeParentDotDir);   // 0x0091BD31
	~cRZDirectory_00890FC4();   // 0x0091B2F7
	void SetNewDirectoryEntryFilter(const cRZString &filter, bool readDirEntriesImmediately);   // 0x0091BCD7
	// adds the full paths of the matching entries under path to out
	bool FindMatchingEntries(const cRZString *path, std::list<cRZString> *out, bool recurse);   // 0x0091BD88
protected:
	char data[0x34];
};

class cGZFileSystem_00890FC4 : public cRZSystemService_00890FC4, public cIGZFileSystem_00890FC4
{
public:
	cGZFileSystem_00890FC4();
	virtual ~cGZFileSystem_00890FC4();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual const char *AppDrive_00890FC4();
	virtual const char *AppDirectory_00890FC4();
	virtual const char *AppName_00890FC4();
	virtual const char *AppExtension_00890FC4();
	virtual const char *DataDirectory_00890FC4();
	virtual const char *PlugInDirectory_00890FC4();
	virtual const char *CDAppDrive_00890FC4();
	virtual const char *CDAppDirectory_00890FC4();
	virtual const char *CDDataDirectory_00890FC4();
	virtual const char *CDPlugInDirectory_00890FC4();
	virtual bool FindCDDrive_00890FC4();
	virtual void UseCDIniFile_00890FC4(bool);
	virtual void AllowRecursiveCDSearch_00890FC4(bool);
	virtual void SetExpectedCDName_00890FC4(const cIGZString &);
	virtual void SetExpectedCDAppPath_00890FC4(const cIGZString &);
	virtual bool SetDataDirectory_00890FC4(const cIGZString &);
	virtual bool SetPluginDirectory_00890FC4(const cIGZString &);
	virtual void GetPluginDirectoryName_00890FC4(cIGZString &);
	virtual void SetPluginDirectoryName_00890FC4(const cIGZString &);
	virtual void SplitAppPath_00890FC4();       // slot 13 (0x00890D3A)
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

#pragma code_seg(".text$00890FC4")
bool cGZFileSystem_00890FC4::ValidateCDPath()
{
	if (cdDrive.empty())
		return false;
	if (useCDIni)
	{
		cRZString iniPath_00890FC4(cdDrive + "Maxis.ini");
		if (cRZFile::FileExists(iniPath_00890FC4))
		{
			cRZString section(RZGetFramework()->Application()->ModuleName());
			cRZString value;
			if (!section.empty())
			{
				cRZIniFile_00890FC4 ini_00890FC4(iniPath_00890FC4);
				if (ini_00890FC4.ReadEntry(section, "App", value))
					cdAppDir = cdDrive + value;
				if (ini_00890FC4.ReadEntry(section, "Data", value))
					cdDataDir = cdDrive + value;
				if (ini_00890FC4.ReadEntry(section, "PlugIn", value))
					cdPlugDir = cdDrive + value;
				return true;
			}
		}
	}
	else if (recursiveCD)
	{
		cRZDirectory_00890FC4 dir(cdDrive, false, false, false);
		if (expCDName.size() != 0 || expCDApp.size() != 0)
		{
			bool ok = true;
			cRZString volume;
			if (expCDName.size() != 0 && (!RZGetVolumeName_00890FC4(cdDrive, volume) || _stricmp(volume.ToChar(), expCDName.ToChar()) != 0))
				ok = false;
			else if (expCDApp.size() != 0)
			{
				cRZString appPath_00890FC4(cdDrive + expCDApp);
				if (cRZFile::FileExists(appPath_00890FC4))
				{
					RZPathDirectory_00890FC4(appPath_00890FC4, cdAppDir);
					cdDataDir = cdAppDir;
					cdPlugDir = cdAppDir;
				}
				else
					ok = false;
			}
			return ok;
		}
		else
		{
			cRZString appFile_00890FC4(appName + appExt);
			std::list<cRZString> found;
			dir.SetNewDirectoryEntryFilter(appFile_00890FC4, false);
			if (dir.FindMatchingEntries(&cdDrive, &found, true) && !found.empty())
			{
				RZPathDirectory_00890FC4(found.front(), cdAppDir);
				cdDataDir = DataDirectory_00890FC4();
				cdPlugDir = PlugInDirectory_00890FC4();
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.5
