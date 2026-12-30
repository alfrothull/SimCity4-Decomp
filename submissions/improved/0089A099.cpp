// flags: o1
// Text measuring methods of the font class (inferred; slots are named by use).
#include "gzcom.h"
#include "cRZRect.h"

int __cdecl Fn009106A9(const char *text, uint32_t length, int encoding);   // 0x009106A9: byte length of the next character

struct sRect
{
	int left, top, right, bottom;
};

class cTextFont;
class cListener
{
public:
	virtual void s0();
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void v3(cTextFont *f);
	virtual void v4(cTextFont *f);
	virtual bool v5(cTextFont *f, uint32_t x, uint32_t kind);                             // begins drawing on a surface
	virtual void v6(cTextFont *f, uint32_t x, uint32_t kind);
	virtual void DrawQuads(cTextFont *f, uint32_t surface, struct sGlyphQuad *quads, uint32_t count, uint32_t kind, const void *colors, const sRect *clip);   // +0x1C, our name
};

// Place of a glyph in the bitmap and its metrics.
struct CachedBitmapDataDetail
{
	int left, top, right, bottom;
	int16_t originX, originY;   // +0x10, +0x12
	int16_t advance;            // +0x14
};
struct CachedBitmapData
{
	int unk_0x00;
	int bits;                   // +0x04, an address
	uint32_t width, height;     // +0x08, +0x0C
	int pitch;                  // +0x10
};
struct sGlyphQuad
{
	int left, top, right, bottom;   // destination
	int src;                        // +0x10: address of the first texel
	int pitch;                      // +0x14
	int width, height;              // +0x18, +0x1C
	uint32_t ch;                    // +0x20
};
class cGlyphQuadVec
{
public:
	sGlyphQuad *first;
	sGlyphQuad *last;
	sGlyphQuad *cap;
	uint32_t size() const { return last - first; }
	void resize(uint32_t n);   // 0x00899A73
};

uint32_t RZFontKind(int k);   // 0x00896B2C

class cTextFont
{
public:
	virtual void s0();
	virtual void s1();
	virtual void s2();
	virtual void s3();
	virtual void s4();
	virtual void s5();
	virtual void s6();
	virtual void s7();
	virtual void s8();
	virtual void s9();
	virtual void s10();
	virtual void s11();
	virtual void s12();
	virtual void s13();
	virtual void s14();
	virtual void s15();
	virtual void s16();
	virtual void s17();
	virtual void s18();
	virtual void s19();
	virtual void s20();
	virtual void s21();
	virtual void s22();
	virtual void s23();
	virtual void s24();
	virtual void s25();
	virtual void s26();
	virtual void s27();
	virtual void s28();
	virtual void s29();
	virtual void s30();
	virtual void s31();
	virtual void s32();
	virtual void s33();
	virtual void s34();
	virtual uint32_t LineHeight();                                                       // slot 35 (+0x8C)
	virtual void s36();
	virtual uint32_t v37(uint32_t a, uint32_t b);                                        // slot 37 (+0x94)
	virtual uint32_t v38();                                                              // slot 38 (+0x98)
	virtual void s39();
	virtual void s40();
	virtual uint32_t v41(const char *text, uint32_t len, uint32_t a, uint32_t b, uint32_t c);   // slot 41 (+0xA4)
	virtual uint32_t v42(uint32_t a, uint32_t b);                                        // slot 42 (+0xA8)
	virtual uint32_t v43(const char *text, uint32_t len, uint32_t c);                    // slot 43 (+0xAC)
	virtual uint32_t v44(const char *text, uint32_t len, uint32_t c);                    // slot 44 (+0xB0)
	virtual void s45();
	virtual void s46();
	virtual void s47();
	virtual uint32_t Width(const char *text, uint32_t n);                                // slot 48 (+0xC0)
	virtual void s49();
	virtual void s50();
	virtual bool DrawTextLine(uint32_t surface, int x, int y, const uint16_t *text, uint32_t length,
	                          uint32_t color, uint32_t shadow, const sRect *clip, cRZPoint *position);   // slot 51 (+0xCC)
	virtual void s52();
	virtual void s53();
	virtual void s54();
	virtual void s55();
	virtual void s56();
	virtual void s57();
	virtual void s58();
	virtual CachedBitmapData *GetAppropriateCachedBitmapData();                          // slot 59 (+0xEC)
	virtual CachedBitmapDataDetail *GetCharData(uint32_t ch);                            // slot 60 (+0xF0)

