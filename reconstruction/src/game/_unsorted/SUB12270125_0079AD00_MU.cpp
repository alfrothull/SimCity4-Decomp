struct WinV_ad0_0079AD00 {
    virtual void s0_0079AD00(); virtual void s1(); virtual void s2(); virtual void s3_0079AD00(); virtual void s4_0079AD00(); virtual void s5_0079AD00(); virtual void s6_0079AD00(); virtual void s7_0079AD00();
    virtual void s8_0079AD00(); virtual void s9_0079AD00(); virtual void s10_0079AD00(); virtual void s11_0079AD00(); virtual void s12_0079AD00(); virtual void s13_0079AD00(); virtual void s14_0079AD00(); virtual void s15_0079AD00();
    virtual void s16_0079AD00(); virtual void s17_0079AD00(); virtual void s18_0079AD00(); virtual void s19_0079AD00(); virtual void s20_0079AD00(); virtual void s21_0079AD00(); virtual void s22_0079AD00(); virtual void s23_0079AD00();
    virtual void s24_0079AD00(); virtual void s25_0079AD00(); virtual void s26_0079AD00(); virtual void s27_0079AD00(); virtual void s28_0079AD00(); virtual void s29_0079AD00(); virtual void s30_0079AD00(); virtual void s31_0079AD00();
    virtual void s32_0079AD00(); virtual void s33_0079AD00(); virtual void s34_0079AD00(); virtual void s35_0079AD00(); virtual void s36_0079AD00(); virtual void s37_0079AD00(); virtual void s38_0079AD00(); virtual void s39_0079AD00();
    virtual void s40_0079AD00(); virtual void s41_0079AD00(); virtual void s42_0079AD00(); virtual void s43_0079AD00(); virtual void s44_0079AD00(); virtual void s45_0079AD00(); virtual void s46_0079AD00(); virtual void s47_0079AD00();
    virtual void s48_0079AD00(); virtual void s49_0079AD00(); virtual void s50_0079AD00(); virtual void s51_0079AD00(); virtual void s52_0079AD00(); virtual void s53_0079AD00(); virtual void s54_0079AD00();
    virtual void SetArea(int x0, int y0, int x1, int y1);
};
struct Tip_ad0_0079AD00 {
    void *vt;
    WinV_ad0_0079AD00 win;
    char pad_0x8[0xdc];
    int me4, me8, mec, mf0, mf4, mf8, mfc, m100;
    int m104, m108, m10c, m110, m114;
    unsigned m118;
    void Layout(int w, int h, int x, int y, int ymin, int ymax);
};
template <class T> inline const T &max_ad0_0079AD00(const T &a, const T &b) { return a < b ? b : a; }
#pragma code_seg(".text$0079AD00")
void Tip_ad0_0079AD00::Layout(int w, int h, int x, int y, int ymin, int ymax)
{
    int wd = mf0 - mf8 + me4;
    int ht = max_ad0_0079AD00(h, mf4) + me8 * 2;
    int left = x - mfc;
    y -= m100;
    int top = mf4 / 2 - ht / 2 + y;
    if (top < ymin)
        top = ymin;
    if (top > ymax - ht)
        top = ymax - ht;
    if (top > y - me8)
        top = y - me8;
    if (top < mf4 - ht + me8 + y)
        top = mf4 - ht + me8 + y;
    win.SetArea(left, top, left + wd, top + ht);
    m108 = wd - (me4 + w) / 2 - 1;
    m10c = (ht - h) / 2;
    m110 = m108 + w;
    m114 = m10c + h;
    m104 = y - top;
    m118 |= 1;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
