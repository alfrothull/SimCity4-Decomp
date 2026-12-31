//@@block 007A54D0
#include <vector>
#include <algorithm>
#include "cIGZMessageTarget2.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V1 V16 V16
template <class T> struct W_prmw_007A54D0 { T v; W_prmw_007A54D0() {} W_prmw_007A54D0(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_007A54D0 &operator=(T x) { v = x; return *this; } };
struct MsgData_007A54D0 { W_prmw_007A54D0<int> m0; int m4; };
struct cIGZMessage2 {
    V4
    virtual unsigned GetType();
    V4 V1
    virtual MsgData_007A54D0* Get10();
    V4
    virtual MsgData_007A54D0* Get15();
};
struct ATMObj_007A54D0 { V4 V1 virtual void Add(cIGZMessageTarget2*, int); virtual void Remove(cIGZMessageTarget2*, int); };
ATMObj_007A54D0* ATM_007A54D0();
int GetCurrentSystemMillisecondTime_007A54D0();
struct WinBase_007A54D0 { virtual void w0_007A54D0(); };
struct cSC4WinMapView_007A54D0 : WinBase_007A54D0, cIGZMessageTarget2 {
    char pad_0x8[0x142 - 8];
    char m142;
    char p143;
    W_prmw_007A54D0<int> m144;
    char pad_0x148[0x9bc - 0x148];
    std::vector<unsigned> v;
    char pad_0x9c8[0x9d9 - 0x9c8];
    char m9d9;
    char pad_0x9da[2];
    int m9dc;
    bool DoMessage(cIGZMessage2* msg);
    bool UpdateHighlights_007A54D0();
    void Update_007A54D0();
};
#pragma code_seg(".text$007A54D0")
bool cSC4WinMapView_007A54D0::DoMessage(cIGZMessage2* msg)
{
    unsigned type = msg->GetType();
    {
        std::less<unsigned> l;
        unsigned* e = v.end();
        unsigned* it = std::lower_bound(v.begin(), e, type, l);
        if (it != e && !(type < *it))
            m9d9 = 1;
    }
    switch (type)
    {
    case 0x26d31ec2:
        ATM_007A54D0()->Remove(this, 0);
        m142 = 0;
        return true;
    case 0x26d31ec1:
        ATM_007A54D0()->Add(this, 0);
        m142 = 1;
        return true;
    case 0x86ad10ee:
    {
        if (UpdateHighlights_007A54D0())
            m9d9 = 1;
        unsigned t;
        if (m144 == 0x4c)
        {
            t = 250;
            m9d9 = 1;
        }
        else
            t = 1000;
        if (m9d9 && GetCurrentSystemMillisecondTime_007A54D0() - m9dc >= t)
            Update_007A54D0();
        break;
    }
    case 0xa6b79602:
    {
        MsgData_007A54D0 *a = msg->Get10();
        MsgData_007A54D0 *b = msg->Get15();
        if (a->m4 != b->m4)
            m9d9 = 1;
        break;
    }
    }
    return true;
}
#pragma code_seg()

