#include "gzcom.h"
// @place 00A64A60 ??_GcMpegBase@@UAEPAXI@Z
void MemFree(void*);
template<class T> struct RefPtr {
    T* p;
    RefPtr() : p(0) {}
    ~RefPtr() { if (p) p->Release(); }
};
struct Buf {
    void* b; void* e; void* c;
    Buf() : b(0), e(0), c(0) {}
    ~Buf() { if (b) MemFree(b); }
};
class cMpegBase {
public:
    cMpegBase();
    virtual void vfn_0x00();
    virtual void vfn_0x04();
    virtual void vfn_0x08();
    virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void vfn_0x14();
    virtual void vfn_0x18();
    virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void vfn_0x34();
    virtual void vfn_0x38();
    virtual void vfn_0x3c();
    virtual void vfn_0x40();
    virtual void vfn_0x44();
    virtual void vfn_0x48();
    virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual void vfn_0x54();
    virtual void vfn_0x58();
    virtual ~cMpegBase();                   // slot 0x5c
    virtual void vfn_0x60() = 0;
    virtual void vfn_0x64() = 0;
    virtual void vfn_0x68() = 0;
    virtual void vfn_0x6c() = 0;
    virtual void vfn_0x70() = 0;
    virtual void vfn_0x74() = 0;
    virtual void vfn_0x78() = 0;
    virtual void vfn_0x7c() = 0;
    virtual void vfn_0x80() = 0;
    virtual void vfn_0x84() = 0;
    int m4;
    RefPtr<cIGZUnknown> m8;
    char pad_0xc[0x24 - 0x0c];
    RefPtr<cIGZUnknown> m24;
    char pad_0x28[0x3d - 0x28];
    bool m3d;
    bool m3e;
    char pad_0x3f[0x50 - 0x3f];
    bool m50;
    char pad_0x51[0x84 - 0x51];
    bool m84;
    Buf m88;
    Buf m94;
    Buf ma0;
};
#pragma code_seg(".text$00A64840")
cMpegBase::cMpegBase() : m4(0), m3d(false), m3e(false), m50(false), m84(false) {}
#pragma code_seg(".text$00A648A0")
cMpegBase::~cMpegBase() {}
#pragma code_seg()
