// cSC4WinRegionScreen_007AFAA0::GZOnCommand (Mac name): handles the buttons of the region screen.
#include <stddef.h>
#include <string>
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZWinBtn.h"
#include "cISC4App.h"
#include "cISC4Nation.h"
#include "cISC4Region.h"
#include "cISC4RegionalCity.h"

// As cRZAutoRefCount.h, except that the assignment tests the member itself and copies the old pointer
// afterwards (the original does this when it clears the imported city).

#define SLOT_007AFAA0(n) virtual void vfn_0x##n();
#define SLOT4_007AFAA0(n) SLOT_007AFAA0(n##0) SLOT_007AFAA0(n##4) SLOT_007AFAA0(n##8) SLOT_007AFAA0(n##c)

// a string from the localized text resources
class cSLString_007AFAA0 : public cRZString
{
public:
	cSLString_007AFAA0(uint32_t group, uint32_t instance, bool load);   // 0x00603580
	virtual ~cSLString_007AFAA0();   // 0x00414250, the code of ~cRZString
private:
	uint32_t mType, mGroup, mInstance;
};

class cGZObject_007AFAA0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
struct SC4Preferences
{
	char pad_0x000[0xf04];
	bool showRegionGrid;                                // +0xf04
	uint8_t showRegionNames;                            // +0xf05
	uint8_t regionMapMode;                              // +0xf06
};
extern cISC4App *DAT_00b43c94_007AFAA0;

struct sRegionCityInfo_007AFAA0
{
	int minX, minZ;                                     // +0x00
	int cellX, cellZ;                                   // +0x08
	int field_0x10, field_0x14;
	uint8_t size;                                       // +0x18: 0 small, 1 medium, 2 large
};
class cSC4WinRegionView_007AFAA0
{
public:
	void EnableGrid(bool enable);                       // 0x007B30D0
	void SetMapMode(uint32_t mode);                     // 0x007B30F0
	sRegionCityInfo_007AFAA0 *GetSelectedCity();                 // 0x0074C6E0
	void UpdateCity(sRegionCityInfo_007AFAA0 *info);             // 0x007B5430
};

// the preference dialogs; each is created, shown and released by its button
class cSC4VideoPreferencesWinProc_007AFAA0 : public cGZObject_007AFAA0
{
public:
	cSC4VideoPreferencesWinProc_007AFAA0();                      // 0x00791360
	void *operator new(size_t size);                    // 0x005E55E0
	SLOT_007AFAA0(0c) SLOT_007AFAA0(10)
	virtual void ShowDialog(void *owner);                 // +0x14
	bool Run();                                         // 0x007913A0
	char pad_0x04[0x1c];
};
class cSC4GamePreferencesWinProc_007AFAA0 : public cGZObject_007AFAA0
{
public:
	cSC4GamePreferencesWinProc_007AFAA0();                       // 0x0076AB30
	void *operator new(size_t size);
	SLOT_007AFAA0(0c) SLOT_007AFAA0(10)
	virtual void ShowDialog(void *owner);                 // +0x14
	bool Run();                                         // 0x0076AB50
	char pad_0x04[0xc];
};
class cSC4AudioPreferencesWinProc_007AFAA0 : public cGZObject_007AFAA0
{
public:
	cSC4AudioPreferencesWinProc_007AFAA0();                      // 0x004F2450
	void *operator new(size_t size);
	SLOT_007AFAA0(0c) SLOT_007AFAA0(10)
	virtual void ShowDialog();                                // +0x14
	bool Run();                                         // 0x004F25F0
	char pad_0x04[0x7c];
};
class cSC4SnapshotAlbum_007AFAA0 : public cGZObject_007AFAA0
{
public:
	void ShowPage(int page);                            // 0x007BDC90
	void Run();                                         // 0x007B69E0
};
class cSnapshotTaker_007AFAA0 : public cGZObject_007AFAA0 { public: virtual void Prepare(); };   // +0x0c

