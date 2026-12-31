// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include <vector>
#include "cRZString.h"
#include "cIGZCheatCodeManager.h"
#include "cIGZCmdLine.h"
#include "cIGZFramework.h"
#include "cIGZLanguageManager.h"
#include "cISC4App.h"
#include "cISC4City.h"
#include "cISC4Simulator.h"
class cRZCmdLine_0044CE40 : public cIGZCmdLine
{
public:
	cRZCmdLine_0044CE40(const cIGZCmdLine &src);   // 0x00914A30
	virtual ~cRZCmdLine_0044CE40();                // 0x00419490
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t argc() const;
	virtual const char *const argv(int32_t index) const;
	virtual bool GetCommandLineText(cIGZString &value) const;
	virtual int Find(const cIGZString &searchTerm, bool caseSensitive) const;
	virtual int32_t FindSubString(const cIGZString &value, bool caseSensitive) const;
	virtual bool IsSwitchPresent(char option, cIGZString &valueOut, bool unknown) const;
	virtual int32_t GetIndexOfSwitch(char argument, int32_t startIndex) const;
	virtual bool IsSwitchPresent(const cIGZString &searchTerm) const;
	virtual bool IsSwitchPresent(const cIGZString &searchTerm, cIGZString &valueOut, bool unknown) const;
	virtual int32_t GetIndexOfSwitch(const cIGZString &argument, int32_t startIndex) const;
	virtual bool InsertArgument(const cIGZString &argument, int32_t index);
	virtual bool EraseArgument(int index);
	virtual const cRZString &operator[](int index) const;
private:
	uint32_t refCount;
	std::vector<cRZString> arguments;
	cRZString fullText;
	cRZString emptyStr;
};
cIGZFramework *RZGetFramework();   // 0x008793EC

cIGZLanguageManager *RZGetLanguageManager_0044CE40();                       // 0x00913D7A
bool SC4GetSystemLanguage_0044CE40(uint32_t *language, uint32_t *region);   // 0x005FAEF0

class cIGZCursorTypeControl_0044CE40 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0044CE40(); virtual void vfn_0x10_0044CE40(); virtual void vfn_0x14_0044CE40(); virtual void vfn_0x18_0044CE40(); virtual void vfn_0x1C_0044CE40();
	virtual void SetCursorType(uint32_t type);   // +0x20
};
struct sDisplayMode_0044CE40
{
	uint32_t width, height, depth;
	char pad_0x0C[0x10];
	sDisplayMode_0044CE40() {}
	sDisplayMode_0044CE40(uint32_t w, uint32_t h, uint32_t d) : width(w), height(h), depth(d) {}
};
class cIGZGraphicSystem : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0044CE40(); virtual void vfn_0x10_0044CE40(); virtual void vfn_0x14_0044CE40(); virtual void vfn_0x18_0044CE40(); virtual void vfn_0x1C_0044CE40(); virtual void vfn_0x20_0044CE40();
	virtual void vfn_0x24_0044CE40();
	virtual void GetScreenMetrics(sDisplayMode_0044CE40 &mode);   // +0x28
	virtual void vfn_0x2C_0044CE40(); virtual void vfn_0x30_0044CE40(); virtual void vfn_0x34_0044CE40(); virtual void vfn_0x38_0044CE40(); virtual void vfn_0x3C_0044CE40(); virtual void vfn_0x40_0044CE40();
	virtual void vfn_0x44_0044CE40(); virtual void vfn_0x48_0044CE40(); virtual void vfn_0x4C_0044CE40(); virtual void vfn_0x50_0044CE40(); virtual void vfn_0x54_0044CE40(); virtual void vfn_0x58_0044CE40();
	virtual void vfn_0x5C_0044CE40(); virtual void vfn_0x60_0044CE40(); virtual void vfn_0x64_0044CE40(); virtual void vfn_0x68_0044CE40(); virtual void vfn_0x6C_0044CE40(); virtual void vfn_0x70_0044CE40();
	virtual void vfn_0x74_0044CE40(); virtual void vfn_0x78_0044CE40(); virtual void vfn_0x7C_0044CE40(); virtual void vfn_0x80_0044CE40(); virtual void vfn_0x84_0044CE40(); virtual void vfn_0x88_0044CE40();
	virtual void vfn_0x8C_0044CE40(); virtual void vfn_0x90_0044CE40(); virtual void vfn_0x94_0044CE40(); virtual void vfn_0x98_0044CE40(); virtual void vfn_0x9C_0044CE40(); virtual void vfn_0xA0_0044CE40();
	virtual void vfn_0xA4_0044CE40(); virtual void vfn_0xA8_0044CE40(); virtual void vfn_0xAC_0044CE40(); virtual void vfn_0xB0_0044CE40(); virtual void vfn_0xB4_0044CE40(); virtual void vfn_0xB8_0044CE40();
	virtual void vfn_0xBC_0044CE40(); virtual void vfn_0xC0_0044CE40(); virtual void vfn_0xC4_0044CE40(); virtual void vfn_0xC8_0044CE40(); virtual void vfn_0xCC_0044CE40(); virtual void vfn_0xD0_0044CE40();
	virtual void PreInitSetDesiredGameResolution(const sDisplayMode_0044CE40 &mode);   // +0xD4
	virtual void vfn_0xD8_0044CE40();
	virtual void SetFullScreen(bool fullScreen);   // +0xDC
};
cIGZGraphicSystem *RZGetGraphicSystem();   // 0x00913C1A

