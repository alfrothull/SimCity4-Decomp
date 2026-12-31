// codegen-only: plain form tested (587 B, extra vtable stores). The root interface has no vtable stores in this object.
#define GZ_UNKNOWN_NOVTABLE
#include <list>
#include <map>
#include <string>
#include "cRZString.h"
#include "cIGZFont.h"
namespace _STL
{
// codegen-only: bodiless trait as in 0041E4B0.cpp, plain form tested (the string copies are expanded in place). The
// game's string range constructor (0x00408420) copies char by char, not with memmove as this STLport configuration does.
template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret(); };
}
#include "gzcom.h"

#include "cRZAutoRefCount.h"

class cIGZFontSystem_005D8330 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_005D8330();
	virtual void vfn_0x10_005D8330();
	virtual cIGZFont *GetFont(uint32_t fontID); // 0x14
};
cIGZFontSystem_005D8330 *GetFontSystem_005D8330(); // 0x913C72

// a pooled texture; its methods are not virtual
class cPooledTexture_005D8330
{
public:
	uint32_t Release(); // 0x8090E0
};

struct tTextSize_005D8330 { int32_t width, height; };
struct tTextRect_005D8330
{
	float left, top, right, bottom;
	tTextRect_005D8330(float l, float t, float r, float b) : left(l), top(t), right(r), bottom(b) {}
};
bool CreateTextureFromText_005D8330(const char *text, cPooledTexture_005D8330 **texture, cIGZFont *font_005D8330, tTextSize_005D8330 *size, tTextRect_005D8330 *textRect_005D8330,
	bool compressed); // 0x80AB90

class cIGZMessage_005D8330 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_005D8330();
	virtual uint32_t GetType(); // 0x10
};
class cIGZMessageTarget_005D8330
{
public:
	virtual bool DoMessage(cIGZMessage_005D8330 *message);
};

// the text of a glyph and the font_005D8330 that draws it
struct tGlyphKey_005D8330
{
	cRZString text;
	uint32_t fontID;
};
struct tGlyphKeyLess_005D8330
{
	bool operator()(const tGlyphKey_005D8330 &a, const tGlyphKey_005D8330 &b) const;
};
class cSC4GlyphTexture_005D8330
{
public:
	virtual void vfn_0x00_005D8330();
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	char pad_0x04[0x30 - 4];
	cRZAutoRefCount<cPooledTexture_005D8330> texture; // 0x30
};
struct tCachedStringTexture_005D8330
{
	cPooledTexture_005D8330 *texture;
	cIGZUnknown *info;
	int32_t size;
	bool used;
};

class cISC4GlyphTextureManager_005D8330
{
public:
	virtual void vfn_0x00_005D8330();
};
class cRZSystemService_005D8330
{
public:
	virtual void vfn_0x00_005D8330();
	char pad_0x04[0x18];
};

class cSC4GlyphTextureManager_005D8330 : public cISC4GlyphTextureManager_005D8330, public cRZSystemService_005D8330, public cIGZMessageTarget_005D8330
{
public:
	virtual bool DoMessage(cIGZMessage_005D8330 *message);

private:
	uint32_t refCount;                                                  // 0x24
	bool initialized;                                                   // 0x28
	std::map<tGlyphKey_005D8330, cSC4GlyphTexture_005D8330 *, tGlyphKeyLess_005D8330> glyphs;      // 0x2c
	std::list<tCachedStringTexture_005D8330> cachedStrings;                      // 0x38
	int32_t cacheLimit;                                                 // 0x3c
	int32_t cacheSize;                                                  // 0x40
	uint32_t lastTick;                                                  // 0x44
	int32_t cacheCount;                                                 // 0x48
};
extern void *DAT_00b43cd4_005D8330;

#pragma code_seg(".text$005D8330")
// The device was reset: drops the cached string textures and draws every glyph texture again.
bool cSC4GlyphTextureManager_005D8330::DoMessage(cIGZMessage_005D8330 *message)
{
	if (message->GetType() == 0x8acaa95f)
	{
		std::list<tCachedStringTexture_005D8330>::iterator last = cachedStrings.end();
		for (std::list<tCachedStringTexture_005D8330>::iterator it = cachedStrings.begin(); it != last; ++it)
		{
			it->texture->Release();
			it->info->Release();
		}
		cachedStrings.clear();
		cacheSize = 0;
		cacheCount = 0;
		if (!DAT_00b43cd4_005D8330)
			return true;
		std::map<tGlyphKey_005D8330, cSC4GlyphTexture_005D8330 *, tGlyphKeyLess_005D8330>::iterator lastGlyph = glyphs.end();
		for (std::map<tGlyphKey_005D8330, cSC4GlyphTexture_005D8330 *, tGlyphKeyLess_005D8330>::iterator glyph = glyphs.begin(); glyph != lastGlyph; ++glyph)
		{
			tGlyphKey_005D8330 key(glyph->first);
			cSC4GlyphTexture_005D8330 *glyphTexture = glyph->second;
			cRZAutoRefCount<cIGZFont> font_005D8330(GetFontSystem_005D8330()->GetFont(key.fontID));
			cRZString text(key.text);
			tTextSize_005D8330 size;
			tTextRect_005D8330 textRect_005D8330(0.0f, 0.0f, 1.0f, 1.0f);
			CreateTextureFromText_005D8330(text.ToChar(), (cPooledTexture_005D8330 **)glyphTexture->texture.AsPPVoid(), font_005D8330, &size, &textRect_005D8330, true);
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
