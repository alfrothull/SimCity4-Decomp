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

bool __cdecl RZIsValidDirectory(const cRZString &path);   // 0x0091B6CA

class cGZFileSystem;

extern const char *gDefaultPlugName;   // 0x00B13430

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

#pragma code_seg(".text$008907AA")
cGZFileSystem::cGZFileSystem() : cRZSystemService(0x2073215D, 0x1E8480), dataDone(false), plugDone(false), appSplit(false), plugName(gDefaultPlugName), cdValid(false), useCDIni(false), recursiveCD(false)
{
}

#pragma code_seg(".text$008908EF")
cGZFileSystem::~cGZFileSystem()
{
}

#pragma code_seg(".text$0089068A")
bool cGZFileSystem::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0xE0203660)
	{
		*outPtr = static_cast<cIGZFileSystem *>(this);
		AddRef();
		return true;
	}
	return cRZSystemService::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$008906B4")
const char *cGZFileSystem::AppDrive()
{
	if (!appSplit)
	{
		SplitAppPath();
		appSplit = true;
	}
	return appDrive.std::string::c_str();
}

#pragma code_seg(".text$008906CE")
const char *cGZFileSystem::AppDirectory()
{
	if (!appSplit)
	{
		SplitAppPath();
		appSplit = true;
	}
	return appDir.std::string::c_str();
}

#pragma code_seg(".text$008906E8")
const char *cGZFileSystem::AppName()
{
	if (!appSplit)
	{
		SplitAppPath();
		appSplit = true;
	}
	return appName.std::string::c_str();
}

#pragma code_seg(".text$00890702")
const char *cGZFileSystem::AppExtension()
{
	if (!appSplit)
	{
		SplitAppPath();
		appSplit = true;
	}
	return appExt.std::string::c_str();
}

#pragma code_seg(".text$0089071C")
const char *cGZFileSystem::CDAppDrive()
{
	if (!cdValid)
	{
		if (!appSplit)
			SplitAppPath();
		if (!dataDone)
			DataDirectory();
		if (!plugDone)
			PlugInDirectory();
		FindCDDrive();
	}
	return cdDrive.std::string::c_str();
}

#pragma code_seg(".text$0089075F")
const char *cGZFileSystem::CDAppDirectory()
{
	if (!cdValid)
		CDAppDrive();
	return cdAppDir.std::string::c_str();
}

#pragma code_seg(".text$00890778")
const char *cGZFileSystem::CDDataDirectory()
{
	if (!cdValid)
		CDAppDrive();
	return cdDataDir.std::string::c_str();
}

#pragma code_seg(".text$00890791")
const char *cGZFileSystem::CDPlugInDirectory()
{
	if (!cdValid)
		CDAppDrive();
	return cdPlugDir.std::string::c_str();
}

#pragma code_seg(".text$00890880")
void cGZFileSystem::UseCDIniFile(bool b)
{
	useCDIni = b;
}

#pragma code_seg(".text$0089088D")
void cGZFileSystem::AllowRecursiveCDSearch(bool b)
{
	recursiveCD = b;
}

#pragma code_seg(".text$0089089A")
void cGZFileSystem::SetExpectedCDName(const cIGZString &s)
{
	((cIGZString &)expCDName) = s;
}

#pragma code_seg(".text$008908A5")
void cGZFileSystem::SetExpectedCDAppPath(const cIGZString &s)
{
	((cIGZString &)expCDApp) = s;
}

#pragma code_seg(".text$008908B0")
void cGZFileSystem::SetPluginDirectoryName(const cIGZString &s)
{
	((cIGZString &)plugName) = s;
}

#pragma code_seg(".text$008908D3")
void cGZFileSystem::GetPluginDirectoryName(cIGZString &out)
{
	out.FromChar(plugName.std::string::c_str(), plugName.std::string::size());
}

#pragma code_seg(".text$008909AA")
bool cGZFileSystem::SetDataDirectory(const cIGZString &s)
{
	uint32_t n = s.Strlen();
	const char *p = s.Data();
	dataDir.assign(p, p + n);
	if (RZIsValidDirectory(dataDir))
	{
		dataDone = true;
		return true;
	}
	return false;
}

#pragma code_seg(".text$008909EE")
bool cGZFileSystem::SetPluginDirectory(const cIGZString &s)
{
	uint32_t n = s.Strlen();
	const char *p = s.Data();
	plugDir.assign(p, p + n);
	if (RZIsValidDirectory(plugDir))
	{
		plugDone = true;
		return true;
	}
	return false;
}


#pragma code_seg(".text$00890E98")
bool cGZFileSystem::FindCDDrive()
{
	bool found = false;
	int n = GetLogicalDriveStringsA(0, 0);
	if (n > 0)
	{
		char *buf = new char[n + 2];
		if (buf)
		{
			GetLogicalDriveStringsA(n + 1, buf);
			int i = 0;
			int len = n - 1;
			for (; i < len; i++)
			{
				char *p = buf + i;
				if (*p < 'a')
					*p += 0x20;
				UINT type = GetDriveTypeA(p);
				if (type == DRIVE_CDROM || (*p >= 'c' && type == DRIVE_REMOVABLE))
				{
					cdDrive = p;
					if (ValidateCDPath())
					{
						found = true;
						break;
					}
				}
				while (i < len && buf[i] != 0)
					i++;
			}
			delete[] buf;
			if (found)
				goto done;
		}
	}
	cdDrive = appDrive;
	cdAppDir = appDir;
	cdDataDir = dataDir;
	cdPlugDir = plugDir;
done:
	cdValid = true;
	return found;
}
#pragma code_seg()