struct cSC4Preferences_0044CE40
{
	char pad_0x000[0x470];
	float mScrollSpeed;          // +0x470
	char pad_0x474[0x4A4 - 0x474];
	uint8_t mSoundEnabled;       // +0x4A4
	uint32_t mLanguage;          // +0x4A8
	char mLanguageName[0x3F];    // +0x4AC
	bool mFlag_0x4EB;            // +0x4EB
	char pad_0x4EC[0xF13 - 0x4EC];
	signed char mCursorMode;     // +0xF13: 0, 1, or -1 for another cursor type
	char pad_0xF14[3];
	bool mWindowed;              // +0xF17
	char pad_0xF18[4];
	uint32_t mWidth;             // +0xF1C
	uint32_t mHeight;            // +0xF20
	uint32_t mDepth;             // +0xF24
};

class cSC4AppBase00_0044CE40 { public: virtual void vfn_0x00_0044CE40(); };
class cSC4AppBase04_0044CE40 { public: virtual void vfn_0x00_0044CE40(); };
class cSC4AppBase08_0044CE40 { public: virtual void vfn_0x00_0044CE40(); };
class cSC4App_0044CE40 : public cSC4AppBase00_0044CE40, public cSC4AppBase04_0044CE40, public cSC4AppBase08_0044CE40, public cISC4App
{
public:
	void DoPreferencesChanged(bool applySystemSettings);
private:
	char pad_0x010[0x3B0 - 0x10];
	cSC4Preferences_0044CE40 *mpPreferences;   // +0x3B0
	char pad_0x3B4[0x65C - 0x3B4];
	uint32_t mCursorType;             // +0x65C
};

