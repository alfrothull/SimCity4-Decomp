#include <hash_map>

struct cGlyphPos_0082A2F0 { int x; int y; };
typedef std::hash_map<unsigned long, cGlyphPos_0082A2F0> cGlyphPosMap_0082A2F0;
typedef std::hash_map<unsigned long, cGlyphPosMap_0082A2F0> cFontGlyphMap_0082A2F0;

struct PixelFormat_0082A010 {
    unsigned long format;
    unsigned long bits;
    PixelFormat_0082A010(unsigned long f, unsigned long b) : format(f), bits(b) {}
    PixelFormat_0082A010(const PixelFormat_0082A010& o) : format(o.format), bits(o.bits) {}
};

struct cIGZSurface_0082A010 {
    virtual bool QueryInterface(unsigned long, void**);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual bool Init(unsigned long width, unsigned long height, PixelFormat_0082A010 format);
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual PixelFormat_0082A010 GetPixelFormat();   // +0x3c
};

struct cIGZCOM_0082A010 {
    virtual bool QueryInterface(unsigned long, void**);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual bool GetClassObject(unsigned long clsid, unsigned long iid, void** out);
};
cIGZCOM_0082A010* GZCOM();   // 0x0090DDF1

template <class T> class cRZAutoRefCount_0082A010
{
public:
    T *operator->() const { return mpObject; }
    void **AsPPVoid()
    {
        if (mpObject) {
            T *old = mpObject;
            mpObject = 0;
            old->Release();
        }
        return reinterpret_cast<void **>(&mpObject);
    }
private:
    T *mpObject;
};

struct cGlyphCache_0082A010 {
    void *vtbl;
    int pad_0x04;
    unsigned long mSurfaceWidth;            // +0x08
    unsigned long mSurfaceHeight;           // +0x0c
    cRZAutoRefCount_0082A010<cIGZSurface_0082A010> mSurface;  // +0x10
    int mX;                                 // +0x14
    int mY;                                 // +0x18
    int mRowHeight;                         // +0x1c
    cFontGlyphMap_0082A2F0 mFonts;          // +0x20
    cFontGlyphMap_0082A2F0::iterator mCur;  // +0x34
    unsigned long mPalette[256];            // +0x3c
    void Reset();
};

#pragma code_seg(".text$0082A010")
void cGlyphCache_0082A010::Reset()
{
    cIGZCOM_0082A010* com = GZCOM();
    if (com->GetClassObject(0xc470d325, 0x20732180, mSurface.AsPPVoid())) {
        mSurface->Init(mSurfaceWidth, mSurfaceHeight, PixelFormat_0082A010(7, 0x10));
        unsigned long aBits, rBits, gBits, bBits;
        switch (mSurface->GetPixelFormat().format) {
        case 6: aBits = 1; rBits = 5; gBits = 5; bBits = 5; break;
        case 5: aBits = 0; rBits = 5; gBits = 6; bBits = 5; break;
        case 4: aBits = 0; rBits = 5; gBits = 5; bBits = 5; break;
        case 7: aBits = 4; rBits = 4; gBits = 4; bBits = 4; break;
        case 8: aBits = 8; rBits = 8; gBits = 8; bBits = 8; break;
        case 9: aBits = 8; rBits = 8; gBits = 8; bBits = 8; break;
        default: aBits = 8; rBits = 8; gBits = 8; bBits = 8; break;
        }
        unsigned long alphaBits = 0x100 - (0x100u >> aBits);
        unsigned long scale = 0xffffffff / ((1 << aBits) - 1);
        unsigned long shift = 32 - bBits - gBits - rBits - aBits;
        unsigned long bMask = (1 << bBits) - 1;
        unsigned long gMask = ((1 << gBits) - 1) << bBits;
        unsigned long rMask = ((1 << rBits) - 1) << (gBits + bBits);
        unsigned long aMask = ((1 << aBits) - 1) << (rBits + gBits + bBits);
        for (int i = 0; i < 256; i++)
            mPalette[i] = (((i & alphaBits) * scale >> shift) & aMask) + rMask + gMask + bMask;
    }
    mX = 0;
    mY = 0;
    mRowHeight = 0;
    mFonts.clear();
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
