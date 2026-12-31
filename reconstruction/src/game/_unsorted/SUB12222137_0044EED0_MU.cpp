// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include <stdio.h>
#include <stdlib.h>
#include "cRZString.h"
#include "cIGZCmdLine.h"
#include "cIGZFramework.h"
#include "cIGZMessageTarget.h"

cIGZFramework *RZGetFramework();   // 0x008793EC

class cRZCrashReporter_0044EED0
{
public:
	bool SetHooked(bool hooked);                 // 0x0091DF5C
	void SetOption(uint32_t index, bool value);  // 0x0091DEFE
private:
	char pad_0x000[0x130];
};
class cISC4DrawOptions_0044EED0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0044EED0(); virtual void vfn_0x10_0044EED0(); virtual void vfn_0x14_0044EED0(); virtual void vfn_0x18_0044EED0();
	virtual void vfn_0x1C_0044EED0(); virtual void vfn_0x20_0044EED0();
	virtual void SetOption(int option, bool enabled);   // +0x24
};

struct cSC4Preferences_0044EED0
{
	char pad_0x000[4];
	bool soundEnabled;            // +0x004
	char pad_0x005[0x10 - 5];
	int musicEnabled;             // +0x010
	char pad_0x014[0x69 - 0x14];
	bool soundEffectsEnabled;     // +0x069
	char pad_0x06A[0x470 - 0x6A];
	float simulatorSpeed;         // +0x470
	char pad_0x474[0x498 - 0x474];
	bool rddEnabled;              // +0x498
	char pad_0x499[0x4A4 - 0x499];
	bool showPerformance;         // +0x4A4
	char pad_0x4A5[0x4AC - 0x4A5];
	char languageName[0x43];      // +0x4AC, the command line accepts 63 characters
	bool imeEnabled;              // +0x4EF
	char pad_0x4F0[0xF17 - 0x4F0];
	bool fullScreen;              // +0xF17
	char pad_0xF18[4];
	uint32_t screenWidth;         // +0xF1C
	uint32_t screenHeight;        // +0xF20
	uint32_t screenDepth;         // +0xF24
};

uint32_t RZHexToULong_0044EED0(const char *text);             // 0x0090FCEF
float RZStringToFloat_0044EED0(const char *text);             // 0x00910991
bool RZIsFullPathString_0044EED0(const cRZString *path);     // 0x009186E7
void SC4SetProcessorCount_0044EED0(int count);                // 0x005F8CD0
extern "C" __declspec(dllimport) void *__stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall SetPriorityClass_0044EED0(void *process, unsigned long priorityClass);

class cSC4App_0044EED0 : public cIGZMessageTarget
{
public:
	virtual bool WindowSetup_0044EED0();         // +0x10
	virtual bool WindowShutdown_0044EED0();      // +0x14
	virtual bool ReadPreferences_0044EED0();     // +0x18
	virtual void ReadCommandLine();     // +0x1C
	void FixScreenResolution_0044EED0(uint32_t &width, uint32_t &height);   // 0x0044CD70
private:
	char pad_0x004[0xA0 - 4];
	cRZString mInstallDirectory;        // +0x0A0
	char pad_0x0B4[0x118 - 0xB4];
	cRZString mUserDirectory;           // +0x118
	char pad_0x12C[0x1E8 - 0x12C];
	cRZCrashReporter_0044EED0 mCrashReporter;    // +0x1E8
	char pad_0x318[0x3B0 - 0x318];
	cSC4Preferences_0044EED0 *mpPreferences;     // +0x3B0
	char pad_0x3B4[0x630 - 0x3B4];
	cISC4DrawOptions_0044EED0 *mpDrawOptions;    // +0x630
	char pad_0x634[0x65C - 0x634];
	uint32_t mDriverID;                 // +0x65C
};

