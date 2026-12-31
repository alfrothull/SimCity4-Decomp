// codegen-only: the original has no vtable store for the root interface (see gzcom.h); without it: 0.210.
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cGZPersistResourceKey.h"
#include "cIGZBuffer.h"
#include "cIGZCmdLine.h"
#include "cIGZCOM.h"
#include "cIGZFont.h"
#include "cIGZFramework.h"
#include "cIGZGraphicSystem.h"

cIGZFramework *RZGetFramework();   // 0x008793EC
cIGZCOM *RZGetCOM_0044D810();   // 0x0090DDF1

template <class T, uint32_t iid, uint32_t srvid>
class cRZSysServPtrGame
{
public:
	cRZSysServPtrGame() : mpObj(0)
	{
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(srvid, iid, (void **)&mpObj);
	}
	~cRZSysServPtrGame();                      // 0x004495C0
	cRZSysServPtrGame &operator=(T *object);   // 0x00449610
	T *operator->() const { return mpObj; }
	T *mpObj;
};

class cIGZPersistKeyList_0044D810 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0044D810(); virtual void vfn_0x10_0044D810(); virtual void vfn_0x14_0044D810(); virtual void vfn_0x18_0044D810(); virtual void vfn_0x1C_0044D810(); virtual void vfn_0x20_0044D810();
	virtual void vfn_0x24_0044D810();
	virtual const cGZPersistResourceKey *GetKey(uint32_t index);   // +0x28
};
class cIGZPersistResourceManager_0044D810 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0044D810(); virtual void vfn_0x10_0044D810(); virtual void vfn_0x14_0044D810(); virtual void vfn_0x18_0044D810(); virtual void vfn_0x1C_0044D810(); virtual void vfn_0x20_0044D810();
	virtual void vfn_0x24_0044D810(); virtual void vfn_0x28_0044D810(); virtual void vfn_0x2C_0044D810(); virtual void vfn_0x30_0044D810(); virtual void vfn_0x34_0044D810(); virtual void vfn_0x38_0044D810();
	virtual void vfn_0x3C_0044D810(); virtual void vfn_0x40_0044D810(); virtual void vfn_0x44_0044D810();
	virtual uint32_t GetAvailableResourceListForType(cIGZPersistKeyList_0044D810 **list, uint32_t type);   // +0x48
};
extern cIGZPersistResourceManager_0044D810 *gResourceManager_0044D810;   // 0x00B43CA8

class cIGZCursor : public cIGZUnknown {};
class cIGZFontConverter_0044D810 : public cIGZUnknown {};
class cIGZFontStyleHandler_0044D810 : public cIGZUnknown {};
class cIGZFontEffects_0044D810 : public cIGZUnknown {};

