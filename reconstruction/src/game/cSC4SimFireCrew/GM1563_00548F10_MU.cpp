//@@block 00548F10
#include <vector>
#include <map>
#include <string>
#include "cS3DVector3.h"

struct RegPt_8F10_00548F10 { cS3DVector3 pos; int pad[4]; };
struct RegEff_8F10_00548F10 { std::vector<RegPt_8F10_00548F10> pts; };
struct RegKey_8F10_00548F10 { int tag; std::string s; int extra; RegKey_8F10_00548F10(const char *); bool operator<(const RegKey_8F10_00548F10 &o) const; };
typedef std::map<RegKey_8F10_00548F10, RegEff_8F10_00548F10> RegMap_8F10_00548F10;
struct Holder_8F10_00548F10 { char pad[0x18]; RegMap_8F10_00548F10 effects; };
struct Model_8F10_00548F10 { virtual void s0_00548F10(); virtual void s1(); virtual void s2(); virtual void s3_00548F10(); virtual void s4_00548F10(); virtual void s5_00548F10(); virtual void s6_00548F10(); virtual void s7_00548F10(); virtual void s8_00548F10(); virtual void s9_00548F10(); virtual void s10_00548F10(); virtual void s11_00548F10(); virtual void s12_00548F10(); virtual void s13_00548F10(); virtual void s14_00548F10(); virtual void s15_00548F10(); virtual void s16_00548F10(); virtual Holder_8F10_00548F10 *GetRegEffects(); };
extern const char *g_regpoint01_00548F10;
struct cSC4SimFireCrew_00548F10 {
    char pad[0x110];
    Model_8F10_00548F10 **model;
    char pad_0x114[0x284 - 0x114];
    std::vector<cS3DVector3> regPoints;
    void InitRegTranslationArray();
};
#pragma code_seg(".text$00548F10")
void cSC4SimFireCrew_00548F10::InitRegTranslationArray()
{
    Holder_8F10_00548F10 *h = (*model)->GetRegEffects();
    if (h)
    {
        RegMap_8F10_00548F10 &m = h->effects;
        RegKey_8F10_00548F10 key(g_regpoint01_00548F10);
        RegMap_8F10_00548F10::iterator it = m.find(key);
        if (it != m.end())
        {
            regPoints.clear();
            for (std::vector<RegPt_8F10_00548F10>::iterator p = (*it).second.pts.begin(); p != (*it).second.pts.end(); ++p)
            {
                cS3DVector3 v = p->pos;
                regPoints.push_back(v);
            }
        }
    }
}
#pragma code_seg()




