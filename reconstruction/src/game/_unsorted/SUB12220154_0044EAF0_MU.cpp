#include <map>
#include <vector>

#include <ctype.h>
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cIGZCOM.h"

class cRZIniFile_0044EAF0                                                 // 0x3C bytes
{
public:
	cRZIniFile_0044EAF0(const cRZString &path);                           // 0x91CEE3
	~cRZIniFile_0044EAF0();                                               // 0x91CDE3
	bool GetString(const cRZString &section, const cRZString &key, cRZString &value);   // 0x91CBB3
	char pad_0x00[0x3c];
};
cIGZCOM *RZGetFrameworkCOM_0044EAF0();                                    // 0x90DDF1
bool FileExists(const cIGZString &path);                         // 0x919E96
bool RZPathStem_0044EAF0(const cIGZString &path, cIGZString &stem, bool withExtension);   // 0x91A93D
bool RZPathDirectory_0044EAF0(const cIGZString &path, cIGZString &directory);             // 0x91A847
class cSC4App_0044EAF0
{
public:
	bool AddDynamicLibraryByPath(const cIGZString &path, bool ignoreSettings);
};
#pragma code_seg(".text$0044EAF0")
bool cSC4App_0044EAF0::AddDynamicLibraryByPath(const cIGZString &path, bool ignoreSettings)
{
	bool result = false;
	cIGZCOM *com = RZGetFrameworkCOM_0044EAF0();
	if (com)
	{
		if (FileExists(path))
		{
			bool enabled = true;
			if (!ignoreSettings)
			{
				cRZString name;
				RZPathStem_0044EAF0(path, name, false);
				name += ".ini";
				cRZString directory;
				RZPathDirectory_0044EAF0(path, directory);
				cRZString iniPath_0044EAF0(static_cast<const std::string &>(directory) + static_cast<const std::string &>(name));
				if (FileExists(iniPath_0044EAF0))
				{
					cRZIniFile_0044EAF0 settings(iniPath_0044EAF0);
					cRZString value;
					result = settings.GetString(cRZString("Admin"), cRZString("Enabled"), value);
					if (result)
					{
						cRZString disabled("false");
						if (value.IsEqual(&disabled, false) || static_cast<const std::string &>(value) == "0")
							enabled = false;
					}
				}
			}
			if (enabled)
				result = com->AddLibrary(path);
			else
				result = false;
		}
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
