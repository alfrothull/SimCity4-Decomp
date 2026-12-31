// codegen-only: plain form tested (3384 B, extra vtable stores). The root interface has no vtable stores in this object.
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <list>
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cISC4MySim.h"

// a message shown in the text pane; the slot names are guesses from their use
class cISC4AdviceMessage_00770740
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c_00770740();
	virtual void vfn_0x10_00770740();
	virtual void vfn_0x14_00770740();
	virtual uint32_t GetType();   // 0x18
	virtual void vfn_0x1c_00770740();
	virtual void vfn_0x20_00770740();
	virtual void vfn_0x24_00770740();
	virtual void vfn_0x28_00770740();
	virtual void vfn_0x2c_00770740();
	virtual void vfn_0x30_00770740();
	virtual void vfn_0x34_00770740();
	virtual void vfn_0x38_00770740();
	virtual bool IsFlagSet(uint32_t flag);   // 0x3c
	virtual void vfn_0x40_00770740();
	virtual void vfn_0x44_00770740();
	virtual const cIGZString *GetTitle();   // 0x48
	virtual void vfn_0x4c_00770740();
	virtual const cIGZString *GetText();   // 0x50
};
class cISC4AdviceListCtrl_00770740
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c_00770740();
	virtual void AddMessage(const cRZString &openedIcon, const cRZString &closedIcon, const cRZString &text, const cRZString &title_00770740, bool expanded, cISC4AdviceMessage_00770740 *message, const cRZString &extraIcon, int reserved, uint32_t id);   // 0x10
	virtual void EndUpdate(bool scroll);   // 0x14
	virtual void BeginUpdate(uint32_t id);   // 0x18
	virtual void Clear();   // 0x1c
};
class cSC4MySimWinProc_00770740
{
public:
	void updateBodyTextCtrl();