class cIGZFontManager_0044D810 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0044D810(); virtual void vfn_0x10_0044D810(); virtual void vfn_0x14_0044D810();
	virtual void SetConverter(cIGZFontConverter_0044D810 *converter);   // +0x18
	virtual void SetMode(int mode);   // +0x1C
	virtual void vfn_0x20_0044D810(); virtual void vfn_0x24_0044D810(); virtual void vfn_0x28_0044D810();
	virtual cIGZFont *CreateFont(const cRZString &name, int style, int size, int weight, int quality);   // +0x2C
};
cIGZFontManager_0044D810 *RZGetFontManager_0044D810();   // 0x00913D22
cIGZGraphicSystem *RZGetGraphicSystem();   // 0x00913C1A
class cIGZWinManager_0044D810 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0044D810(); virtual void vfn_0x10_0044D810(); virtual void vfn_0x14_0044D810();
	virtual void SetFont(uint32_t id, cIGZFont *font);   // +0x18
	virtual void vfn_0x1C_0044D810();
	virtual void SetImage(uint32_t id, cIGZBuffer *image);   // +0x20
	virtual void vfn_0x24_0044D810(); virtual void vfn_0x28_0044D810(); virtual void vfn_0x2C_0044D810(); virtual void vfn_0x30_0044D810(); virtual void vfn_0x34_0044D810(); virtual void vfn_0x38_0044D810();
	virtual void vfn_0x3C_0044D810(); virtual void vfn_0x40_0044D810(); virtual void vfn_0x44_0044D810(); virtual void vfn_0x48_0044D810(); virtual void vfn_0x4C_0044D810(); virtual void vfn_0x50_0044D810();
	virtual void vfn_0x54_0044D810(); virtual void vfn_0x58_0044D810(); virtual void vfn_0x5C_0044D810(); virtual void vfn_0x60_0044D810(); virtual void vfn_0x64_0044D810(); virtual void vfn_0x68_0044D810();
	virtual void vfn_0x6C_0044D810(); virtual void vfn_0x70_0044D810(); virtual void vfn_0x74_0044D810(); virtual void vfn_0x78_0044D810(); virtual void vfn_0x7C_0044D810(); virtual void vfn_0x80_0044D810();
	virtual void SetColor(uint32_t id, int red, int green, int blue);   // +0x84
	virtual void vfn_0x88_0044D810(); virtual void vfn_0x8C_0044D810();
	virtual void SetString(uint32_t id, cIGZString *text);   // +0x90
};
cIGZWinManager_0044D810 *RZGetWinManager_0044D810();   // 0x00913C72
class cIGZCursorSet_0044D810 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0044D810(); virtual void vfn_0x10_0044D810(); virtual void vfn_0x14_0044D810();
	virtual void AddCursor(cIGZCursor *cursor, uint32_t id);   // +0x18
};
class cIGZCursorManager : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0044D810(); virtual void vfn_0x10_0044D810(); virtual void vfn_0x14_0044D810(); virtual void vfn_0x18_0044D810(); virtual void vfn_0x1C_0044D810(); virtual void vfn_0x20_0044D810();
	virtual void vfn_0x24_0044D810(); virtual void vfn_0x28_0044D810(); virtual void vfn_0x2C_0044D810(); virtual void vfn_0x30_0044D810(); virtual void vfn_0x34_0044D810(); virtual void vfn_0x38_0044D810();
	virtual void vfn_0x3C_0044D810(); virtual void vfn_0x40_0044D810(); virtual void vfn_0x44_0044D810(); virtual void vfn_0x48_0044D810(); virtual void vfn_0x4C_0044D810(); virtual void vfn_0x50_0044D810();
	virtual void vfn_0x54_0044D810(); virtual void vfn_0x58_0044D810(); virtual void vfn_0x5C_0044D810(); virtual void vfn_0x60_0044D810(); virtual void vfn_0x64_0044D810(); virtual void vfn_0x68_0044D810();
	virtual void vfn_0x6C_0044D810(); virtual void vfn_0x70_0044D810(); virtual void vfn_0x74_0044D810(); virtual void vfn_0x78_0044D810(); virtual void vfn_0x7C_0044D810();
	virtual cIGZCursorSet_0044D810 *GetCursorSet();   // +0x80
};
cIGZCursorManager *RZGetCursorManager_0044D810();   // 0x00913C46
class cIGZFontStyleTable_0044D810 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0044D810(); virtual void vfn_0x10_0044D810(); virtual void vfn_0x14_0044D810(); virtual void vfn_0x18_0044D810(); virtual void vfn_0x1C_0044D810(); virtual void vfn_0x20_0044D810();
	virtual void vfn_0x24_0044D810(); virtual void vfn_0x28_0044D810(); virtual void vfn_0x2C_0044D810(); virtual void vfn_0x30_0044D810();
	virtual void SetHandler(cIGZFontStyleHandler_0044D810 *handler);   // +0x34
};
class cIGZTextLayout_0044D810 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0044D810(); virtual void vfn_0x10_0044D810(); virtual void vfn_0x14_0044D810(); virtual void vfn_0x18_0044D810(); virtual void vfn_0x1C_0044D810();
	virtual cIGZFontStyleTable_0044D810 *GetStyleTable();   // +0x20
};
typedef cRZSysServPtrGame<cIGZFontEffects_0044D810, 0x4B2EA3B3, 0xEB2EA3CB> cFontEffectsPtr_0044D810;
typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemServicePtr_0044D810;
typedef cRZSysServPtrGame<cIGZTextLayout_0044D810, 0xFA3562FA, 0x5A356E15> cTextLayoutPtr_0044D810;
extern cIGZFontStyleHandler_0044D810 *gFontStyleHandler_0044D810;   // 0x00B21424

