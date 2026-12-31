// flags: o1
// HTML colour parsing: named colours (the 16 HTML 4 names) and "#RRGGBB" to
// a BGRA dword. IsHexDigit is a register-convention helper of the original,
// so it lives in this file with its caller.
#include <string>
#include <stdlib.h>
#include "gzcom.h"
#include "cRZString.h"
#include "cIGZGraphicSystem.h"

struct GColor
{
	unsigned char b, g, r, a;
};

void ParseHtmlColor(const cRZString &name, unsigned *out);   // 0x0090AA54
cIGZGraphicSystem *RZGetGraphicSystem();   // 0x00913C1A

// two attribute setter classes of the HTML items (names inferred)
class cHtmlColorItemA
{
public:
	void SetBgColor(const unsigned *c);         // 0x008FE5D1
	void SetColor44(const cRZString &name);     // 0x008FE64E
	char pad_0xad[0x2c];
	unsigned *bg2c;
};
class cHtmlColorItemB
{
public:
	void SetColor34(const cRZString &name);     // 0x008FE68F
	char pad_0xad[0x34];
	unsigned color34;
	bool flag38;
};
class cHtmlColorItemC
{
public:
	char pad_0xad[0x44];
	unsigned color44;
	bool flag48;
};

#pragma code_seg(".text$008FE5D1")
void cHtmlColorItemA::SetBgColor(const unsigned *c)
{
	bg2c = new unsigned(0xFF000000);
	*bg2c = *c;
}

#pragma code_seg(".text$008FE64E")
void cHtmlColorItemA::SetColor44(const cRZString &name)
{
	GColor c;
	*(unsigned *)&c = 0xFF000000;
	ParseHtmlColor(name, (unsigned *)&c);
	((cHtmlColorItemC *)this)->color44 = RZGetGraphicSystem()->ConvertRGBValueToNative(*(unsigned *)&c.r, *(unsigned *)&c.g, *(unsigned *)&c.b);
	((cHtmlColorItemC *)this)->flag48 = true;
}

#pragma code_seg(".text$008FE68F")
void cHtmlColorItemB::SetColor34(const cRZString &name)
{
	GColor c;
	*(unsigned *)&c = 0xFF000000;
	ParseHtmlColor(name, (unsigned *)&c);
	color34 = RZGetGraphicSystem()->ConvertRGBValueToNative(*(unsigned *)&c.r, *(unsigned *)&c.g, *(unsigned *)&c.b);
	flag38 = true;
}
#pragma code_seg()