	char pad_0x00[0x18];
	cRZAutoRefCount<cISC4AdviceListCtrl_00770740> textCtrl;                // 0x18
	cISC4MySim *sims[6];                                          // 0x1c
	uint32_t field_0x34;
	std::list<cISC4AdviceMessage_00770740 *> messages;     // 0x38
	char pad_0x3c[0x48 - 0x3c];
	int currentSim;                                               // 0x48
};
// The strings are function-local statics in the original. Their atexit destructors are already
// integrated on their own, so the objects, their guard word and the destructors are named here
// instead of letting cl emit other _$E copies.
extern uint32_t staticGuard_00770740_00770740;   // 0x00B4DD60
extern "C" int __cdecl atexit(void (__cdecl *function)());
extern cRZString greyFont_00770740_00770740;   // 0x00B4DD4C
void __cdecl Destroy_00A7DFD0_00770740();
extern cRZString blueFont_00770740_00770740;   // 0x00B4DD38
void __cdecl Destroy_00A7DFB0_00770740();
extern cRZString greenFont_00770740_00770740;   // 0x00B4DD24
void __cdecl Destroy_00A7DF90_00770740();
extern cRZString redFont_00770740_00770740;   // 0x00B4DD10
void __cdecl Destroy_00A7DF70_00770740();
extern cRZString blinkFont_00770740_00770740;   // 0x00B4DCFC
void __cdecl Destroy_00A7DF50_00770740();
extern cRZString blackFont_00770740_00770740;   // 0x00B4DCE8
void __cdecl Destroy_00A7E2B0_00770740();
extern cRZString titleEnd_00770740_00770740;   // 0x00B4DCD4
void __cdecl Destroy_00A7E290_00770740();
extern cRZString textEnd_00770740_00770740;   // 0x00B4DCC0
void __cdecl Destroy_00A7E270_00770740();
extern cRZString blinkEnd_00770740_00770740;   // 0x00B4DCAC
void __cdecl Destroy_00A7E250_00770740();
extern cRZString titleFace_00770740_00770740;   // 0x00B4DC98
void __cdecl Destroy_00A7E230_00770740();
extern cRZString blueText_00770740_00770740;   // 0x00B4DC84
void __cdecl Destroy_00A7E210_00770740();
extern cRZString greyText_00770740_00770740;   // 0x00B4DC70
void __cdecl Destroy_00A7E1F0_00770740();
extern cRZString urgentIcon0_00770740_00770740;   // 0x00B4DC5C
void __cdecl Destroy_00A7E1D0_00770740();
extern cRZString urgentIcon1_00770740_00770740;   // 0x00B4DC48
void __cdecl Destroy_00A7E1B0_00770740();
extern cRZString urgentIcon2_00770740_00770740;   // 0x00B4DC34
void __cdecl Destroy_00A7E190_00770740();
extern cRZString urgentIcon3_00770740_00770740;   // 0x00B4DC20
void __cdecl Destroy_00A7E170_00770740();
extern cRZString badIcon0_00770740_00770740;   // 0x00B4DC0C
void __cdecl Destroy_00A7E150_00770740();
extern cRZString badIcon1_00770740_00770740;   // 0x00B4DBF8
void __cdecl Destroy_00A7E130_00770740();
extern cRZString badIcon2_00770740_00770740;   // 0x00B4DBE4
void __cdecl Destroy_00A7E110_00770740();
extern cRZString badIcon3_00770740_00770740;   // 0x00B4DBD0
void __cdecl Destroy_00A7E0F0_00770740();
extern cRZString neutralIcon0_00770740_00770740;   // 0x00B4DBBC
void __cdecl Destroy_00A7E0D0_00770740();
extern cRZString neutralIcon1_00770740_00770740;   // 0x00B4DBA8
void __cdecl Destroy_00A7E0B0_00770740();
extern cRZString neutralIcon2_00770740_00770740;   // 0x00B4DB94
void __cdecl Destroy_00A7E090_00770740();
extern cRZString neutralIcon3_00770740_00770740;   // 0x00B4DB80
void __cdecl Destroy_00A7E070_00770740();
extern cRZString goodIcon0_00770740_00770740;   // 0x00B4DB6C
void __cdecl Destroy_00A7E050_00770740();
extern cRZString goodIcon1_00770740_00770740;   // 0x00B4DB58
void __cdecl Destroy_00A7E030_00770740();
extern cRZString goodIcon2_00770740_00770740;   // 0x00B4DB44
void __cdecl Destroy_00A7E010_00770740();
extern cRZString goodIcon3_00770740_00770740;   // 0x00B4DB30
void __cdecl Destroy_00A7DFF0_00770740();
#define INIT_STATIC_STRING_00770740(bit, string, text, destroy) \
	if (!(staticGuard_00770740_00770740 & bit)) \
	{ \
		staticGuard_00770740_00770740 |= bit; \
		string.cRZString::cRZString(text); \
		atexit(destroy); \
	}