#pragma code_seg(".text$0044CE40")
void cSC4App_0044CE40::DoPreferencesChanged(bool applySystemSettings)
{
	EnableFullGamePauseOnAppFocusLoss(mpPreferences->mSoundEnabled != 0);
	if (applySystemSettings)
	{
		mpPreferences->mFlag_0x4EB = false;
		cIGZLanguageManager *languageManager = RZGetLanguageManager_0044CE40();
		if (languageManager)
		{
			uint32_t language = 1;
			cRZString languageName_0044CE40(mpPreferences->mLanguageName);
			uint32_t region;
			// a named language that is not supported, or none at all, falls back to the system's language
			if (languageName_0044CE40.size() == 0)
				goto useSystemLanguage;
			if (languageManager->GetLanguageIDFromLanguageEnglishName(languageName_0044CE40, language))
			{
				if (!languageManager->CanSwitchToLanguage(language))
					goto useSystemLanguage;
			}
			else if (!languageManager->GetLanguageIDFromLanguageLocalName(languageName_0044CE40, language) || !languageManager->CanSwitchToLanguage(language))
			{
			useSystemLanguage:
				if (!SC4GetSystemLanguage_0044CE40(&language, &region) || !languageManager->CanSwitchToLanguage(language))
				{
					language = languageManager->GetCurrentSystemLanguage();
					if (!languageManager->CanSwitchToLanguage(language))
					{
						// (the binary tests `language`, not `candidate`)
						for (uint32_t candidate = 1; candidate < 45; candidate++)
						{
							if (languageManager->CanSwitchToLanguage(language))
							{
								language = candidate;
								break;
							}
						}
						goto languageDone;
					}
				}
			}
			languageManager->SetCurrentLanguage(language);
			mpPreferences->mLanguage = language;
		languageDone:;
		}

		cIGZGraphicSystem *graphicSystem = RZGetGraphicSystem();
		if (graphicSystem)
		{
			sDisplayMode_0044CE40 current;
			graphicSystem->GetScreenMetrics(current);
			if (current.depth != 16 && current.depth != 32)
				mpPreferences->mWindowed = true;
			if (!mpPreferences->mWindowed && (current.width < mpPreferences->mWidth || current.height < mpPreferences->mHeight))
				mpPreferences->mWindowed = true;
			sDisplayMode_0044CE40 mode(mpPreferences->mWidth, mpPreferences->mHeight, mpPreferences->mDepth);
			if ((mode.depth == 0 || !mpPreferences->mWindowed) && mode.depth != current.depth)
				mode.depth = current.depth;
			graphicSystem->PreInitSetDesiredGameResolution(mode);
			graphicSystem->SetFullScreen(!mpPreferences->mWindowed);

			cIGZCursorTypeControl_0044CE40 *cursorControl;
			if (graphicSystem->QueryInterface(0xC47B747C, reinterpret_cast<void **>(&cursorControl)))
			{
				uint32_t cursorType = 0;
				if (mCursorType != 0)
				{
					cursorType = mCursorType;
					if (cursorType == 0x7ACA35C6)
						mpPreferences->mCursorMode = 0;
					else if (cursorType == 0xBADB6906)
						mpPreferences->mCursorMode = 1;
					else
						mpPreferences->mCursorMode = -1;
				}
				else if (mpPreferences->mCursorMode == 0)
					cursorType = 0x7ACA35C6;
				else if (mpPreferences->mCursorMode == 1)
					cursorType = 0xBADB6906;
				if (cursorType != 0)
					cursorControl->SetCursorType(cursorType);
				cursorControl->Release();
			}
		}
	}

	cISC4City *viewWindow = GetCity();
	if (viewWindow)
	{
		cISC4Simulator *view = viewWindow->GetSimulator();
		if (view)
		{
			int speeds[8] = { 5, 10, 15, 20, 30, 45, 60, 80 };
			int index = static_cast<int>(mpPreferences->mScrollSpeed * (8.0f / 101.0f));
			if (index < 0)
				index = 0;
			else if (index >= 8)
				index = 7;
			view->SetMaxMillisecondsPerTick(speeds[index]);
		}
	}

	cIGZCheatCodeManager *cheatManager = GetCheatCodeManager();
	if (cheatManager)
	{
		cRZCmdLine_0044CE40 commandLine_0044CE40(*RZGetFramework()->CommandLine());
		cRZString cheatSwitch_0044CE40("x", 1);
		cRZString cheatText;
		while (commandLine_0044CE40.IsSwitchPresent(cheatSwitch_0044CE40, cheatText, true))
		{
			uint32_t result;
			cheatManager->DoDefaultCheatCodeProcessing(cheatText, result);
			// drop this switch so that the next one is found
			for (int i = 0, count = commandLine_0044CE40.argc(); i < count; i++)
			{
				if (commandLine_0044CE40[i].Find(cheatSwitch_0044CE40.c_str(), 0, true) == 1)
				{
					commandLine_0044CE40.EraseArgument(i);
					break;
				}
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