	uint32_t CalculateCharsToFitInWidth(const char *text, uint32_t length, uint32_t maxWidth, uint32_t *outWidth);
	uint32_t CalculateNumberOfLines(const char *text, uint32_t length, uint32_t unused);
	uint32_t CalculateWidthOfLines(const char *text, uint32_t length, uint32_t target);
	void CalculateTextArea(const char *text, uint32_t length, sRect *r, bool wrap, bool fit);
	void TextArea(const char *text, uint32_t n, sRect *out);
	void SetRenderer(cListener *p);
	bool LockSurfaceForFontUse(uint32_t x);
	bool UnlockSurfaceForFontUse(uint32_t x);
	void Convert(const void *text, uint32_t length, const uint16_t **outText, uint32_t *outLength, int bufferIndex, bool clear);   // 0x00899BCA
	void SetCurrentPalette(uint32_t color1, uint32_t color2);   // 0x0089838C
	bool DrawTextParagraph(uint32_t surface, const sRect &rect, const uint16_t *text, uint32_t length, int align,
	                       uint32_t color, uint32_t shadow, const sRect *clip, cRZPoint *position);

	bool open;      // +0x04
	char pad_0x5[0x44 - 5];
	uint32_t defaultColor;   // +0x44
	char pad_0x48[0x4c - 0x48];
	int m4c;        // +0x4C
	int m50;        // +0x50
	char pad_0x54[0x74 - 0x54];
	int charSpacing;   // +0x74
	int baseline;   // +0x78
	int encoding;   // +0x7C
	int m80;        // +0x80
	char pad_0x84[0x8c - 0x84];
	cListener *m8c; // +0x8C
	char pad_0x90[0xe4 - 0x90];
	uint32_t defaultChar;   // +0xE4
	char pad_0xe8[0xf0 - 0xe8];
	cGlyphQuadVec quads;    // +0xF0
	const void *palette;    // +0xFC
};

#pragma code_seg(".text$00896808")
uint32_t cTextFont::CalculateCharsToFitInWidth(const char *text, uint32_t length, uint32_t maxWidth, uint32_t *outWidth)
{
	uint32_t pos = 0;
	uint32_t width = 0;
	uint32_t prevPos = 0;
	uint32_t prevWidth = 0;
	if (length > 0)
	{
	top:
		if (width < maxWidth)
		{
			prevWidth = width;
			prevPos = pos;
			int n;
			if (encoding == 0x10)
				n = Fn009106A9(text + pos * 2, length - pos, encoding);
			else
				n = Fn009106A9(text + pos, length - pos, encoding);
			pos += n;
			width = Width(text, pos);
			if (pos < length)
				goto top;
		}
		if (width > maxWidth)
		{
			pos = prevPos;
			width = prevWidth;
		}
	}
	if (outWidth)
		*outWidth = width;
	return pos;
}

#pragma code_seg(".text$00896886")
uint32_t cTextFont::CalculateNumberOfLines(const char *text, uint32_t length, uint32_t p)
{
	uint32_t count = 0;
	if (!p)
		p = 1;
	const char *end = (encoding == 0x10) ? text + length * 2 : text + length;
	while (text < end)
	{
		uint32_t n = v41(text, length, p, 0, 2);
		if (encoding == 0x10)
			text += n * 2;
		else
			text += n;
		length -= n;
		count++;
	}
	return count;
}