struct sDisplayPreferences_0044D810
{
	char pad_0x000[0x274];
	uint32_t mCursorDepth;   // +0x274
};
class cSC4GraphicsPreferences_0044D810 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0044D810(); virtual void vfn_0x10_0044D810(); virtual void vfn_0x14_0044D810(); virtual void vfn_0x18_0044D810(); virtual void vfn_0x1C_0044D810(); virtual void vfn_0x20_0044D810();
	virtual void vfn_0x24_0044D810();
	virtual void SetOption(int option, int value);   // +0x28
	char pad_0x04[0x18 - 4];
	sDisplayPreferences_0044D810 *mpDisplay;   // +0x18
};
extern cSC4GraphicsPreferences_0044D810 *gGraphicsPreferences_0044D810;   // 0x00B43CC4

typedef void (*tIniEntryCallback)(const char *key, const char *value, void *context);
class cRZIniFile_0044D810
{
public:
	cRZIniFile_0044D810(const cIGZString &path);   // 0x0091CEE3
	virtual ~cRZIniFile_0044D810();                // 0x0091CDE3
	int EnumerateEntries(const cRZString &section, tIniEntryCallback callback, void *context);   // 0x0091D91C
private:
	cRZString mPath;     // +0x04
	bool mIsOpen;        // +0x18
	bool mIsDirty;       // +0x19
	void *mSections[3];  // +0x1C
	void *mEntries[3];   // +0x28
	void *mpFile;        // +0x34
	bool mFlag38;        // +0x38
};
void AddFontAlias_0044D810(const char *key, const char *value, void *context);   // 0x004499D0
void AddFontStyle_0044D810(const char *key, const char *value, void *context);   // 0x0044D7F0

// an image that is loaded by resource key (layout as in its constructor at 0x00602AA0)
class cSLBuffer_0044D810
{
public:
	cSLBuffer_0044D810(bool isShared);   // 0x00602AA0
	~cSLBuffer_0044D810();               // 0x00602BE0
	virtual void vfn_0x00_0044D810();
	void SetKey(uint32_t type, uint32_t group, uint32_t instance);   // 0x00602710
	bool Load();                // 0x006027C0
	void ReleaseBuffer();       // 0x006026B0
	cIGZBuffer *mpBuffer;       // +0x04
	uint32_t mKey[3];           // +0x08
	cRZString mPath;            // +0x14
	int mMode;                  // +0x28
	bool mIsShared;             // +0x2C
};
// a cursor that is loaded by resource key (layout as in its constructor at 0x00602EB0)
class cSLCursor_0044D810
{
public:
	cSLCursor_0044D810(const cGZPersistResourceKey &key);   // 0x00602EB0
	~cSLCursor_0044D810();               // 0x00602CC0
	virtual void vfn_0x00_0044D810();
	cIGZCursor *mpCursor;       // +0x04
	cGZPersistResourceKey mKey; // +0x08
	cRZString mPath;            // +0x14
};

bool RZFileExists_0044D810(const cIGZString &path);                              // 0x00919E96
bool RZMakeTempPathName_0044D810(cIGZString &path, const cIGZString *directory); // 0x0091A497
bool RZFileRemove_0044D810(const cIGZString &path);                              // 0x0091A1A6
int SC4ExtractResourceToFile_0044D810(const cGZPersistResourceKey &key, const cRZString &path);          // 0x005DBDC0
bool SC4LoadString_0044D810(cIGZString *text, uint32_t group, uint32_t instance, int unknown);           // 0x00603040

