struct IA;
struct IWin_0076A430 { virtual void s0_0076A430(); virtual void s1(); virtual void s2(); virtual void s3_0076A430(); virtual void s4_0076A430(); virtual void s5_0076A430(); virtual IA* V18(); virtual void s7_0076A430(); virtual void s8_0076A430(); virtual void s9_0076A430(); virtual void s10_0076A430(); virtual IWin_0076A430* V2C(); virtual void s12_0076A430(); virtual void s13_0076A430(); virtual void s14_0076A430(); virtual void s15_0076A430(); virtual void V40(IWin_0076A430* w); virtual void s17_0076A430(); virtual void s18_0076A430(); virtual void s19_0076A430(); virtual void s20_0076A430(); virtual void s21_0076A430(); virtual void s22_0076A430(); virtual void s23_0076A430(); virtual void s24_0076A430(); virtual void s25_0076A430(); virtual void s26_0076A430(); virtual void s27_0076A430(); virtual void s28_0076A430(); virtual void s29_0076A430(); virtual void s30_0076A430(); virtual void s31_0076A430(); virtual void s32_0076A430(); virtual void s33_0076A430(); virtual void s34_0076A430(); virtual void s35_0076A430(); virtual void s36_0076A430(); virtual void s37_0076A430(); virtual void s38_0076A430(); virtual void s39_0076A430(); virtual void s40_0076A430(); virtual void s41_0076A430(); virtual void s42_0076A430(); virtual void s43_0076A430(); virtual void s44_0076A430(); virtual void s45_0076A430(); virtual void s46_0076A430(); virtual void s47_0076A430(); virtual void s48_0076A430(); virtual void s49_0076A430(); virtual void s50_0076A430(); virtual void s51_0076A430(); virtual void s52_0076A430(); virtual void s53_0076A430(); virtual void s54_0076A430(); virtual void s55_0076A430(); virtual void s56_0076A430(); virtual void s57_0076A430(); virtual void s58_0076A430(); virtual void s59_0076A430(); virtual void s60_0076A430(); virtual void s61_0076A430(); virtual void s62_0076A430(); virtual void s63_0076A430(); virtual void s64_0076A430(); virtual void s65_0076A430(); virtual void s66_0076A430(); virtual bool V10C(int m); };
struct IA { virtual void s0_0076A430(); virtual void s1(); virtual void s2(); virtual void s3_0076A430(); virtual void s4_0076A430(); virtual void s5_0076A430(); virtual void s6_0076A430(); virtual void s7_0076A430(); virtual void s8_0076A430(); virtual void V24(int a, IWin_0076A430* window, int cancelled); };
struct IDlg_0076A430 { virtual void s0_0076A430(); virtual void AddRef(); virtual void Release(); virtual IWin_0076A430* GetWin(); virtual void s4_0076A430(); virtual void s5_0076A430(); virtual void s6_0076A430(); virtual void V1C(int a); };
struct G203O_0076A430 { virtual void s0_0076A430(); virtual void AddRef(); virtual void Release(); char pad[0x1c-4]; IDlg_0076A430* dialog; void EndDialog(bool accepted); };
#pragma code_seg(".text$0076A430")
void G203O_0076A430::EndDialog(bool accepted)
{
    if (dialog)
    {
        AddRef();
        dialog->V1C(0);
        IA *owner = dialog->GetWin()->V18();
        if (dialog->GetWin()->V10C(0x1000))
            owner->V24(0xf, dialog->GetWin(), !accepted);
        else
        {
            IDlg_0076A430 *closing = dialog;
            closing->GetWin()->V2C()->V40(closing->GetWin());
        }
        if (dialog)
        {
            IDlg_0076A430 *released = dialog;
            dialog = 0;
            released->Release();
        }
        Release();
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
