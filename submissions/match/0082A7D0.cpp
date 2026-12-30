#include <list>
#include <hash_map>
#include "cIGZDrawContext.h"
#include "cIGZGraphicSystem.h"
#include "cRZRect.h"

// codegen-only: width and height of a glyph are members of one object; known only from the bytes
struct cSize {
    int width, height;
    cSize(int w, int h) : width(w), height(h) {}
};

struct cGlyphPos { int x; int y; };
typedef std::hash_map<unsigned long, cGlyphPos> cGlyphPosMap;
typedef std::hash_map<unsigned long, cGlyphPosMap> cFontGlyphMap;

struct cGlyphImage {
    cRZRect rect;                             // +0x00
    unsigned char *mBits;                     // +0x10
    int mPitch;                               // +0x14
    int mWidth;                               // +0x18
    int mHeight;                              // +0x1c
    unsigned long mID;                        // +0x20
};

cIGZGraphicSystem *RZGetService0073283C();

struct cIGZTextRenderer {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual bool DrawGlyphs(unsigned long font, int a1, cGlyphImage *glyphs, unsigned count, int a4, unsigned long *color, const cRZRect *clip);
};

struct cGlyphCache {
    void *vtbl;
    int pad_0x04[3];
    cIGZBuffer *mSurface;                     // +0x10
    int mX;                                   // +0x14
    int mY;                                   // +0x18
    int mRowHeight;                           // +0x1c
    cFontGlyphMap mFonts;                     // +0x20
    cFontGlyphMap::iterator mCur;             // +0x34
    unsigned long mPalette[256];              // +0x3c
    cIGZTextRenderer *mFallback;              // +0x43c
    cIGZDrawContext *mContext;                // +0x440
    bool mUseFallback;                        // +0x444
    int mOffsetX;                             // +0x448
    int mOffsetY;                             // +0x44c

    cGlyphPos *AddGlyph(unsigned long font, const cGlyphImage *glyph, bool flushWhenFull);
    bool DrawGlyphs(unsigned long font, int a1, cGlyphImage *glyphs, unsigned count, int a4, unsigned long *color, const cRZRect *clip);
};

typedef std::list<const cGlyphImage *> GlyphList;

#pragma code_seg(".text$0082A7D0")
// Draws glyph images from the cache surface in batches of up to 64, the cached glyphs first. Missing ones are added
// once a pass has found nothing to draw.
bool cGlyphCache::DrawGlyphs(unsigned long font, int a1, cGlyphImage *glyphs, unsigned count, int a4, unsigned long *color, const cRZRect *clip)
{
    if (mUseFallback)
    {
        for (unsigned i = 0; i < count; i++)
            glyphs[i].rect.Offset(mOffsetX, mOffsetY);
        cRZRect offsetClip;
        if (clip)
        {
            offsetClip = *clip;
            offsetClip.Offset(mOffsetX, mOffsetY);
            clip = &offsetClip;
        }
        return mFallback->DrawGlyphs(font, a1, glyphs, count, a4, color, clip);
    }

    unsigned char red, green, blue;
    RZGetService0073283C()->ConvertNativeValueToRGB(*color, red, green, blue);
    unsigned long argb = 0xff00 + red;
    argb = (argb << 8) + green;
    argb = (argb << 8) + blue;
    mContext->SetColor(argb);
    mContext->PushTransform();
    if (clip)
        mContext->Clip(*clip);
    mContext->PushState();
    mContext->SetAlphaBlend(2);
    mContext->SetBltModulate(true);

    GlyphList pending;
    for (unsigned n = count; n != 0; n--)
        pending.push_back(glyphs++);

    bool addNew = false;
    bool flush = false;
    cGlyphPos *pos[64];
    const cGlyphImage *ready[64];
    while (!pending.empty())
    {
        int found = 0;
        cGlyphPos **posSlot = pos;
        const cGlyphImage **readySlot = ready;
        for (GlyphList::iterator it = pending.begin(); it != pending.end() && found < 64; ++it)
        {
            unsigned long id = (*it)->mID;
            *posSlot = 0;
            cGlyphPosMap::iterator p = mCur->second.find(id);
            if (p != mCur->second.end())
                *posSlot = &p->second;
            else if (addNew)
                *posSlot = AddGlyph(font, *it, flush);
            if (*posSlot)
            {
                *readySlot++ = *it;
                posSlot++;
                found++;
                it = pending.erase(it);
                flush = false;
                if (it == pending.end())
                    break;
            }
        }
        if (found)
        {
            addNew = false;
            flush = false;
            cGlyphPos **drawPos = pos;
            const cGlyphImage **drawReady = ready;
            for (int i = 0; i < found; i++, drawPos++, drawReady++)
            {
                const cGlyphImage *glyph = *drawReady;
                cGlyphPos *p = *drawPos;
                cSize size(glyph->rect.Width(), glyph->rect.Height());
                int x = p->x;
                int y = p->y;
                cRZRect src;
                src.left = x;
                src.right = x + size.width;
                src.top = y;
                src.bottom = y + size.height;
                mContext->Blt(mSurface, src, glyph->rect);
            }
        }
        else if (!addNew)
            addNew = true;
        else if (!flush)
            flush = true;
    }
    mContext->SetAlphaBlend(0);
    mContext->SetBltModulate(false);
    mContext->PopState();
    mContext->PopTransform();
    return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