class cISC4App_0044D810 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0044D810(); virtual void vfn_0x10_0044D810(); virtual void vfn_0x14_0044D810(); virtual void vfn_0x18_0044D810(); virtual void vfn_0x1C_0044D810(); virtual void vfn_0x20_0044D810();
	virtual void vfn_0x24_0044D810(); virtual void vfn_0x28_0044D810(); virtual void vfn_0x2C_0044D810(); virtual void vfn_0x30_0044D810(); virtual void vfn_0x34_0044D810(); virtual void vfn_0x38_0044D810();
	virtual void vfn_0x3C_0044D810(); virtual void vfn_0x40_0044D810(); virtual void vfn_0x44_0044D810(); virtual void vfn_0x48_0044D810(); virtual void vfn_0x4C_0044D810(); virtual void vfn_0x50_0044D810();
	virtual void vfn_0x54_0044D810(); virtual void vfn_0x58_0044D810(); virtual void vfn_0x5C_0044D810(); virtual void vfn_0x60_0044D810(); virtual void vfn_0x64_0044D810(); virtual void vfn_0x68_0044D810();
	virtual void vfn_0x6C_0044D810(); virtual void vfn_0x70_0044D810(); virtual void vfn_0x74_0044D810(); virtual void vfn_0x78_0044D810(); virtual void vfn_0x7C_0044D810(); virtual void vfn_0x80_0044D810();
	virtual void vfn_0x84_0044D810(); virtual void vfn_0x88_0044D810(); virtual void vfn_0x8C_0044D810(); virtual void vfn_0x90_0044D810(); virtual void vfn_0x94_0044D810(); virtual void vfn_0x98_0044D810();
	virtual void vfn_0x9C_0044D810(); virtual void vfn_0xA0_0044D810(); virtual void vfn_0xA4_0044D810(); virtual void vfn_0xA8_0044D810(); virtual void vfn_0xAC_0044D810(); virtual void vfn_0xB0_0044D810();
	virtual void vfn_0xB4_0044D810(); virtual void vfn_0xB8_0044D810(); virtual void vfn_0xBC_0044D810(); virtual void vfn_0xC0_0044D810(); virtual void vfn_0xC4_0044D810(); virtual void vfn_0xC8_0044D810();
	virtual void vfn_0xCC_0044D810(); virtual void vfn_0xD0_0044D810();
	virtual void GetDataDirectory_0044D810(cRZString &directory, bool create);   // +0xD4
	virtual void vfn_0xD8_0044D810();
	virtual void GetPluginDirectory_0044D810(cRZString &directory);   // +0xDC
};
class cSC4AppBase00_0044D810 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0044D810(); virtual void vfn_0x10_0044D810(); virtual void vfn_0x14_0044D810(); virtual void vfn_0x18_0044D810(); virtual void vfn_0x1C_0044D810(); virtual void vfn_0x20_0044D810();
	virtual void vfn_0x24_0044D810();
	virtual void appVfn_0x28_0044D810();   // +0x28
};
class cSC4AppBase04_0044D810 { public: virtual void vfn_0x00_0044D810(); };
class cSC4AppBase08_0044D810 { public: virtual void vfn_0x00_0044D810(); };
class cSC4App_0044D810 : public cSC4AppBase00_0044D810, public cSC4AppBase04_0044D810, public cSC4AppBase08_0044D810, public cISC4App_0044D810
{
public:
	void SetupWinCtrlMgr();
};

