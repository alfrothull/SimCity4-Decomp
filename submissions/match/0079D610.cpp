// Deleting destructor of the intro video screen: shuts the window down, then destroys the member at +0xe8 and
// the window base. The class is a template only so that the compiler emits the function in this file.
#define VFN4(n) virtual void vfn_0x##n##0(); virtual void vfn_0x##n##4(); virtual void vfn_0x##n##8(); virtual void vfn_0x##n##c();
class cGZWin_0079D610                       // interface slots up to the destructor at +0x250
{
public:
    VFN4(0)
    virtual void vfn_0x10();
    virtual bool Shutdown();                // +0x14
    virtual void vfn_0x18(); virtual void vfn_0x1c();
    VFN4(2) VFN4(3) VFN4(4) VFN4(5) VFN4(6) VFN4(7) VFN4(8) VFN4(9) VFN4(a) VFN4(b) VFN4(c) VFN4(d)
    VFN4(e) VFN4(f) VFN4(10) VFN4(11) VFN4(12) VFN4(13) VFN4(14) VFN4(15) VFN4(16) VFN4(17) VFN4(18) VFN4(19)
    VFN4(1a) VFN4(1b) VFN4(1c) VFN4(1d) VFN4(1e) VFN4(1f) VFN4(20) VFN4(21) VFN4(22) VFN4(23) VFN4(24)
    virtual ~cGZWin_0079D610();             // +0x250, 0x0099E1A2
private:
    char pad_0x04[0xe8 - 4];
};
#undef VFN4
class cRZTimer_0079D610                     // destructor 0x00A6D837 (a single ret)
{
public:
    ~cRZTimer_0079D610();
private:
    char pad_0x00[0x18];
};
template <int I> class cSC4WinIntroVideoScreen_0079D610 : public cGZWin_0079D610   // vtable 0x00AB78F0
{
public:
    virtual bool Shutdown();                // 0x0079CF50
    virtual ~cSC4WinIntroVideoScreen_0079D610() { Shutdown(); }
    static void operator delete(void *);    // 0x005E5620
private:
    cRZTimer_0079D610 mTimer;                // +0xe8
};
template class cSC4WinIntroVideoScreen_0079D610<0>;
// @place 0079D610 ??_G?$cSC4WinIntroVideoScreen_0079D610@$0A@@@UAEPAXI@Z
// submitted: alfrothull; model claude-opus-5-6
