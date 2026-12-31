#ifndef SC4_CIGZFILESYSTEM_H
#define SC4_CIGZFILESYSTEM_H
// cIGZFileSystem: 22 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZString;

class cIGZFileSystem : public cIGZUnknown
{
public:
	virtual const char *AppDrive() = 0;   // slot 3
	virtual const char *AppDirectory() = 0;
	virtual const char *AppName() = 0;
	virtual const char *AppExtension() = 0;
	virtual const char *DataDirectory() = 0;
	virtual const char *PlugInDirectory() = 0;
	virtual const char *CDAppDrive() = 0;
	virtual const char *CDAppDirectory() = 0;   // slot 10
	virtual const char *CDDataDirectory() = 0;
	virtual const char *CDPlugInDirectory() = 0;
	virtual bool FindCDDrive() = 0;
	virtual void UseCDIniFile(bool) = 0;
	virtual void AllowRecursiveCDSearch(bool) = 0;
	virtual void SetExpectedCDName(const cIGZString &) = 0;
	virtual void SetExpectedCDAppPath(const cIGZString &) = 0;
	virtual bool SetDataDirectory(const cIGZString &) = 0;
	virtual bool SetPluginDirectory(const cIGZString &) = 0;
	virtual void GetPluginDirectoryName(cIGZString &) = 0;   // slot 20
	virtual void SetPluginDirectoryName(const cIGZString &) = 0;
};

#endif