#pragma code_seg(".text$00770740")
// fills the text pane with the messages of the selected Sim
void cSC4MySimWinProc_00770740::updateBodyTextCtrl()
{
	INIT_STATIC_STRING_00770740(0x1, greyFont_00770740_00770740, "<FONT COLOR=\"#8e9499\"", Destroy_00A7DFD0_00770740)
	INIT_STATIC_STRING_00770740(0x2, blueFont_00770740_00770740, "<FONT COLOR=\"#3f4967\"", Destroy_00A7DFB0_00770740)
	INIT_STATIC_STRING_00770740(0x4, greenFont_00770740_00770740, "<FONT COLOR=\"#095a22\"", Destroy_00A7DF90_00770740)
	INIT_STATIC_STRING_00770740(0x8, redFont_00770740_00770740, "<FONT COLOR=\"#b00000\"", Destroy_00A7DF70_00770740)
	INIT_STATIC_STRING_00770740(0x10, blinkFont_00770740_00770740, "<BLINK><FONT COLOR=\"#f70a0b\"", Destroy_00A7DF50_00770740)
	INIT_STATIC_STRING_00770740(0x20, blackFont_00770740_00770740, "<FONT COLOR=\"#0f0f0f\"", Destroy_00A7E2B0_00770740)
	INIT_STATIC_STRING_00770740(0x40, titleEnd_00770740_00770740, "</B></FONT>", Destroy_00A7E290_00770740)
	INIT_STATIC_STRING_00770740(0x80, textEnd_00770740_00770740, "</I></FONT>", Destroy_00A7E270_00770740)
	INIT_STATIC_STRING_00770740(0x100, blinkEnd_00770740_00770740, "</B></FONT></BLINK>", Destroy_00A7E250_00770740)
	INIT_STATIC_STRING_00770740(0x200, titleFace_00770740_00770740, " FACE=\"StocletITC TT\" SIZE=3><B>", Destroy_00A7E230_00770740)
	INIT_STATIC_STRING_00770740(0x400, blueText_00770740_00770740, "<FONT COLOR=\"#3f4967\" FACE=\"Arta\" SIZE=3><I>", Destroy_00A7E210_00770740)
	INIT_STATIC_STRING_00770740(0x800, greyText_00770740_00770740, "<FONT COLOR=\"#8e9499\" FACE=\"Arta\" SIZE=3><I>", Destroy_00A7E1F0_00770740)
	INIT_STATIC_STRING_00770740(0x1000, urgentIcon0_00770740_00770740, "<IMG SRC=\"sc4://HTML/46a006b0/14416250\">", Destroy_00A7E1D0_00770740)
	INIT_STATIC_STRING_00770740(0x2000, urgentIcon1_00770740_00770740, "<IMG SRC=\"sc4://HTML/46a006b0/14416251\">", Destroy_00A7E1B0_00770740)
	INIT_STATIC_STRING_00770740(0x4000, urgentIcon2_00770740_00770740, "<IMG SRC=\"sc4://HTML/46a006b0/14416252\">", Destroy_00A7E190_00770740)
	INIT_STATIC_STRING_00770740(0x8000, urgentIcon3_00770740_00770740, "<IMG SRC=\"sc4://HTML/46a006b0/14416253\">", Destroy_00A7E170_00770740)
	INIT_STATIC_STRING_00770740(0x10000, badIcon0_00770740_00770740, "<IMG SRC=\"sc4://HTML/46a006b0/14416254\">", Destroy_00A7E150_00770740)
	INIT_STATIC_STRING_00770740(0x20000, badIcon1_00770740_00770740, "<IMG SRC=\"sc4://HTML/46a006b0/14416255\">", Destroy_00A7E130_00770740)
	INIT_STATIC_STRING_00770740(0x40000, badIcon2_00770740_00770740, "<IMG SRC=\"sc4://HTML/46a006b0/14416256\">", Destroy_00A7E110_00770740)
	INIT_STATIC_STRING_00770740(0x80000, badIcon3_00770740_00770740, "<IMG SRC=\"sc4://HTML/46a006b0/14416257\">", Destroy_00A7E0F0_00770740)
	INIT_STATIC_STRING_00770740(0x100000, neutralIcon0_00770740_00770740, "<IMG SRC=\"sc4://HTML/46a006b0/14416258\">", Destroy_00A7E0D0_00770740)
	INIT_STATIC_STRING_00770740(0x200000, neutralIcon1_00770740_00770740, "<IMG SRC=\"sc4://HTML/46a006b0/14416259\">", Destroy_00A7E0B0_00770740)
	INIT_STATIC_STRING_00770740(0x400000, neutralIcon2_00770740_00770740, "<IMG SRC=\"sc4://HTML/46a006b0/1441625A\">", Destroy_00A7E090_00770740)
	INIT_STATIC_STRING_00770740(0x800000, neutralIcon3_00770740_00770740, "<IMG SRC=\"sc4://HTML/46a006b0/1441625B\">", Destroy_00A7E070_00770740)
	INIT_STATIC_STRING_00770740(0x1000000, goodIcon0_00770740_00770740, "<IMG SRC=\"sc4://HTML/46a006b0/1441625C\">", Destroy_00A7E050_00770740)
	INIT_STATIC_STRING_00770740(0x2000000, goodIcon1_00770740_00770740, "<IMG SRC=\"sc4://HTML/46a006b0/1441625D\">", Destroy_00A7E030_00770740)
	INIT_STATIC_STRING_00770740(0x4000000, goodIcon2_00770740_00770740, "<IMG SRC=\"sc4://HTML/46a006b0/1441625E\">", Destroy_00A7E010_00770740)
	INIT_STATIC_STRING_00770740(0x8000000, goodIcon3_00770740_00770740, "<IMG SRC=\"sc4://HTML/46a006b0/1441625F\">", Destroy_00A7DFF0_00770740)

	if (textCtrl)
	{
		textCtrl->Clear();
		textCtrl->BeginUpdate(0x14416264);
		cISC4MySim *sim = sims[currentSim];
		if (sim && sim->IsActive())
		{
			for (std::list<cISC4AdviceMessage_00770740 *>::iterator it = messages.begin(), last = messages.end(); it != last; ++it)
			{
				cRZAutoRefCount<cISC4AdviceMessage_00770740> message(*it);
				uint32_t type = message->GetType();
				cRZString titleFont;
				cRZString titleEndTag_00770740(titleEnd_00770740_00770740);
				cRZString icon0;
				cRZString icon1;
				cRZString icon2;
				cRZString icon3;
				cRZString textFont_00770740(blueText_00770740_00770740);
				switch (type)
				{
				case 0:
					titleEndTag_00770740 = blinkEnd_00770740_00770740;
					titleFont = blinkFont_00770740_00770740;
					icon0 = urgentIcon0_00770740_00770740;
					icon1 = urgentIcon1_00770740_00770740;
					icon2 = urgentIcon2_00770740_00770740;
					icon3 = urgentIcon3_00770740_00770740;
					break;
				case 1:
					titleFont = redFont_00770740_00770740;
					icon0 = badIcon0_00770740_00770740;
					icon1 = badIcon1_00770740_00770740;
					icon2 = badIcon2_00770740_00770740;
					icon3 = badIcon3_00770740_00770740;
					break;
				case 3:
					titleFont = blueFont_00770740_00770740;
					icon0 = neutralIcon0_00770740_00770740;
					icon1 = neutralIcon1_00770740_00770740;
					icon2 = neutralIcon2_00770740_00770740;
					icon3 = neutralIcon3_00770740_00770740;
					break;
				case 5:
					titleFont = greenFont_00770740_00770740;
					icon0 = goodIcon0_00770740_00770740;
					icon1 = goodIcon1_00770740_00770740;
					icon2 = goodIcon2_00770740_00770740;
					icon3 = goodIcon3_00770740_00770740;
					break;
				default:
					titleFont = blueFont_00770740_00770740;
					icon0 = neutralIcon0_00770740_00770740;
					icon1 = neutralIcon1_00770740_00770740;
					icon2 = neutralIcon2_00770740_00770740;
					icon3 = neutralIcon3_00770740_00770740;
					break;
				}
				if (!message->IsFlagSet(2))
				{
					titleFont = greyFont_00770740_00770740;
					icon0 = neutralIcon0_00770740_00770740;
					icon1 = neutralIcon1_00770740_00770740;
					icon2 = neutralIcon2_00770740_00770740;
					icon3 = neutralIcon3_00770740_00770740;
					textFont_00770740 = greyText_00770740_00770740;
				}
				cRZString title_00770740(titleFont + titleFace_00770740_00770740 + message->GetTitle()->ToChar() + titleEndTag_00770740);
				if (type == 7)
				{
					textCtrl->AddMessage(icon0, icon0, title_00770740, title_00770740, false, message, icon3, 0, 0x14416264);
				}
				else
				{
					cRZString text(textFont_00770740 + message->GetText()->ToChar() + textEnd_00770740_00770740);
					// (read before the arguments are pushed, kept in its own slot)
					bool expanded = message->IsFlagSet(0x20);
					textCtrl->AddMessage(icon2, icon1, text, title_00770740, expanded, message, icon3, 0, 0x14416264);
				}
			}
			textCtrl->EndUpdate(true);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
