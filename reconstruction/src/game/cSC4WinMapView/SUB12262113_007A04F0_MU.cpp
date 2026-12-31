// cSC4WinMapView::DisplayLegend: shows the legend of the chosen map mode (colour swatches and
// their captions, read from the legend's property exemplar), or hides it.
// A swatch and its caption are placed only for the entries whose colour is set.
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#include "models/RZString.h"
#include "cRZAutoRefCount.h"
#include <vector>
#include "cRZRect.h"
#include "cGZPersistResourceKey.h"
#include "cIGZFont.h"
#include "cIGZPersistResourceManager.h"
#include "cIGZWin.h"
#include "cIGZWinText.h"
#include "cISCResExemplar.h"

#define VSLOT_(a, b) a##b
#define VSLOT(a, b) VSLOT_(a, b)
#define V1 virtual void VSLOT(vfn_pad_, __COUNTER__)();
#define V2 V1 V1
#define V4 V2 V2
#define V8 V4 V4
#define V16 V8 V8
#define V32 V16 V16
#define V64 V32 V32

// a localised string (group, instance), loaded on construction
class cSC4LocaleString_007A04F0_007A04F0 : public cRZString
{
public:
	cSC4LocaleString_007A04F0_007A04F0(uint32_t group, uint32_t instance, bool load);   // 0x00603580
	void Trim();                                                                // 0x0090E8A6
	uint32_t type, group, instance;
};

class cIColorMaker_007A04F0_007A04F0
{
public:
	V64 V32 V8 V4
	virtual uint32_t MakeColor(int r, int g, int b);   // +0x1b0
};

class cIGZWinFlatRect_007A04F0_007A04F0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIColorMaker_007A04F0_007A04F0 *GetColorMaker();   // +0xc
	virtual void SetColor(uint32_t color);   // +0x10
};

class cIGZFontManager_007A04F0_007A04F0
{
public:
	V4 V1
	virtual cIGZFont *GetFont(uint32_t id);   // +0x14
};
class cIGZService22C2EB1F;
cIGZService22C2EB1F *RZGetService22C2EB1F_007A04F0();

class cISCPropertyHolder;

extern cIGZPersistResourceManager *DAT_00b43ca8_007A04F0_007A04F0;

typedef std::vector<uint32_t> Uint32Vector_007A04F0_007A04F0;
bool GetPropertyArray_007A04F0_007A04F0(cISCPropertyHolder *holder, uint32_t id, Uint32Vector_007A04F0_007A04F0 &out);   // 0x005FF510
bool GetPropertyUint32_007A04F0_007A04F0(cISCPropertyHolder *holder, uint32_t id, uint32_t &out);              // 0x005FD480

bool __cdecl nsGZWinUtils_SetWindowVisible_007A04F0(cIGZWin *win, uint32_t id, bool visible, bool invalidate);

class cGZWinProcBase_007A04F0_007A04F0
{
public:
	V8 V2 V1
	virtual cIGZWin *GetMainWindow();   // +0x2c
};

class cSC4WinMapViewBase_007A04F0_007A04F0
{
public:
	virtual void vfn_base_0x00_007A04F0();
	uint32_t pad_0x04;
};

class cSC4WinMapView_007A04F0_007A04F0 : public cSC4WinMapViewBase_007A04F0_007A04F0, public cGZWinProcBase_007A04F0_007A04F0
{
public:
	void DisplayLegend(uint32_t mode);

	uint32_t pad_0x0c[0x11];
	cIGZWin *legendWin;   // +0x50
	uint8_t pad_0x54[0x9b6 - 0x54];
	bool legendVisible;   // +0x9b6
};

