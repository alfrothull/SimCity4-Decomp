#include <vector>
struct cIGZUnknown { virtual bool QueryInterface(unsigned riid, void **ppvObj) = 0; virtual unsigned AddRef() = 0; virtual unsigned Release() = 0; };
template<class T> struct cRZAutoRefCount { cRZAutoRefCount() : p(0) {} ~cRZAutoRefCount() { if (p) p->Release(); } T *p; };
struct cIGZMessageTarget2_0043F5A0 { virtual void vfn0_0x00_0043F5A0(); };
struct cIGZWinProc_0043F5A0 { virtual void vfn1_0x00_0043F5A0(); };
struct cISC4TutorialSystem_0043F5A0 { virtual void vfn2_0x00_0043F5A0(); };
struct cIGZCommandTarget_0043F5A0 { virtual void vfn4_0x00_0043F5A0(); };
extern void *DAT_00b20e88_0043F5A0;                          // the one tutorial system
// base at +0xc: registers the object here, clears the global in the integrated destructor (0x0043F6E0)
template <class T> struct TutorialSingleton_0043F5A0
{
    TutorialSingleton_0043F5A0() { DAT_00b20e88_0043F5A0 = static_cast<T *>(this); }
    virtual void vfn3_0x00_0043F5A0();
};
class cRZUnknown
{
public:
    cRZUnknown();                                   // 0x0090DA1E
    virtual bool QueryInterface(unsigned riid, void **ppvObj);
    virtual unsigned AddRef();
    virtual unsigned Release();
    virtual ~cRZUnknown();
    unsigned mRefCount;
};

class cSC4TutorialSystem_0043F5A0 : public cIGZMessageTarget2_0043F5A0, public cIGZWinProc_0043F5A0, public cISC4TutorialSystem_0043F5A0,
                           public TutorialSingleton_0043F5A0<cSC4TutorialSystem_0043F5A0>, public cIGZCommandTarget_0043F5A0, public cRZUnknown
{
public:
    cSC4TutorialSystem_0043F5A0();
    virtual void vfn0_0x00_0043F5A0();
    virtual void vfn1_0x00_0043F5A0();
    virtual void vfn2_0x00_0043F5A0();
    virtual void vfn3_0x00_0043F5A0();
    virtual void vfn4_0x00_0043F5A0();
    virtual bool QueryInterface(unsigned riid, void **ppvObj);
    virtual unsigned AddRef();
    virtual unsigned Release();
    bool b1c_0043F5A0, b1d_0043F5A0, b1e_0043F5A0, b1f_0043F5A0;
    int f20, f24, f28;
    bool b2c_0043F5A0, b2d_0043F5A0;
    // released and freed in this order by the integrated destructor (0x0043F6E0)
    cRZAutoRefCount<cIGZUnknown> f30;
    std::vector<int> f34;
    cRZAutoRefCount<cIGZUnknown> f40;
};
#pragma code_seg(".text$0043F5A0")
cSC4TutorialSystem_0043F5A0::cSC4TutorialSystem_0043F5A0()
    : b1c_0043F5A0(false), b1d_0043F5A0(false), b1e_0043F5A0(false), b1f_0043F5A0(false), f20(0), f24(-1), f28(3), b2c_0043F5A0(false), b2d_0043F5A0(false)
{
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