#pragma code_seg(".text$0044EED0")
void cSC4App_0044EED0::ReadCommandLine()
{
	cIGZCmdLine *commandLine = RZGetFramework()->CommandLine();
	cRZString option;
	cRZString alternateOption;
	cRZString value;

	if (commandLine->IsSwitchPresent(cRZString("ExceptionHandling"), value, true))
	{
		value.MakeLower();
		if (value == "off" || value == "disabled")
			mCrashReporter.SetHooked(false);
		if (value == "on" || value == "enabled")
			mCrashReporter.SetHooked(true);
		if (value == "verbose")
		{
			mCrashReporter.SetHooked(true);
			mCrashReporter.SetOption(6, true);
		}
	}
	if (commandLine->IsSwitchPresent(cRZString("IME"), value, true))
	{
		value.MakeLower();
		if (value == "off" || value == "disabled")
			mpPreferences->imeEnabled = false;
		if (value == "on" || value == "enabled")
			mpPreferences->imeEnabled = true;
	}
	if (commandLine->IsSwitchPresent('r', value, true))
	{
		uint32_t width = mpPreferences->screenWidth;
		uint32_t height = mpPreferences->screenHeight;
		uint32_t depth = mpPreferences->screenDepth;
		sscanf(value.c_str(), "%ux%ux%u", &width, &height, &depth);
		if (width == 0 || height == 0)
		{
			width = mpPreferences->screenWidth;
			height = mpPreferences->screenHeight;
		}
		FixScreenResolution_0044EED0(width, height);
		if (depth == 0)
			depth = mpPreferences->screenDepth;
		mpPreferences->screenWidth = width;
		mpPreferences->screenHeight = height;
		mpPreferences->screenDepth = depth;
	}
	if (commandLine->GetIndexOfSwitch(cRZString("f"), 0) >= 0)
		mpPreferences->fullScreen = true;
	if (commandLine->GetIndexOfSwitch(cRZString("w"), 0) >= 0)
		mpPreferences->fullScreen = false;
	if (commandLine->IsSwitchPresent(cRZString("g"), value, true))
	{
		if (value.size() != 0 && (value[0] == 'p' || value[0] == 'P'))
			mpPreferences->showPerformance = true;
	}

	mDriverID = 0;
	if (commandLine->IsSwitchPresent(cRZString("d"), value, true))
	{
		value.MakeLower();
		if (value.find("opengl") < value.size())
			mDriverID = 0xc4554841;
		else if (value.find("soft") < value.size())
			mDriverID = 0x7aca35c6;
		else if (value.find("dx") < value.size())
			mDriverID = 0xbadb6906;
		else if (value.find("directx") < value.size())
			mDriverID = 0xbadb6906;
		else
			mDriverID = RZHexToULong_0044EED0(value.c_str());
	}
	if (commandLine->IsSwitchPresent(cRZString("l"), value, true))
	{
		if (value.size() != 0 && value[0] == ':')
		{
			value.erase(0, 1);
			if (value.size() != 0 && value[0] == '"')
				value.erase(0, 1);
			if (value.size() != 0 && value[value.size() - 1] == '"')
				value.resize(value.size() - 1);
		}
		if (value.size() >= 0x40)
			value.resize(0x3f);
		strcpy(mpPreferences->languageName, value.c_str());
	}

	option = "audio";
	alternateOption = "sound";
	if (commandLine->IsSwitchPresent(option, value, true) || commandLine->IsSwitchPresent(alternateOption, value, true))
	{
		value.MakeLower();
		if (value == "off" || value == "disabled")
		{
			mpPreferences->soundEnabled = false;
			mpPreferences->soundEffectsEnabled = false;
		}
		else if (value == "on" || value == "enabled")
		{
			mpPreferences->soundEnabled = true;
			mpPreferences->soundEffectsEnabled = true;
		}
	}
	option = "radio";
	alternateOption = "music";
	if (commandLine->IsSwitchPresent(option, value, true) || commandLine->IsSwitchPresent(alternateOption, value, true))
	{
		value.MakeLower();
		if (value == "off" || value == "disabled")
			mpPreferences->musicEnabled = 0;
		else if (value == "on" || value == "enabled")
			mpPreferences->musicEnabled = 1;
	}
	option = "sim";
	if (commandLine->IsSwitchPresent(option, value, true))
		mpPreferences->simulatorSpeed = RZStringToFloat_0044EED0(value.c_str());
	option = "RDD";
	if (commandLine->IsSwitchPresent(option, value, true))
	{
		value.MakeLower();
		if (value == "off" || value == "disabled")
			mpPreferences->rddEnabled = false;
		else if (value == "on" || value == "enabled")
			mpPreferences->rddEnabled = true;
	}
	option = "UserDir";
	if (commandLine->IsSwitchPresent(option, value, true))
	{
		cRZString lowerValue_0044EED0(value);
		lowerValue_0044EED0.MakeLower();
		if (lowerValue_0044EED0 == "off" || lowerValue_0044EED0 == "disabled")
			mUserDirectory = mInstallDirectory;
		else if (RZIsFullPathString_0044EED0(&value))
			mUserDirectory = value;
	}
	option = "CPUCount";
	if (commandLine->IsSwitchPresent(option, value, true))
		SC4SetProcessorCount_0044EED0(atoi(value.c_str()));
	option = "CPUPriority";
	if (commandLine->IsSwitchPresent(option, value, true))
	{
		value.MakeLower();
		if (value == "low")
			SetPriorityClass_0044EED0(GetCurrentProcess(), 0x40);
	}
	option = "AutoZoomChange";
	if (commandLine->IsSwitchPresent(option, value, true))
	{
		value.MakeLower();
		if (value == "off" || value == "disabled")
			mpDrawOptions->SetOption(0x25, false);
		else if (value == "on" || value == "enabled")
			mpDrawOptions->SetOption(0x25, true);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