class cSC4WinRegionScreen_007AFAA0;
int RunNewRegionDialog_007AFAA0(cSC4WinRegionScreen_007AFAA0 *screen);    // 0x00777FF0
int RunLoadRegionDialog_007AFAA0(cSC4WinRegionScreen_007AFAA0 *screen);   // 0x007780C0
bool RunDeleteRegionDialog_007AFAA0(cSC4WinRegionScreen_007AFAA0 *screen);   // 0x00778130
bool RunDeleteCityDialog_007AFAA0(cSC4WinRegionScreen_007AFAA0 *screen);  // 0x00778220
bool RunImportCityDialog_007AFAA0(cSC4WinRegionScreen_007AFAA0 *screen, int sizeX, int sizeZ, int *regionID, int *cityX, int *cityZ, cRZString *path);   // 0x00778D80
bool AskYesNo_007AFAA0(const cSLString_007AFAA0 &text, const cSLString_007AFAA0 &title_007AFAA0, const cSLString_007AFAA0 &yes, uint32_t flags);   // 0x0078DFF0
bool LoadRegionalCity_007AFAA0(const cRZString &path, void **city);   // 0x005DC220
void ShowMessage_007AFAA0(const cSLString_007AFAA0 &text, bool modal);    // 0x005FA810
void SetWindowVisible_007AFAA0(cSC4WinRegionScreen_007AFAA0 *parent, uint32_t id, bool visible, bool notify);   // 0x009AFCFE
cSnapshotTaker_007AFAA0 *GetSnapshotTaker_007AFAA0();
void TakeSnapshot_007AFAA0(int window, int mode);
cSC4SnapshotAlbum_007AFAA0 *CreateSnapshotAlbum_007AFAA0(int, int, int window, int);   // 0x007BDD60
extern const uint32_t kMapModeButtons_00AB8B70_007AFAA0[3];
extern const uint32_t kOverwriteTexts_00AB9230_007AFAA0[3];

class cSC4WinRegionScreen_007AFAA0 : public cGZObject_007AFAA0
{
public:
	SLOT_007AFAA0(0c) SLOT4_007AFAA0(1) SLOT4_007AFAA0(2) SLOT4_007AFAA0(3) SLOT4_007AFAA0(4) SLOT4_007AFAA0(5) SLOT4_007AFAA0(6) SLOT4_007AFAA0(7) SLOT4_007AFAA0(8) SLOT_007AFAA0(90)
	virtual bool GetChildAsRecursive(uint32_t id, uint32_t iid, void **object);   // +0x94
	bool GZOnCommand(uint32_t command, uint32_t data);

	void ShowPreferencesPanel_007AFAA0(int panel);               // 0x007ABDF0
	void SetPrefsRegion_007AFAA0();                              // 0x007AC270
	void SetPrefsPosition_007AFAA0();                            // 0x007AC2D0
	cISC4RegionalCity *GetOrCreateRegionalCity_007AFAA0(sRegionCityInfo_007AFAA0 *info, bool create);   // 0x007AEA00
	bool LaunchCity_007AFAA0(cISC4RegionalCity *city);           // 0x007ADC20
	void RestoreSignposts_007AFAA0();                            // 0x007AC110
	void SetDefaultSnapshots_007AFAA0(sRegionCityInfo_007AFAA0 *info);    // 0x007ABB80
	void RecalculateImages_007AFAA0(sRegionCityInfo_007AFAA0 *info);      // 0x007AE510
	void UpdatePopulation_007AFAA0();                            // 0x007AEC00

private:
	char pad_0x004[0x48 - 0x04];
	int field_0x48;
	char pad_0x04c[0xe0 - 0x4c];
	cSC4WinRegionView_007AFAA0 *mView;                           // +0x0e0
	char pad_0x0e4[0x1a4 - 0xe4];
	int mRegionID;                                      // +0x1a4
	int mShowNames;                                     // +0x1a8
	char pad_0x1ac[0x1fd - 0x1ac];
	bool mPanelOpen;                                    // +0x1fd
};

