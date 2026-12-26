#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct cISCPropertyHolder;
struct SC4Percentage { float v; SC4Percentage() : v(0) {} SC4Percentage(float value) : v(value) {}
    SC4Percentage operator+(const SC4Percentage &o) const { return SC4Percentage(v + o.v); }
    SC4Percentage operator-(const SC4Percentage &o) const { return SC4Percentage(v - o.v); }
    SC4Percentage operator*(const SC4Percentage &o) const { return SC4Percentage(v * o.v); } };
struct StationInfo { unsigned long id; int a[3]; long funding; int b[2]; SC4Percentage pct; };
struct cISC4Occupant { V4 V1 V1 virtual cISCPropertyHolder* AsPropertyHolder(); };
struct cISC4Mgr { V16 V16 V16 V1 V1 V1 virtual bool Lookup(cISCPropertyHolder* ph, unsigned long type, StationInfo* r); };
struct RC6A { float GetOutputValue(float x); };
struct LN6A { LN6A* next; LN6A* prev; cISC4Occupant* obj; };
extern SC4Percentage g_b49034;
extern SC4Percentage g_b0d28c;
struct S6A { char p[0x74]; cISC4Mgr* q; char p2[0x88 - 0x78]; LN6A* list; char p3[0xa4 - 0x8c]; char flag; char p4[0xb0 - 0xa5]; unsigned long type; char p5[0xf0 - 0xb4]; RC6A curve; SC4Percentage GetChanceOfStrike(); };
#pragma code_seg(".text$006AD950")
SC4Percentage S6A::GetChanceOfStrike()
{
    SC4Percentage chance = g_b49034;
    if (flag)
        chance = g_b0d28c;
    else
    {
        LN6A *head = list;
        for (LN6A *node = head->next; node != head; node = node->next)
        {
            StationInfo info;
            SC4Percentage funding = g_b0d28c;
            if (q->Lookup(node->obj->AsPropertyHolder(), type, &info))
                funding = info.pct;
            SC4Percentage stationChance(curve.GetOutputValue(funding.v * 100.0f) * 0.01f);
            chance = chance + stationChance - chance * stationChance;
        }
    }
    return chance;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 006AD950