#pragma code_seg(".text$008968EB")
uint32_t cTextFont::CalculateWidthOfLines(const char *text, uint32_t length, uint32_t target)
{
	uint32_t want = target / LineHeight();
	uint32_t lo = 2;
	uint32_t hi = 400;
	do
	{
		uint32_t mid = (hi + lo) >> 1;
		uint32_t r = v43(text, length, mid * 10);
		if (r > want)
			lo = mid + 1;
		else
		{
			if (lo == hi)
				return lo * 10;
			hi = mid;
		}
	} while (lo <= hi);
	return 0;
}

#pragma code_seg(".text$00896957")
void cTextFont::CalculateTextArea(const char *text, uint32_t length, sRect *r, bool wrap, bool fit)
{
	int x1;
	if (length == 0 || text == 0)
		x1 = r->left;
	else
	{
		if (wrap)
		{
			if (fit)
			{
				uint32_t lh = LineHeight();
				r->bottom = lh * v43(text, length, r->right - r->left) + r->top;
				return;
			}
			int w = v44(text, length, r->bottom - r->top);
			int l = r->left;
			r->right = l + w;
			return;
		}
		x1 = r->left + Width(text, length);
	}
	r->right = x1;
	r->bottom = LineHeight() + r->top;
}

#pragma code_seg(".text$008969F2")
void cTextFont::TextArea(const char *text, uint32_t n, sRect *out)
{
	uint32_t h = v37(0, 0);
	out->left = 0;
	out->top = 0;
	out->right = 0;
	out->bottom = h;
	out->right = Width(text, n);
}

#pragma code_seg(".text$00896B2C")
uint32_t RZFontKind(int k)
{
	switch (k)
	{
	case 1: return 1;
	case 2: return 2;
	case 3: return 3;
	default: return 1;
	}
}

#pragma code_seg(".text$00896B45")
void cTextFont::SetRenderer(cListener *p)
{
	if (p != m8c)
	{
		if (p)
		{
			p->AddRef();
			p->v3(this);
		}
		if (m8c)
		{
			m8c->v4(this);
			m8c->Release();
		}
		m8c = p;
	}
}

#pragma code_seg(".text$00896B8E")
bool cTextFont::LockSurfaceForFontUse(uint32_t x)
{
	if (m80 == 0)
		m8c->v5(this, x, RZFontKind(m4c));
	m80++;
	return true;
}

#pragma code_seg(".text$00896BC2")
bool cTextFont::UnlockSurfaceForFontUse(uint32_t x)
{
	if (m80 == 1)
		m8c->v6(this, x, RZFontKind(m4c));
	m80--;
	return true;
}

