

// nSC4UI::AlignWindowToWindow_0078DB20 (id overload) rewrite
extern "C" char* __cdecl strchr(const char*, int);
unsigned long __cdecl RZAtoUint32HexA_0078DB20(const char* s);
struct cIGZString { virtual void q0_0078DB20(); virtual void q1_0078DB20(); virtual void q2_0078DB20(); virtual void q3_0078DB20(); virtual void q4_0078DB20(); virtual const char* ToChar(); virtual const char* Data(); virtual unsigned int Strlen(); };
struct cRZRect { int left, top, right, bottom; int Width() const { return right - left; } int Height() const { return bottom - top; } };
struct cIGZWin { virtual void w0_0078DB20(); virtual void w1_0078DB20(); virtual void w2_0078DB20(); virtual void w3_0078DB20(); virtual void w4_0078DB20(); virtual void w5_0078DB20(); virtual void w6_0078DB20(); virtual void w7_0078DB20(); virtual void w8_0078DB20(); virtual void w9_0078DB20(); virtual void w10_0078DB20(); virtual void w11_0078DB20(); virtual void w12_0078DB20(); virtual void w13_0078DB20(); virtual void w14_0078DB20(); virtual void w15_0078DB20(); virtual void w16_0078DB20(); virtual void w17_0078DB20(); virtual void w18_0078DB20(); virtual void w19_0078DB20(); virtual void w20_0078DB20(); virtual void w21_0078DB20(); virtual void w22_0078DB20(); virtual void w23_0078DB20(); virtual void w24_0078DB20(); virtual void w25_0078DB20(); virtual void w26_0078DB20(); virtual void w27_0078DB20(); virtual void w28_0078DB20(); virtual void w29_0078DB20(); virtual void w30_0078DB20(); virtual void w31_0078DB20(); virtual void w32_0078DB20(); virtual void w33_0078DB20(); virtual void w34_0078DB20();  virtual cIGZWin* GetChildWindowFromIDRecursive(unsigned long id); virtual void w36_0078DB20(); virtual void w37_0078DB20(); virtual void w38_0078DB20(); virtual void w39_0078DB20(); virtual void w40_0078DB20(); virtual void w41_0078DB20(); virtual void w42_0078DB20(); virtual void w43_0078DB20(); virtual void w44_0078DB20(); virtual void w45_0078DB20(); virtual void w46_0078DB20(); virtual void w47_0078DB20(); virtual void w48_0078DB20(); virtual void w49_0078DB20();  virtual const cRZRect& GetAreaAbsolute(); virtual void w51_0078DB20(); virtual void w52_0078DB20(); virtual void w53_0078DB20(); virtual void w54_0078DB20(); virtual void w55_0078DB20(); virtual void w56_0078DB20();  virtual void GZWinOffset(int x, int y); virtual void w58_0078DB20(); virtual void w59_0078DB20(); virtual void w60_0078DB20(); virtual void w61_0078DB20(); virtual void w62_0078DB20(); virtual void w63_0078DB20(); virtual void w64_0078DB20(); virtual void w65_0078DB20(); virtual void w66_0078DB20(); virtual void w67_0078DB20(); virtual void w68_0078DB20(); virtual void w69_0078DB20(); virtual void w70_0078DB20(); virtual void w71_0078DB20(); virtual void w72_0078DB20();  virtual cIGZString* GetCaption(); };
struct cIGZWinMgr { virtual void a0_0078DB20(); virtual void a1_0078DB20(); virtual void a2(); virtual cIGZWin* GetMainWindow(); };
cIGZWinMgr* __cdecl RZGetWinMgr();
bool __cdecl AlignWindowToWindow_0078DB20(cIGZWin* a, cIGZWin* b, cIGZWin* c);
#pragma code_seg(".text$0078DB20")
bool __cdecl AlignWindowToWindow_0078DB20(unsigned long id1, unsigned long id2, unsigned long id3, cIGZWin* parent)
{
    if (parent == 0)
        parent = RZGetWinMgr()->GetMainWindow();
    cIGZWin* w1_0078DB20 = parent->GetChildWindowFromIDRecursive(id1);
    cIGZWin* w2_0078DB20 = w1_0078DB20->GetChildWindowFromIDRecursive(id2);
    if (w2_0078DB20 != 0) {
        if (id3 == 0) {
            cIGZString* s = w2_0078DB20->GetCaption();
            if (s->Strlen() >= 3 && s->Data()[0] == '-') {
                const char* v = strchr("tmb", s->Data()[1]);
                const char* h = strchr("lcr", s->Data()[2]);
                if (v != 0 && h != 0) {
                    cRZRect area = RZGetWinMgr()->GetMainWindow()->GetAreaAbsolute();
                    cRZRect windowArea = w2_0078DB20->GetAreaAbsolute();
                    w1_0078DB20->GZWinOffset((area.Width() - windowArea.Width()) * (h - "lcr") / 2 - windowArea.left,
                                    (area.Height() - windowArea.Height()) * (v - "tmb") / 2 - windowArea.top);
                }
                return true;
            }
            id3 = RZAtoUint32HexA_0078DB20(s->ToChar());
            if (id3 == 0)
                return false;
        }
        cIGZWin* w3_0078DB20 = parent->GetChildWindowFromIDRecursive(id3);
        if (w3_0078DB20 != 0)
            return AlignWindowToWindow_0078DB20(w1_0078DB20, w2_0078DB20, w3_0078DB20);
    }
    return false;
}



// submitted: draft1-c; model claude-opus-5-5
// improves: 0078DB20
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