#pragma code_seg(".text$0044D810")
void cSC4App_0044D810::SetupWinCtrlMgr()
{
	cIGZWinManager_0044D810 *windowManager = RZGetWinManager_0044D810();
	RZGetGraphicSystem();
	if (windowManager)
	{
		windowManager->SetColor(0x08963F6C, 255, 0, 255);
		windowManager->SetColor(0x68963F6F, 189, 188, 188);
		windowManager->SetColor(0xC8963F7A, 255, 255, 255);
		windowManager->SetColor(0x68963F7D, 0, 0, 0);
		windowManager->SetColor(0x28963FC5, 128, 0, 0);
		windowManager->SetColor(0xA8963F82, 0, 128, 0);
		windowManager->SetColor(0x48963F84, 128, 128, 64);
		windowManager->SetColor(0x68963F8A, 0, 0, 128);
		windowManager->SetColor(0xA8963F8C, 128, 0, 128);
		windowManager->SetColor(0x68963F8F, 0, 128, 128);
		windowManager->SetColor(0x08963F91, 128, 128, 128);
		windowManager->SetColor(0x28963F93, 192, 192, 192);
		windowManager->SetColor(0xE8963F95, 255, 0, 0);
		windowManager->SetColor(0x28963F98, 0, 255, 0);
		windowManager->SetColor(0xE8963F9A, 255, 255, 0);
		windowManager->SetColor(0xC8963FA2, 0, 0, 255);
		windowManager->SetColor(0x08963FA5, 0, 255, 255);
		windowManager->SetColor(0x28963FA8, 255, 255, 255);
		windowManager->SetColor(0xBB5B2EC6, 124, 144, 255);
	}

	cIGZFontManager_0044D810 *fontManager = RZGetFontManager_0044D810();
	if (fontManager)
	{
		cRZString stylePath;
		bool isTemporaryFile = false;
		fontManager->SetMode(3);
		if (cFontEffectsPtr_0044D810().mpObj)
		{
			cRZAutoRefCount<cIGZFontConverter_0044D810> converter;
			if (RZGetCOM_0044D810()->GetClassObject(0x8B3255F9, 0xA8BC2A75, converter.AsPPVoid()))
				fontManager->SetConverter(converter);
		}
		appVfn_0x28_0044D810();

		cIGZFont *font = fontManager->CreateFont(cRZString("Arta"), 0, 12, 2, 1);
		if (font)
		{
			font->SetFontColor(cGraphicSystemServicePtr_0044D810()->ConvertRGBValueToNative(0, 0, 0), 0x8000000);
			windowManager->SetFont(0x68963C4C, font);
			windowManager->SetFont(0xC8963C5C, font);
			windowManager->SetFont(0x68963C54, font);
			windowManager->SetFont(0xA2CAE9DF, font);
			font->Release();
		}
		cIGZFont *titleFont = fontManager->CreateFont(cRZString("Arta"), 0, 20, 2, 1);
		if (titleFont)
		{
			titleFont->SetFontColor(cGraphicSystemServicePtr_0044D810()->ConvertRGBValueToNative(0, 0, 0), 0x8000000);
			windowManager->SetFont(0x28963C70, titleFont);
			titleFont->Release();
		}

		// the font styles come from FontStyle.ini, or from the copy in the game's resources
		GetPluginDirectory_0044D810(stylePath);
		stylePath += "FontStyle.ini";
		if (!RZFileExists_0044D810(stylePath))
		{
			GetDataDirectory_0044D810(stylePath, false);
			stylePath += "FontStyle.ini";
		}
		if (!RZFileExists_0044D810(stylePath))
		{
			stylePath.clear();
			if (RZMakeTempPathName_0044D810(stylePath, 0))
			{
				isTemporaryFile = true;
				if (SC4ExtractResourceToFile_0044D810(cGZPersistResourceKey(0, 0x4A87BFE8, 0x2A87BFFC), stylePath) == -1)
					stylePath.erase();
			}
		}
		if (!stylePath.empty())
		{
			cRZIniFile_0044D810 styleFile_0044D810(stylePath);
			styleFile_0044D810.EnumerateEntries(cRZString("Font Aliases"), AddFontAlias_0044D810, this);
			cTextLayoutPtr_0044D810 textLayout;
			cRZAutoRefCount<cIGZFontStyleTable_0044D810> styleTable_0044D810(textLayout->GetStyleTable());
			if (styleTable_0044D810)
			{
				if (RZGetCOM_0044D810()->GetClassObject(0xBA2E7954, 0x1A2BDEBB, reinterpret_cast<void **>(&gFontStyleHandler_0044D810)))
				{
					styleTable_0044D810->SetHandler(gFontStyleHandler_0044D810);
					styleFile_0044D810.EnumerateEntries(cRZString("Font Styles"), AddFontStyle_0044D810, this);
					gFontStyleHandler_0044D810->Release();
					gFontStyleHandler_0044D810 = 0;
				}
			}
		}
		if (isTemporaryFile)
			RZFileRemove_0044D810(stylePath);
	}

	if (windowManager)
	{
		cSLBuffer_0044D810 image(false);
		image.SetKey(0x856DDBAC, 0x46A006B0, 0x46A006A2);
		image.Load();
		if (image.mpBuffer)
		{
			windowManager->SetImage(0xA8963EB8, image.mpBuffer);
			windowManager->SetImage(0xE8963EF1, image.mpBuffer);
		}
		image.ReleaseBuffer();
		image.SetKey(0x856DDBAC, 0x46A006B0, 0x144161EA);
		image.Load();
		if (image.mpBuffer)
		{
			windowManager->SetImage(0x68963EBE, image.mpBuffer);
			windowManager->SetImage(0xA8963EF3, image.mpBuffer);
		}
		image.ReleaseBuffer();
		image.SetKey(0x856DDBAC, 0x46A006B0, 0x0000000A);
		image.Load();
		if (image.mpBuffer)
			windowManager->SetImage(0xC8963EF6, image.mpBuffer);
		image.ReleaseBuffer();
		image.SetKey(0x856DDBAC, 0x46A006B0, 0x82B99D9D);
		image.Load();
		if (image.mpBuffer)
			windowManager->SetImage(0x68963ED6, image.mpBuffer);
		image.ReleaseBuffer();
		image.SetKey(0x856DDBAC, 0x46A006B0, 0x62B99D31);
		image.Load();
		if (image.mpBuffer)
			windowManager->SetImage(0x68963ED8, image.mpBuffer);
		image.ReleaseBuffer();
		image.SetKey(0x856DDBAC, 0x46A006B0, 0x42E55FD4);
		image.Load();
		if (image.mpBuffer)
			windowManager->SetImage(0x48963EEE, image.mpBuffer);
		image.ReleaseBuffer();
		image.SetKey(0x856DDBAC, 0x46A006B0, 0xE78FFC90);
		image.Load();
		if (image.mpBuffer)
			windowManager->SetImage(0xE8963EDF, image.mpBuffer);
		image.ReleaseBuffer();
		image.SetKey(0x856DDBAC, 0x46A006B0, 0xC2B66DAA);
		image.Load();
		if (image.mpBuffer)
			windowManager->SetImage(0xE8963EE5, image.mpBuffer);
		image.ReleaseBuffer();
		image.SetKey(0x856DDBAC, 0x46A006B0, 0x46A006A4);
		image.Load();
		if (image.mpBuffer)
			windowManager->SetImage(0xC8963ED3, image.mpBuffer);
		image.ReleaseBuffer();
		image.SetKey(0x856DDBAC, 0x46A006B0, 0x46A006A6);
		image.Load();
		if (image.mpBuffer)
			windowManager->SetImage(0xE8963EC7, image.mpBuffer);
		image.ReleaseBuffer();
		image.SetKey(0x856DDBAC, 0x46A006B0, 0x46A006A7);
		image.Load();
		if (image.mpBuffer)
			windowManager->SetImage(0x88963EC1, image.mpBuffer);
		image.ReleaseBuffer();
		image.SetKey(0x856DDBAC, 0x46A006B0, 0x46A006A8);
		image.Load();
		if (image.mpBuffer)
			windowManager->SetImage(0xA8963EC4, image.mpBuffer);
		image.ReleaseBuffer();
		image.SetKey(0x856DDBAC, 0x46A006B0, 0x46A006A5);
		image.Load();
		if (image.mpBuffer)
			windowManager->SetImage(0xA8963EEA, image.mpBuffer);
		image.ReleaseBuffer();
		image.SetKey(0x856DDBAC, 0x46A006B0, 0xE2B14588);
		image.Load();
		if (image.mpBuffer)
			windowManager->SetImage(0xE2B14588, image.mpBuffer);
		image.ReleaseBuffer();
		image.SetKey(0x856DDBAC, 0x46A006B0, 0x62B19CE9);
		image.Load();
		if (image.mpBuffer)
			windowManager->SetImage(0xE2B14589, image.mpBuffer);
		image.ReleaseBuffer();
	}

	bool useCustomCursors = true;
	cRZString value;
	cIGZCmdLine *commandLine = RZGetFramework()->CommandLine();
	if (commandLine->IsSwitchPresent(cRZString("CustomCursors"), value, true))
	{
		value.MakeLower();
		if (value == "off" || value == "disabled")
			useCustomCursors = false;
	}
	if (commandLine->IsSwitchPresent(cRZString("cursors"), value, true))
	{
		value.MakeLower();
		if (value == "off" || value == "disabled")
			gGraphicsPreferences_0044D810->SetOption(15, 0);
		else if (value == "bw")
			gGraphicsPreferences_0044D810->SetOption(15, 1);
		else if (value == "color16")
			gGraphicsPreferences_0044D810->SetOption(15, 2);
		else if (value == "color" || value == "color256")
			gGraphicsPreferences_0044D810->SetOption(15, 3);
		else if (value == "fullColor")
			gGraphicsPreferences_0044D810->SetOption(15, 4);
	}

	// cursors are grouped by their bits per pixel
	uint32_t cursorDepth = gGraphicsPreferences_0044D810->mpDisplay->mCursorDepth;
	uint32_t cursorGroup;
	switch (cursorDepth)
	{
	case 0: cursorGroup = 0; break;
	case 1: cursorGroup = 1; break;
	case 2: cursorGroup = 4; break;
	case 3: cursorGroup = 8; break;
	case 4: cursorGroup = 32; break;
	default: cursorGroup = cursorDepth + 0x4A708EFB; break;
	}
	// (the resource manager is read before the cursor manager is asked for)
	cIGZPersistResourceManager_0044D810 *resourceManager = gResourceManager_0044D810;
	cIGZCursorSet_0044D810 *cursorSet = RZGetCursorManager_0044D810()->GetCursorSet();
	cRZAutoRefCount<cIGZPersistKeyList_0044D810> cursorKeys;
	uint32_t count = resourceManager->GetAvailableResourceListForType(&cursorKeys.p, 0xAA5C3144);
	for (uint32_t i = 0; i < count; i++)
	{
		const cGZPersistResourceKey *key = cursorKeys->GetKey(i);
		if (!useCustomCursors)
		{
			switch (key->instance)
			{
			case 1:
			case 3:
			case 15:
			case 16:
			case 17:
			case 18:
			case 0x43401C71:
			case 0x68024B0E:
			case 0x88024B02:
			case 0xC8024B17:
			case 0xE8024B13:
				continue;
			}
		}
		if (key->group == cursorGroup)
		{
			cSLCursor_0044D810 cursor(*key);
			if (cursor.mpCursor)
				cursorSet->AddCursor(cursor.mpCursor, key->instance);
		}
	}

	if (windowManager)
	{
		cRZString *text;
		text = new cRZString;
		SC4LoadString_0044D810(text, 0x6A231EAA, 0x0A56B09E, 0);
		windowManager->SetString(0x5301814C, text);
		text = new cRZString;
		SC4LoadString_0044D810(text, 0x6A231EAA, 0x8A56B0AF, 0);
		windowManager->SetString(0x53018149, text);
		text = new cRZString;
		SC4LoadString_0044D810(text, 0x6A231EAA, 0x4A56B0B4, 0);
		windowManager->SetString(0x5301814A, text);
		text = new cRZString;
		SC4LoadString_0044D810(text, 0x6A231EAA, 0x6A56B0BB, 0);
		windowManager->SetString(0x53018147, text);
		text = new cRZString;
		SC4LoadString_0044D810(text, 0x6A231EAA, 0x2A56B0BE, 0);
		windowManager->SetString(0x53018146, text);
		text = new cRZString;
		SC4LoadString_0044D810(text, 0x6A231EAA, 0xAA56B0C3, 0);
		windowManager->SetString(0x5301814B, text);
		text = new cRZString;
		SC4LoadString_0044D810(text, 0x6A231EAA, 0xCA56B0C8, 0);
		windowManager->SetString(0x53018148, text);
		cRZAutoRefCount<cIGZString> ellipsis_0044D810(new cRZString("\xE2\x80\xA6"));   // U+2026 in UTF-8
		windowManager->SetString(0x5377BE31, ellipsis_0044D810);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
