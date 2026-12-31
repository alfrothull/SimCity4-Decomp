#include <string>
#include <map>
#include "gzcom.h"

#include <vector>
#include <stdio.h>
#include "cIGZVariant.h"
#include "cRZString.h"
#include "cIGZPersistDBSerialRecord.h"
#include "cIGZPersistResource.h"
#pragma function(sprintf)

class cSCResExemplarCohortFactory_00680320
{
public:
	void *vtable;
	char pad_0x04[0xc];                                         // TODO(layout)
	bool textMode;                                              // +0x10
	bool namesLoaded;                                           // +0x11
	bool GetPropertyReadableName(uint32_t id, cRZString *name); // 0x00680320
	bool SerialWrite_00680320(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record);
};
bool RZSplitString_00680320(const char *text, uint32_t length, char separator, cRZString *fields, uint32_t *count);   // 0x00910BD3
class cRZIniFile_00680320
{
public:
	cRZIniFile_00680320(const cRZString &path);                          // 0x0091CEE3
	~cRZIniFile_00680320();                                              // 0x0091CDE3
	bool EnumEntries(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context);   // 0x0091D91C
	char pad_0x00[0x3c];                                        // TODO(layout)
};
extern cRZString gCohortPropertyIniPath_00680320;                        // 0x00B47AA0
extern std::map<uint32_t, cRZString> gCohortPropertyNames_00680320;      // 0x00B47AB4, property id -> "name,..."
void CohortPropertyNameCallback_00680320(cRZString *key, cRZString *value, void *context);   // 0x0067FE00
static const char kBinaryExemplarTag[8] = { 'E', 'Q', 'Z', 'B', '1', '#', '#', '#' };   // 0xAAF390, no terminator

#pragma code_seg(".text$00680320")
bool cSCResExemplarCohortFactory_00680320::GetPropertyReadableName(uint32_t id, cRZString *name)
{
	if (!namesLoaded && !gCohortPropertyIniPath_00680320.empty())
	{
		cRZIniFile_00680320 ini_00680320(gCohortPropertyIniPath_00680320);
		ini_00680320.EnumEntries(cRZString("Properties"), CohortPropertyNameCallback_00680320, this);
		namesLoaded = true;
	}
	std::map<uint32_t, cRZString>::iterator it = gCohortPropertyNames_00680320.find(id);
	if (it != gCohortPropertyNames_00680320.end())
	{
		cRZString fields[6];
		uint32_t count = 6;
		RZSplitString_00680320((*it).second.data(), (*it).second.size(), ',', fields, &count);
		if (count >= 5)
		{
			*name = fields[4];
			return true;
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
