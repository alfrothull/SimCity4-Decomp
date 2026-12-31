// codegen-only: plain form tested alone (rel 0.116, extra vtable stores). The root interface has no vtable stores in this object.
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZLanguageManager.h"

// Markup of the ticker lines (0x00B4DD94 and following; the text is what the static constructors pass).
extern const cRZString kNeutralFont_00b4dd94_00773980;      // <FONT COLOR="#3f4967"
extern const cRZString kGoodFont_00b4dda8_00773980;         // <FONT COLOR="#095a22"
extern const cRZString kBadFont_00b4ddbc_00773980;          // <FONT COLOR="#b00000"
extern const cRZString kUrgentFont_00b4ddd0_00773980;       // <BLINK><FONT COLOR="#f70a0b"
extern const cRZString kTitleEnd_00b4ddf8_00773980;         // </B></FONT>
extern const cRZString kUrgentTitleEnd_00b4de20_00773980;   // </B></FONT></BLINK>
extern const cRZString kTitleFace_00b4de34_00773980;        //  FACE="StocletITC TT" SIZE=3><B>
extern const cRZString kSmallTitleFace_00b4de48_00773980;   //  FACE="StocletITC TT" SIZE=2><B>

cIGZLanguageManager *RZGetLanguageManager_00773980();   // 0x00913D7A

class cISC4NewsItem_00773980 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00773980(); virtual void vfn_0x10_00773980(); virtual void vfn_0x14_00773980();
	virtual int GetType();                 // +0x18
	virtual void vfn_0x1c_00773980(); virtual void vfn_0x20_00773980(); virtual void vfn_0x24_00773980(); virtual void vfn_0x28_00773980();
	virtual void vfn_0x2c_00773980(); virtual void vfn_0x30_00773980(); virtual void vfn_0x34_00773980(); virtual void vfn_0x38_00773980();
	virtual bool IsFlagSet_00773980(uint32_t flag); // +0x3c
	virtual void vfn_0x40_00773980(); virtual void vfn_0x44_00773980();
	virtual cIGZString *GetTitle();        // +0x48
	virtual void vfn_0x4c_00773980();
	virtual cIGZString *GetText_00773980();         // +0x50
};

class cISC4NewsTextCtrl_00773980 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00773980();
	virtual void AddItem(const cRZString &openIcon, const cRZString &closedIcon, const cRZString &openText, const cRZString &closedText,
		bool open, cISC4NewsItem_00773980 *item, const cRZString &linkIcon, bool plain, uint32_t backgroundID);   // +0x10
	virtual void Update_00773980(bool redraw);              // +0x14
	virtual void SetBackground_00773980(uint32_t imageID);  // +0x18
	virtual void Clear();                          // +0x1c
};

class cSC4NewsTickerWinProc_00773980
{
public:
	virtual void vfn_0x00_00773980(); virtual void vfn_0x04_00773980(); virtual void vfn_0x08_00773980(); virtual void vfn_0x0c_00773980();
	void DisplayNewsFlipperLine(cISC4NewsItem_00773980 *item);

private:
	int pad_0x04[(0x3c - 4) / 4];
	cRZAutoRefCount<cISC4NewsTextCtrl_00773980> mFlipperText;   // +0x3c
};

#pragma code_seg(".text$00773980")
void cSC4NewsTickerWinProc_00773980::DisplayNewsFlipperLine(cISC4NewsItem_00773980 *item)
{
	if (item)
	{
		int type = item->GetType();
		cRZString titleFont_00773980;
		cRZString titleEnd_00773980(kTitleEnd_00b4ddf8_00773980);
		switch (type)
		{
		case 0:
			titleEnd_00773980 = kUrgentTitleEnd_00b4de20_00773980;
			titleFont_00773980 = kUrgentFont_00b4ddd0_00773980;
			break;
		case 1:
			titleFont_00773980 = kBadFont_00b4ddbc_00773980;
			break;
		case 3:
			titleFont_00773980 = kNeutralFont_00b4dd94_00773980;
			break;
		case 5:
			titleFont_00773980 = kGoodFont_00b4dda8_00773980;
			break;
		default:
			titleFont_00773980 = kNeutralFont_00b4dd94_00773980;
			break;
		}
		int language = RZGetLanguageManager_00773980()->GetCurrentLanguage();
		cRZString title;
		if (language == 15)
			title = titleFont_00773980 + kSmallTitleFace_00b4de48_00773980 + cRZString(*item->GetTitle()) + titleEnd_00773980;
		else
			title = titleFont_00773980 + kTitleFace_00b4de34_00773980 + cRZString(*item->GetTitle()) + titleEnd_00773980;
		mFlipperText->AddItem(cRZString(), cRZString(), title, title, false, item, cRZString(""), false, 0x14416265);
	}
	else
	{
		cRZString titleFont_00773980(kNeutralFont_00b4dd94_00773980);
		cRZString titleEnd_00773980(kTitleEnd_00b4ddf8_00773980);
		int language = RZGetLanguageManager_00773980()->GetCurrentLanguage();
		cRZString title;
		if (language == 15)
			title = titleFont_00773980 + kSmallTitleFace_00b4de48_00773980 + cRZString(" ") + titleEnd_00773980;
		else
			title = titleFont_00773980 + kTitleFace_00b4de34_00773980 + cRZString(" ") + titleEnd_00773980;
		mFlipperText->AddItem(cRZString(), cRZString(), title, title, false, 0, cRZString(""), false, 0x14416265);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
