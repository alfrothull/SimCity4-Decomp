#include <vector>
class cISC4Lot_006C7860;
class cISC4Occupant_006C7860;
struct cSC4LotConfigurationObject_006C7860 {
    unsigned char type;                                                   // +0x00
    unsigned char flags;                                                  // +0x01
    char pad_0x02[0x32];
};
typedef std::vector<cSC4LotConfigurationObject_006C7860> tObjectArray_006C7860;
#define V4_006C7860(n) virtual void v##n##0(); virtual void v##n##4(); virtual void v##n##8(); virtual void v##n##c();
class cISC4LotConfiguration_006C7860 {
public:
    V4_006C7860(0) V4_006C7860(1) V4_006C7860(2) V4_006C7860(3) V4_006C7860(4)
    virtual void vfn_0x50_006C7860(); virtual void vfn_0x54_006C7860();
    virtual int GetLotConfigurationObjectCount_006C7860();                         // +0x58
    virtual tObjectArray_006C7860* GetLotConfigurationObjectArray();               // +0x5c
};
class cSC4LotDeveloper_006C7860 {
public:
    cISC4Occupant_006C7860* CreateLotProp_006C7860(cISC4Lot_006C7860* lot, int index);               // 0x6C6D70
    void CreateLotProps(cISC4Lot_006C7860* lot, cISC4LotConfiguration_006C7860* configuration, int unused);
};
#pragma code_seg(".text$006C7860")
void cSC4LotDeveloper_006C7860::CreateLotProps(cISC4Lot_006C7860* lot, cISC4LotConfiguration_006C7860* configuration, int unused)
{
    tObjectArray_006C7860* objects = configuration->GetLotConfigurationObjectArray();
    if (objects) {
        for (int i = 0, count = objects->size(); i < count; i++) {
            const cSC4LotConfigurationObject_006C7860* object = &(*objects)[i];
            if (object->type == 1 && !(object->flags & 1))
                CreateLotProp_006C7860(lot, i);
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
