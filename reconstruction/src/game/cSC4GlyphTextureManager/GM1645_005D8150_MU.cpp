#include "cIGZFont.h"
#include "gzcom.h"
//@@block 005D8150
struct cIGZString : cIGZUnknown {};
struct d16Draw_005D8150 { virtual void s0_005D8150(); virtual void s1(); virtual void s2(); virtual void s3_005D8150(); virtual void s4_005D8150(); virtual cIGZFont *GetFont(unsigned int id); };
d16Draw_005D8150 *d16GetDraw_005D8150();
void *operator new(unsigned int);
template <class T> struct cRZAutoRefCount {
    T *p;
    __forceinline cRZAutoRefCount(T *x) : p(x) { if (p) p->AddRef(); }
    __forceinline ~cRZAutoRefCount() { if (p) p->Release(); }
    __forceinline cRZAutoRefCount &operator=(const cRZAutoRefCount &o) {
        if (&o != this) { T *old = p; if (o.p != old) { if (o.p) o.p->AddRef(); p = o.p; if (old) old->Release(); } }
        return *this;
    }
    __forceinline cRZAutoRefCount &operator=(T *x) {
        T *old = p; if (x != old) { if (x) x->AddRef(); p = x; if (old) old->Release(); }
        return *this;
    }
    operator T *() const { return p; }
};
struct cRZString { virtual void s0_005D8150(); virtual void s1(); virtual void s2(); virtual void s3_005D8150(); virtual void s4_005D8150(); virtual void s5_005D8150(); virtual void s6_005D8150(); virtual void s7_005D8150(); virtual void s8_005D8150(); virtual void s9_005D8150(); virtual void s10_005D8150(); virtual void s11_005D8150(); virtual void s12_005D8150(); virtual void FromIGZStr(const cIGZString &); char pad_0xad[0xf]; };
struct cSC4GlyphTextureManager_005D8150;
struct cSC4StringTextureInfo_005D8150 : cIGZUnknown {
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
    unsigned short width;
    unsigned short height;
    int f8;
    cRZAutoRefCount<cSC4GlyphTextureManager_005D8150> owner;
    cRZString text;
    cRZAutoRefCount<cIGZFont> font;
    cSC4StringTextureInfo_005D8150();
};
struct cSC4GlyphTextureManager_005D8150 : cIGZUnknown {
    bool CreateStringTexture(unsigned int fontId, const cIGZString &text, cSC4StringTextureInfo_005D8150 **out);
    void CalcStringTextureSize_005D8150(const cIGZString &text, cIGZFont *font, unsigned short *w, unsigned short *h);
};
#pragma code_seg(".text$005D8150")
bool cSC4GlyphTextureManager_005D8150::CreateStringTexture(unsigned int fontId, const cIGZString &text, cSC4StringTextureInfo_005D8150 **out)
{
    {
        cRZAutoRefCount<cIGZFont> font(d16GetDraw_005D8150()->GetFont(fontId));
        {
            cSC4StringTextureInfo_005D8150 *info = new cSC4StringTextureInfo_005D8150;
            info->AddRef();
            info->owner = this;
            info->text.FromIGZStr(text);
            info->font = font;
            {
                unsigned short h;
                unsigned short w;
                CalcStringTextureSize_005D8150(text, font, &w, &h);
                info->width = w;
                unsigned short c_1 = info->height;
                info->height = h;
            }
            *out = info;
        }
    }
    return true;
}
#pragma code_seg()