#pragma code_seg(".text$007A04F0")
void cSC4WinMapView_007A04F0_007A04F0::DisplayLegend(uint32_t mode)
{
	for (int j = 0; j < 9; j++)
	{
		nsGZWinUtils_SetWindowVisible_007A04F0(legendWin, 0x8a909e10 + j, false, false);
		nsGZWinUtils_SetWindowVisible_007A04F0(legendWin, 0x8a909e00 + j, false, false);
	}
	GetMainWindow()->GetChildWindowFromIDRecursive(0x8a909e00)->InvalidateSelfAndParents();

	if (mode == 0)
	{
		cRZAutoRefCount<cIGZWinText> title;
		cIGZWin *win = GetMainWindow()->GetChildWindowFromIDRecursive(0x8a909d6a);
		if (win->QueryInterface(0x212cdc1f, title.AsPPVoid()))
		{
			cSC4LocaleString_007A04F0_007A04F0 caption(0x6a231eaa, 0x2a5e854f, true);
			title->SetCaption(caption);
		}
		nsGZWinUtils_SetWindowVisible_007A04F0(GetMainWindow(), 0x8a2871c4, false, false);
	}
	else
	{
		mode += 0x4a0b6800;
		cRZAutoRefCount<cISCResExemplar> exemplar;
		cGZPersistResourceKey key;
		key.type = 0x6534284a;
		key.group = 0x690f693f;
		key.instance = mode;
		if (DAT_00b43ca8_007A04F0_007A04F0->GetResource(key, 0xa52160f5, (void **)&exemplar.p, 0, 0))
		{
			cISCPropertyHolder *props = exemplar->AsISCPropertyHolder();
			Uint32Vector_007A04F0_007A04F0 colors;
			Uint32Vector_007A04F0_007A04F0 captions;
			uint32_t titleId = 0x2a5e854f;
			GetPropertyArray_007A04F0_007A04F0(props, 0x4a0b47f2, colors);
			GetPropertyArray_007A04F0_007A04F0(props, 0x4a0b47f3, captions);
			GetPropertyUint32_007A04F0_007A04F0(props, 0x4a0b47f4, titleId);

			cRZAutoRefCount<cIGZWinText> title;
			cIGZWin *win = GetMainWindow()->GetChildWindowFromIDRecursive(0x8a909d6a);
			if (win->QueryInterface(0x212cdc1f, title.AsPPVoid()))
			{
				cSC4LocaleString_007A04F0_007A04F0 caption(0x6a231eaa, titleId, true);
				title->SetCaption(caption);
			}

			uint32_t top = 0;
			cIGZFont *font = ((cIGZFontManager_007A04F0_007A04F0 *)RZGetService22C2EB1F_007A04F0())->GetFont(0xe9c86b5f);
			if (colors.size() != 0)
			{
				cRZAutoRefCount<cIGZWinFlatRect_007A04F0_007A04F0> swatch;
				cRZAutoRefCount<cIGZWinText> label;
				for (uint32_t i = 0; i < colors.size(); i++)
				{
					if (colors[i] != 0)
					{
						cIGZWin *swatchWin = GetMainWindow()->GetChildWindowFromIDRecursive(0x8a909e10 + i);
						if (swatchWin->QueryInterface(0xc2afa76f, swatch.AsPPVoid()))
						{
							cRZRect area;
							area.left = 0x173;
							area.top = top + 0x3d;
							area.right = swatchWin->GetW() + 0x173;
							area.bottom = swatchWin->GetH() + top + 0x3d;
							swatchWin->SetFlag(true, true);
							swatchWin->SetArea(area);
							uint32_t b = colors[i] & 0xff;
							uint32_t g = (colors[i] >> 8) & 0xff;
							uint32_t r = (colors[i] >> 16) & 0xff;
							swatch->SetColor(swatch->GetColorMaker()->MakeColor(r, g, b));
						}
						if (i <= captions.size())
						{
							cIGZWin *labelWin = GetMainWindow()->GetChildWindowFromIDRecursive(0x8a909e00 + i);
							if (labelWin->QueryInterface(0x212cdc1f, label.AsPPVoid()))
							{
								char marginX, marginY;
								label->GetGutters(reinterpret_cast<signed char &>(marginX), reinterpret_cast<signed char &>(marginY));
								cRZRect area;
								area.left = 0x116;
								area.top = top + 0x18;
								area.right = labelWin->GetW() + 0x116;
								area.bottom = labelWin->GetH() + top + 0x18;
								cSC4LocaleString_007A04F0_007A04F0 caption(0x6a231eaa, captions[i], true);
								labelWin->SetFlag(true, true);
								labelWin->SetArea(area);
								label->SetCaption(caption);
								area.right -= marginX * 2;
								area.bottom -= marginY * 2;
								caption.Trim();
								font->CalculateTextArea(const_cast<char *>(caption.ToChar()), caption.size(), area, 1, 1);
								top += (uint32_t)(area.bottom - area.top + 17) / 18 * 18;
							}
						}
					}
				}
			}
		}
		if (mode == 0x4a0b6803)
		{
			legendVisible = true;
			if (GetMainWindow()->GetChildWindowFromIDRecursive(0xaa32bcd4)->GetFlag(true))
				nsGZWinUtils_SetWindowVisible_007A04F0(GetMainWindow(), 0x8a2871c4, true, false);
		}
		else
		{
			legendVisible = false;
			nsGZWinUtils_SetWindowVisible_007A04F0(GetMainWindow(), 0x8a2871c4, false, false);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
