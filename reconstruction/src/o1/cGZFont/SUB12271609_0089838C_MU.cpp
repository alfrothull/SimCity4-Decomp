// flags: o1
// cGZFont_0089838C::SetCurrentPalette (0089838C): makes the palette of a text and a background colour current; the four last used are kept.
#include <list>
#include "cIGZGraphicSystem.h"

extern "C" void *__cdecl memset(void *, int, unsigned);
void RZFillDwords_0089838C(void *dest, unsigned value, unsigned count);   // 0x00910003

cIGZGraphicSystem *RZGetGraphicSystem();   // 0x00913C1A

typedef std::list<uint32_t *> PaletteList_0089838C;

class cGZFont_0089838C
{
public:
	void SetCurrentPalette(uint32_t color1, uint32_t color2);

	char pad_0x00[0xfc];
	uint32_t *palette;       // +0xfc
	PaletteList_0089838C palettes;    // +0x100
};

#pragma code_seg(".text$0089838C")
void cGZFont_0089838C::SetCurrentPalette(uint32_t color1, uint32_t color2)
{
	if (palette && palette[0x7f] == color1 && palette[0] == color2)
		return;

	for (PaletteList_0089838C::iterator it = palettes.begin(); it != palettes.end(); ++it)
	{
		uint32_t *table = *it;
		if (table[0x7f] == color1 && table[0] == color2)
		{
			if (it != palettes.begin())
			{
				palettes.erase(it);
				palettes.push_front(table);
			}
			palette = table;
			return;
		}
	}

	palette = new uint32_t[0x80];
	memset(palette, 0, 0x200);
	cIGZGraphicSystem *graphics = RZGetGraphicSystem();
	uint8_t r1, g1, b1, r2, g2, b2;
	graphics->ConvertNativeValueToRGB((uint16_t)color1, r1, g1, b1);
	graphics->ConvertNativeValueToRGB((uint16_t)color2, r2, g2, b2);
	for (int i = 0; i < 8; i++)
		palette[i] = color2;
	for (int k = 1; k < 16; k++)
	{
		uint32_t color;
		graphics->ConvertRGBValueToNative(color,
			r2 + (r1 - r2) * (k - 1) / 16,
			g2 + (g1 - g2) * (k - 1) / 16,
			b2 + (b1 - b2) * (k - 1) / 16);
		RZFillDwords_0089838C(&palette[k * 8], color, 8);
	}
	for (int i = 0x78; i < 0x80; i++)
		palette[i] = color1;

	if (palettes.size() >= 4)
		palettes.erase(--palettes.end());
	palettes.push_front(palette);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
