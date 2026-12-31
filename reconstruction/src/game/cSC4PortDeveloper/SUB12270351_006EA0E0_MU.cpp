// Registers a lot as a port when its configuration says so (names inferred).
#include <list>
#include <vector>
#include "cISC4Lot.h"
#include "cISC4LotConfiguration.h"
void *operator new(size_t size);     // 0x5E55E0
struct cISC4Occupant_006EA0E0;
class cPort_006EA0E0
{
public:
    cPort_006EA0E0();                          // 0x6E90E0
    virtual ~cPort_006EA0E0();
    int field_0x04;
    void *portType;                   // +0x08
    short field_0x0c;
    short cellX;                      // +0x0e
    short cellZ;                      // +0x10
    char pad_0x12[0x20 - 0x12];
    class cISC4Lot *lot;              // +0x20
    int field_0x24;
};
class cSC4PortDeveloper_006EA0E0
{
public:
     virtual void e0_006EA0E0(); virtual void e1_006EA0E0(); virtual void e2_006EA0E0(); virtual void e3_006EA0E0(); virtual void e4_006EA0E0(); virtual void e5_006EA0E0(); virtual void e6_006EA0E0(); virtual void e7_006EA0E0(); virtual void e8_006EA0E0(); virtual void e9_006EA0E0(); virtual void e10_006EA0E0(); virtual void e11_006EA0E0(); virtual void e12_006EA0E0(); virtual void e13_006EA0E0(); virtual void OnNewLotCreated_006EA0E0(cPort_006EA0E0 *port); virtual void f0_006EA0E0(); virtual void f1(); virtual void UpdateBudget_006EA0E0();
    char pad_0x04[0x44 - 4];
    std::list<cPort_006EA0E0 *> ports;          // +0x44
    std::vector<void *> portTypes;     // +0x48
    bool GetPortTypeByID_006EA0E0(uint32_t id, int *index);     // 0x6E9250
    void AddPort(cISC4Lot *lot);
};
#pragma code_seg(".text$006EA0E0")
void cSC4PortDeveloper_006EA0E0::AddPort(cISC4Lot *lot)
{
    cISC4LotConfiguration *config = lot->GetLotConfiguration();
    if (config && config->GetGrowthStage() == 1)
    {
        cPort_006EA0E0 *port = new cPort_006EA0E0;
        int x, z;
        lot->GetLocation(x, z);
        port->lot = lot;
        port->cellX = x;
        port->cellZ = z;
        lot->AddRef();
        int index;
        if (GetPortTypeByID_006EA0E0(config->GetID(), &index))
        {
            port->portType = portTypes[index];
            ports.push_back(port);
            UpdateBudget_006EA0E0();
            OnNewLotCreated_006EA0E0(port);
        }
        else
            delete port;
    }
}
#pragma code_seg()
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