#pragma code_seg(".text$0089A099")
// Draws one line of text: a textured quad for each visible glyph, handed to the renderer in one call.
bool cTextFont::DrawTextLine(uint32_t surface, int x, int y, const uint16_t *text, uint32_t length,
                             uint32_t color, uint32_t shadow, const sRect *clip, cRZPoint *position)
{
	bool result = open;
	if (result && length)
	{
		const uint16_t *chars;
		Convert(text, length, &chars, &length, 1, false);
		const uint16_t *p = chars;
		int penX = x;
		int penY = y;
		int mode = m4c;
		CachedBitmapData *page = GetAppropriateCachedBitmapData();
		if (mode == 2)
		{
			if (shadow == 0x8000000)
			{
				mode = m50;
				if (mode == 2)
					shadow = (color != 0) - 1;
			}
			SetCurrentPalette(color, shadow);
		}
		if (color == 0x8000000)
			color = defaultColor;
		bool pushed = false;
		if (surface && m80 == 0)
		{
			if (!m8c->v5(this, surface, RZFontKind(mode)))
				return false;
			m80++;
			pushed = true;
		}
		if (position)
		{
			penX = position->x;
			penY = position->y;
		}
		if (quads.size() < length)
			quads.resize(length);
		sGlyphQuad *first = quads.first;
		uint32_t count = 0;
		uint32_t i;
		for (i = 0; i < length; i++)
			GetCharData(p[i]);
		sGlyphQuad *q = first;
		for (i = 0; i < length; i++, p++)
		{
			uint32_t ch = *p;
			CachedBitmapDataDetail *g = GetCharData(ch);
			if (!g)
			{
				ch = defaultChar;
				g = GetCharData(ch);
				if (!g)
					continue;
			}
			// codegen-only: width and height each in two statements; known only from the bytes
			int w = g->right;
			w -= g->left;
			int h = g->bottom;
			h -= g->top;
			q->left = g->originX + penX;
			q->top = g->originY + baseline + penY;
			q->right = q->left + w;
			q->bottom = q->top + h;
			if ((!clip || (q->left < clip->right && q->top < clip->bottom && q->right > clip->left && q->bottom > clip->top)) && w && h)
			{
				q->src = page->pitch * g->top + page->bits + g->left;
				count++;
				q->pitch = page->pitch;
				q->width = w;
				q->height = h;
				q->ch = ch;
				q++;
			}
			penX += g->advance + charSpacing;
		}
		if (surface && count)
			m8c->DrawQuads(this, surface, first, count, RZFontKind(mode), mode == 2 ? palette : &color, clip);
		if (position)
		{
			position->x = penX;
			position->y = penY;
		}
		if (pushed)
		{
			m8c->v6(this, surface, RZFontKind(mode));
			m80--;
		}
	}
	return result;
}

#pragma code_seg(".text$0089A35B")
bool cTextFont::DrawTextParagraph(uint32_t surface, const sRect &rect, const uint16_t *text, uint32_t length, int align,
                                  uint32_t color, uint32_t shadow, const sRect *clip, cRZPoint *position)
{
	bool ok = open;
	if (ok && length)
	{
		uint32_t count;
		Convert(text, length, &text, &count, 0, false);
		int savedEncoding = encoding;
		encoding = 0x10;                                    // the converted text is UTF-16
		bool begun = false;
		if (surface && m80 == 0)
		{
			if (!m8c->v5(this, surface, RZFontKind(m4c)))
			{
				encoding = savedEncoding;
				return false;
			}
			m80++;
			begun = true;
		}
		int x = rect.left;
		int y = rect.top;
		int lineHeight = LineHeight();
		cRZPoint *linePosition = 0;
		cRZPoint start;
		int width = rect.right - rect.left;
		const uint16_t *end = text + count;
		if (width > 0)
		{
			if (position && position->x != rect.left)
				x = position->x;
			while (y < rect.bottom && text < end)
			{
				int lineLength = v41((const char *)text, count, width, 0, 2);
				switch (align)
				{
				case 0:
					x = rect.left;
					break;
				case 1:
					x = width / 2 - (int)Width((const char *)text, lineLength) / 2 + rect.left;
					break;
				case 2:
					x = rect.right - Width((const char *)text, lineLength);
					break;
				}
				if (position)
				{
					start.x = x;
					start.y = y;
					linePosition = &start;
				}
				if (surface)
				{
					int visible = lineLength;               // without the line break
					while (visible > 0)
					{
						int last = text[visible - 1];       // (compared as a full register in the binary)
						if (last != '\n' && last != '\r')
							break;
						visible--;
					}
					if (visible)
						DrawTextLine(surface, x, y, text, visible, color, shadow, clip, linePosition);
				}
				count -= lineLength;
				text += lineLength;
				y += lineHeight;
			}
			if (position)
				*position = start;
		}
		if (begun)
		{
			m8c->v6(this, surface, RZFontKind(m4c));
			m80--;
		}
		encoding = savedEncoding;
	}
	return ok;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 0089A099
// needs-merge-with: src/o1/cGZFont/TextFont2.cpp
