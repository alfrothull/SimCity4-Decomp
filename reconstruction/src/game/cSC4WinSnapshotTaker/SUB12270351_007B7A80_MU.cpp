// cSC4WinSnapshotTaker_007B7A80::Init (007B7A80)
#include <vector>
#include "gzcom.h"
#include "models/RZString.h"
#include "cIGZCursor.h"
#include "cIGZFont.h"
#include "cIGZWin.h"
#include "cIGZWinMgr.h"

// service 0x00673960: only the slot used here is named
class cIGZFontSystem_007B7A80 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007B7A80(); virtual void vfn_0x10_007B7A80(); virtual void vfn_0x14_007B7A80(); virtual void vfn_0x18_007B7A80();
	virtual void vfn_0x1c_007B7A80(); virtual void vfn_0x20_007B7A80(); virtual void vfn_0x24_007B7A80(); virtual void vfn_0x28_007B7A80();
	virtual cIGZFont *CreateFont(const cIGZString &face, int unknown1, int size, int unknown2, int unknown3);   // 0x2c
};
// service 0x22C2EB1F: the shared fonts by id
class cIGZFontManager_007B7A80 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007B7A80(); virtual void vfn_0x10_007B7A80();
	virtual cIGZFont *GetFont(uint32_t id);   // 0x14
};

// (names after their use; integrated as RZGetService22C2EB1F and RZGetService00673960)
cIGZFontManager_007B7A80 *RZGetFontManager_007B7A80();   // 0x00913C72
cIGZFontSystem_007B7A80 *RZGetFontSystem_007B7A80();     // 0x00913D22
bool LoadLocalizedString_007B7A80(cRZString *text, uint32_t group, uint32_t instance, int flags);   // 0x00603040

class cGZWin : public cIGZWin
{
public:
	virtual bool Init();                     // 0x0099C2C3
	cIGZCursorManager *GetCursorManager();   // 0x0099BF14
	bool WinMgrCall29();                     // 0x0099BDFE
	bool WinMgrCall37();                     // 0x0099BDE4

protected:
	cIGZWinMgr *mWinMgr;                     // +0x04
	uint8_t pad_0x08[0xd8 - 8];
};

struct cSnapshotSize_007B7A80
{
	cSnapshotSize_007B7A80(uint32_t w, uint32_t h) : width(w), height(h) {}
	uint32_t width, height;
};

class cSC4WinSnapshotTaker_007B7A80 : public cGZWin
{
public:
	virtual bool Init();
	void UpdateDisplay_007B7A80();                    // 0x007B6680
	bool SelectSize_007B7A80(uint32_t index);         // 0x007B6D90

private:
	bool mbInitialized;                      // +0xd8
	cIGZFont *mFont;                         // +0xdc
	uint32_t mSizeIndex;                     // +0xe0
	uint32_t field_0xe4, field_0xe8;
	std::vector<cSnapshotSize_007B7A80> mSizes;       // +0xec
	cRZString mHelpText;                     // +0xf8
};

#pragma code_seg(".text$007B7A80")
bool cSC4WinSnapshotTaker_007B7A80::Init()
{
	if (!mbInitialized)
	{
		cIGZFontManager_007B7A80 *fontManager = RZGetFontManager_007B7A80();
		cIGZFontSystem_007B7A80 *fontSystem = RZGetFontSystem_007B7A80();
		SetID(0x85202c0e);
		SetFlag(0x10000, false);
		if (!mFont)
		{
			mFont = fontManager->GetFont(0xcad46524);
			if (mFont)
				mFont->AddRef();
			else
				mFont = fontSystem->CreateFont(cRZString("Arial MT"), 0, 14, 0, 1);
		}
		if (mFont)
		{
			if (mSizes.empty())
			{
				cIGZWin *parentWin = GetParentWin();
				uint32_t width = parentWin ? parentWin->GetW() : 640;
				uint32_t height = parentWin ? parentWin->GetH() : 480;
				mSizes.push_back(cSnapshotSize_007B7A80(160, 120));
				mSizes.push_back(cSnapshotSize_007B7A80(320, 240));
				mSizes.push_back(cSnapshotSize_007B7A80(480, 360));
				if (width > 640)
					mSizes.push_back(cSnapshotSize_007B7A80(640, 480));
				if (width > 800)
					mSizes.push_back(cSnapshotSize_007B7A80(800, 600));
				if (width > 1024)
					mSizes.push_back(cSnapshotSize_007B7A80(1024, 768));
				if (width > 1280)
					mSizes.push_back(cSnapshotSize_007B7A80(1280, 1024));
				if (width > 1600)
					mSizes.push_back(cSnapshotSize_007B7A80(1600, 1200));
				if (width > 1800)
					mSizes.push_back(cSnapshotSize_007B7A80(1800, 1350));
				if (width > 2048)
					mSizes.push_back(cSnapshotSize_007B7A80(2048, 1536));
				mSizes.push_back(cSnapshotSize_007B7A80(width, height));
			}
			if (mHelpText.empty())
			{
				cRZString line;
				LoadLocalizedString_007B7A80(&line, 0x6a231eaa, 0x2a56de25, 0);
				mHelpText += line;
				mHelpText += '\n';
				LoadLocalizedString_007B7A80(&line, 0x6a231eaa, 0xca56de46, 0);
				mHelpText += line;
				mHelpText += '\n';
				LoadLocalizedString_007B7A80(&line, 0x6a231eaa, 0x0a56de50, 0);
				mHelpText += line;
				mHelpText += '\n';
			}
		}
		cSnapshotSize_007B7A80 size = mSizes.back();
		int x = 0, y = 0;
		mWinMgr->GetCursorRelativePosition(GetParentWin(), x, y);
		GZWinMoveTo(x - size.width / 2, y - size.height / 2);
		SetSize(size.width, size.height);
		UpdateDisplay_007B7A80();
		SetCursor(GetCursorManager()->GetCursor(0x11), false);
		mbInitialized = true;
		bool result = cGZWin::Init();
		WinMgrCall29();
		WinMgrCall37();
		SelectSize_007B7A80(mSizes.size() - 1);
		return result;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