#pragma code_seg(".text$007AFAA0")
bool cSC4WinRegionScreen_007AFAA0::GZOnCommand(uint32_t command, uint32_t data)
{
	if (command == 0x287259F7)
	{
		if (data == 0xEA5A96E6)
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (GetChildAsRecursive(0xEA5A96E6, 0x8810, button.AsPPVoid()))
			{
				bool checked = button->IsChecked();
				mView->EnableGrid(checked);
				DAT_00b43c94_007AFAA0->GetPreferences()->showRegionGrid = checked;
			}
		}
	}
	else if (command == 0x287259F6)
	{
		switch (data)
		{
		case 0x09EBF2C3:
			ShowPreferencesPanel_007AFAA0(2);
			return true;
		case 0x09EBF2BD:
			ShowPreferencesPanel_007AFAA0(0);
			return true;
		case 0x098F4F6C:
		{
			cRZAutoRefCount<cSC4VideoPreferencesWinProc_007AFAA0> dialog_007AFAA0(new cSC4VideoPreferencesWinProc_007AFAA0);
			dialog_007AFAA0->ShowDialog(0);
			dialog_007AFAA0->Run();
			return true;
		}
		case 0x09EBF2C8:
			ShowPreferencesPanel_007AFAA0(1);
			return true;
		case 0x26C10A3E:
		{
			SetPrefsRegion_007AFAA0();
			SetPrefsPosition_007AFAA0();
			DAT_00b43c94_007AFAA0->RequestQuitFromRegion(1);
			cRZAutoRefCount<cIGZWinBtn> button;
			if (GetChildAsRecursive(0x26C10A3E, 0x8810, button.AsPPVoid()))
				button->SetChecked(false);
			return true;
		}
		case 0x0A5510A9:
		{
			cRZAutoRefCount<cSC4GamePreferencesWinProc_007AFAA0> dialog_007AFAA0(new cSC4GamePreferencesWinProc_007AFAA0);
			dialog_007AFAA0->ShowDialog(0);
			dialog_007AFAA0->Run();
			return true;
		}
		case 0x2A5B0000:
		{
			int region = RunNewRegionDialog_007AFAA0(this);
			if (region >= 0)
			{
				cISC4App *app = DAT_00b43c94_007AFAA0;
				app->GetNation()->SetActiveRegion(region);
				SetPrefsRegion_007AFAA0();
				app->RequestGoToRegionView(0);
			}
			return true;
		}
		case 0x2A5B0002:
			if (RunDeleteRegionDialog_007AFAA0(this))
			{
				cISC4App *app = DAT_00b43c94_007AFAA0;
				app->GetNation()->DeleteRegion(mRegionID);
				SetPrefsRegion_007AFAA0();
				app->RequestGoToRegionView(0);
			}
			return true;
		case 0x2A5B0001:
		{
			int region = RunLoadRegionDialog_007AFAA0(this);
			if (region >= 0)
			{
				cISC4App *app = DAT_00b43c94_007AFAA0;
				app->GetNation()->SetActiveRegion(region);
				SetPrefsRegion_007AFAA0();
				app->RequestGoToRegionView(0);
			}
			return true;
		}
		case 0x4A560000:
		{
			sRegionCityInfo_007AFAA0 *info = mView->GetSelectedCity();
			DAT_00b43c94_007AFAA0->GetNation()->GetRegion(mRegionID);
			AddRef();
			cISC4RegionalCity *city = GetOrCreateRegionalCity_007AFAA0(info, true);
			if (city && !LaunchCity_007AFAA0(city))
				RestoreSignposts_007AFAA0();
			Release();
			return true;
		}
		case 0x4A560002:
		{
			sRegionCityInfo_007AFAA0 *info = mView->GetSelectedCity();
			cRZString path;
			if (GetOrCreateRegionalCity_007AFAA0(info, false))
			{
				cSLString_007AFAA0 text(0x6A231EAA, kOverwriteTexts_00AB9230_007AFAA0[info->size], true);
				cSLString_007AFAA0 title_007AFAA0(0x0A554AE8, 0x4AA59E23, true);
				cSLString_007AFAA0 yes(0x6A231EAA, 0xEA8DFC1B, true);
				if (!AskYesNo_007AFAA0(text, title_007AFAA0, yes, 0))
					return true;
			}
			cISC4Nation *manager = DAT_00b43c94_007AFAA0->GetNation();
			cISC4Region *current = manager->GetActiveRegion();
			int size = 1 << info->size;
			int regionID, cityX, cityZ;
			if (RunImportCityDialog_007AFAA0(this, size, size, &regionID, &cityX, &cityZ, &path))
			{
				if (path.empty())
				{
					cISC4Region *source = manager->GetRegion(regionID);
					if (source != current)
						source->Init();
					cISC4RegionalCity **city = reinterpret_cast<cISC4RegionalCity **>(source->GetCity(cityX, cityZ));
					if (current->MoveCity(source, *city, info->cellX, info->cellZ))
					{
						SetPrefsPosition_007AFAA0();
						DAT_00b43c94_007AFAA0->RequestGoToRegionView(0);
					}
				}
				else
				{
					cRZAutoRefCount<cISC4RegionalCity> city;
					if (LoadRegionalCity_007AFAA0(path, city.AsPPVoid()))
					{
						city->SetCitySaveFilePath(path);
						bool imported = current->MoveCity(0, city, info->cellX, info->cellZ);
						city->Shutdown();
						city = 0;
						if (imported)
						{
							SetPrefsPosition_007AFAA0();
							DAT_00b43c94_007AFAA0->RequestGoToRegionView(0);
						}
					}
				}
			}
			return true;
		}
		case 0x4A560001:
			RestoreSignposts_007AFAA0();
			return true;
		case 0x4A560003:
			if (RunDeleteCityDialog_007AFAA0(this))
			{
				sRegionCityInfo_007AFAA0 *info = mView->GetSelectedCity();
				cISC4Region *region = DAT_00b43c94_007AFAA0->GetNation()->GetRegion(mRegionID);
				cISC4RegionalCity *city = GetOrCreateRegionalCity_007AFAA0(info, true);
				region->DeleteCity(reinterpret_cast<cRZAutoRefCount<cISC4RegionalCity> *&>(city));
				SetDefaultSnapshots_007AFAA0(info);
				RecalculateImages_007AFAA0(info);
				mView->UpdateCity(info);
				RestoreSignposts_007AFAA0();
				UpdatePopulation_007AFAA0();
			}
			return true;
		case 0x4A779A1A:
		{
			cSLString_007AFAA0 message(0x6A231EAA, 0x4A779D9D, true);
			ShowMessage_007AFAA0(message, true);
			return true;
		}
		case 0x4A779A09:
		{
			cSLString_007AFAA0 message(0x6A231EAA, 0x4A77A0B1, true);
			ShowMessage_007AFAA0(message, true);
			return true;
		}
		case 0xEBB91356:
			mPanelOpen = true;
			SetWindowVisible_007AFAA0(this, 0x0BB0F5E7, false, true);
			SetWindowVisible_007AFAA0(this, 0x6BB92BCA, mPanelOpen, true);
			break;
		case 0x4BB92C1F:
			mPanelOpen = false;
			SetWindowVisible_007AFAA0(this, 0x0BB0F5E7, true, true);
			SetWindowVisible_007AFAA0(this, 0x6BB92BCA, mPanelOpen, true);
			break;
		case 0xA98F4F88:
		{
			cRZAutoRefCount<cSC4AudioPreferencesWinProc_007AFAA0> dialog_007AFAA0(new cSC4AudioPreferencesWinProc_007AFAA0);
			dialog_007AFAA0->ShowDialog();
			dialog_007AFAA0->Run();
			return true;
		}
		case 0x8A1DA655:
			GetSnapshotTaker_007AFAA0()->Prepare();
			TakeSnapshot_007AFAA0(field_0x48, 1);
			return true;
		case 0xCA1DA670:
		{
			cSC4SnapshotAlbum_007AFAA0 *album = CreateSnapshotAlbum_007AFAA0(1, 1, field_0x48, 0);
			album->ShowPage(0);
			album->Run();
			if (album)
				album->Release();
			return true;
		}
		case 0xCA5CFEE2:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (GetChildAsRecursive(0xCA5CFEE2, 0x8810, button.AsPPVoid()))
			{
				mShowNames = button->IsChecked();
				RestoreSignposts_007AFAA0();
				DAT_00b43c94_007AFAA0->GetPreferences()->showRegionNames = mShowNames;
			}
			return true;
		}
		case 0xABA290E1:
		case 0xABA290F6:
		case 0xCBA290EC:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			for (uint32_t i = 0; i < 3; ++i)
			{
				bool selected = data == kMapModeButtons_00AB8B70_007AFAA0[i];
				if (selected)
				{
					mView->SetMapMode(i);
					DAT_00b43c94_007AFAA0->GetPreferences()->regionMapMode = i;
				}
				if (GetChildAsRecursive(kMapModeButtons_00AB8B70_007AFAA0[i], 0x8810, button.AsPPVoid()))
					button->SetChecked(selected);
			}
			SetWindowVisible_007AFAA0(this, 0x0BB0F5E7, !mPanelOpen && data != 0xABA290E1, true);
			SetWindowVisible_007AFAA0(this, 0x6BB92BCA, mPanelOpen && data != 0xABA290E1, true);
			break;
		}
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
