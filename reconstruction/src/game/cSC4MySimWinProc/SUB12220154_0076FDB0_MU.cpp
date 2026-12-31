#include <map>
#include <vector>
#include <algorithm>

#include <ctype.h>
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZVariant.h"
#include "cRZAutoRefCount.h"

struct sColor_0076FDB0
{
    unsigned char red, green, blue, alpha;
    sColor_0076FDB0(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { alpha = a; blue = b; green = g; red = r; }
};
class cIGZWin;
typedef void (*tWinCallback)(cIGZWin *window, void *context);
class cIGZWin
{
public:
    virtual bool QueryInterface(unsigned riid, void **ppvObj);
    virtual unsigned AddRef();
    virtual unsigned Release();
    virtual void vfn_0x0c_0076FDB0(); virtual void vfn_0x10_0076FDB0(); virtual void vfn_0x14_0076FDB0(); virtual void vfn_0x18_0076FDB0(); virtual void vfn_0x1c_0076FDB0();
    virtual void vfn_0x20_0076FDB0(); virtual void vfn_0x24_0076FDB0(); virtual void vfn_0x28_0076FDB0(); virtual void vfn_0x2c_0076FDB0(); virtual void vfn_0x30_0076FDB0();
    virtual void vfn_0x34_0076FDB0(); virtual void vfn_0x38_0076FDB0(); virtual void vfn_0x3c_0076FDB0(); virtual void vfn_0x40_0076FDB0(); virtual void vfn_0x44_0076FDB0();
    virtual void vfn_0x48(); virtual void vfn_0x4c_0076FDB0(); virtual void vfn_0x50_0076FDB0(); virtual void vfn_0x54_0076FDB0(); virtual void vfn_0x58_0076FDB0();
    virtual void PullToFront();                                     // +0x5C
    virtual void vfn_0x60_0076FDB0(); virtual void vfn_0x64_0076FDB0(); virtual void vfn_0x68_0076FDB0(); virtual void vfn_0x6c_0076FDB0(); virtual void vfn_0x70_0076FDB0();
    virtual void vfn_0x74_0076FDB0(); virtual void vfn_0x78_0076FDB0(); virtual void vfn_0x7c_0076FDB0();
    virtual void EnumChildren_0076FDB0(unsigned id, tWinCallback callback, void *context); // +0x80
    virtual void vfn_0x84_0076FDB0();
    virtual cIGZWin *GetChildWindowFromID(unsigned id);            // +0x88
    virtual cIGZWin *GetChildWindowFromIDRecursive(unsigned id);   // +0x8C
    virtual void vfn_0x90_0076FDB0();
    virtual bool GetChildAsRecursive(unsigned id, unsigned riid, void **ppvObj); // +0x94
    virtual void vfn_0x98_0076FDB0(); virtual void vfn_0x9c_0076FDB0(); virtual void vfn_0xa0_0076FDB0();
    virtual unsigned GetW();                                       // +0xA4
    virtual unsigned GetH();                                       // +0xA8
    virtual void vfn_0xac_0076FDB0(); virtual void vfn_0xb0_0076FDB0(); virtual void vfn_0xb4_0076FDB0(); virtual void vfn_0xb8_0076FDB0(); virtual void vfn_0xbc_0076FDB0();
    virtual void vfn_0xc0_0076FDB0(); virtual void vfn_0xc4_0076FDB0(); virtual void vfn_0xc8_0076FDB0(); virtual void vfn_0xcc_0076FDB0(); virtual void vfn_0xd0_0076FDB0();
    virtual void vfn_0xd4_0076FDB0(); virtual void vfn_0xd8_0076FDB0(); virtual void vfn_0xdc_0076FDB0();
    virtual void GZWinMoveTo(int x, int y);                        // +0xE0
    virtual void vfn_0xe4_0076FDB0(); virtual void vfn_0xe8_0076FDB0(); virtual void vfn_0xec_0076FDB0(); virtual void vfn_0xf0_0076FDB0(); virtual void vfn_0xf4_0076FDB0();
    virtual void vfn_0xf8_0076FDB0(); virtual void vfn_0xfc_0076FDB0(); virtual void vfn_0x100_0076FDB0(); virtual void vfn_0x104_0076FDB0(); virtual void vfn_0x108_0076FDB0();
    virtual void vfn_0x10c_0076FDB0();
    virtual void SetFlag(unsigned flag, bool on);                  // +0x110
    virtual void vfn_0x114();
    virtual void HideWindow();                                    // +0x118
    virtual void vfn_0x11c_0076FDB0(); virtual void vfn_0x120_0076FDB0(); virtual void vfn_0x124_0076FDB0();
    virtual void SetCaption(const cIGZString &caption);            // +0x128
    virtual void vfn_0x12c_0076FDB0(); virtual void vfn_0x130_0076FDB0(); virtual void vfn_0x134_0076FDB0(); virtual void vfn_0x138_0076FDB0(); virtual void vfn_0x13c_0076FDB0();
    virtual void vfn_0x140_0076FDB0(); virtual void vfn_0x144_0076FDB0(); virtual void vfn_0x148_0076FDB0(); virtual void vfn_0x14c_0076FDB0(); virtual void vfn_0x150_0076FDB0();
    virtual void vfn_0x154_0076FDB0(); virtual void vfn_0x158_0076FDB0(); virtual void vfn_0x15c_0076FDB0(); virtual void vfn_0x160_0076FDB0(); virtual void vfn_0x164_0076FDB0();
    virtual void vfn_0x168_0076FDB0(); virtual void vfn_0x16c_0076FDB0(); virtual void vfn_0x170_0076FDB0(); virtual void vfn_0x174_0076FDB0(); virtual void vfn_0x178_0076FDB0();
    virtual void vfn_0x17c_0076FDB0(); virtual void vfn_0x180_0076FDB0(); virtual void vfn_0x184_0076FDB0(); virtual void vfn_0x188_0076FDB0(); virtual void vfn_0x18c_0076FDB0();
    virtual void vfn_0x190_0076FDB0(); virtual void vfn_0x194_0076FDB0(); virtual void vfn_0x198_0076FDB0(); virtual void vfn_0x19c_0076FDB0(); virtual void vfn_0x1a0_0076FDB0();
    virtual void vfn_0x1a4_0076FDB0(); virtual void vfn_0x1a8_0076FDB0(); virtual void vfn_0x1ac_0076FDB0(); virtual void vfn_0x1b0_0076FDB0(); virtual void vfn_0x1b4_0076FDB0();
    virtual void vfn_0x1b8_0076FDB0(); virtual void vfn_0x1bc_0076FDB0(); virtual void vfn_0x1c0_0076FDB0(); virtual void vfn_0x1c4_0076FDB0();
    virtual void SetParam(unsigned id, class cRZVariant *value); // +0x1C8
};
struct cISCPropertyHolder_0076FDB0;
class cSC4Vehicle_0076FDB0 : public cIGZUnknown          // interface of a drivable automaton
{
public:
    virtual void vfn_0x0c_0076FDB0(); virtual void vfn_0x10_0076FDB0(); virtual void vfn_0x14_0076FDB0(); virtual void vfn_0x18_0076FDB0();
    virtual cISCPropertyHolder_0076FDB0 *GetProperties();                  // +0x1C
};
struct sVehicleRecord_0076FDB0                                             // 0x6C bytes
{
    char pad_0x00[0x30];
    cSC4Vehicle_0076FDB0 *vehicle;                                         // +0x30
    char pad_0x34[0x6c - 0x34];
};
typedef std::vector<sVehicleRecord_0076FDB0> VehicleRecords_0076FDB0;
struct cVehicleSource_0076FDB0
{
    virtual void vfn_0x00_0076FDB0(); virtual void vfn_0x04_0076FDB0(); virtual void vfn_0x08_0076FDB0(); virtual void vfn_0x0c_0076FDB0(); virtual void vfn_0x10_0076FDB0();
    virtual void vfn_0x14_0076FDB0(); virtual void vfn_0x18_0076FDB0(); virtual void vfn_0x1c_0076FDB0(); virtual void vfn_0x20_0076FDB0(); virtual void vfn_0x24_0076FDB0();
    virtual void vfn_0x28_0076FDB0(); virtual void vfn_0x2c_0076FDB0(); virtual void vfn_0x30_0076FDB0(); virtual void vfn_0x34_0076FDB0(); virtual void vfn_0x38_0076FDB0();
    virtual void vfn_0x3c_0076FDB0(); virtual void vfn_0x40_0076FDB0(); virtual void vfn_0x44_0076FDB0(); virtual void vfn_0x48(); virtual void vfn_0x4c_0076FDB0();
    virtual void vfn_0x50_0076FDB0(); virtual void vfn_0x54_0076FDB0(); virtual void vfn_0x58_0076FDB0(); virtual void vfn_0x5c_0076FDB0(); virtual void vfn_0x60_0076FDB0();
    virtual void vfn_0x64_0076FDB0(); virtual void vfn_0x68_0076FDB0(); virtual void vfn_0x6c_0076FDB0();
    virtual const VehicleRecords_0076FDB0 &GetVehicles();                  // +0x70
};
extern cVehicleSource_0076FDB0 *gMissionVehicles_0076FDB0;                          // 0xB43D48
extern cVehicleSource_0076FDB0 *gCityVehicles_0076FDB0;                             // 0xB43D44
struct cMySimTab_0076FDB0
{
    virtual void vfn_0x00_0076FDB0(); virtual void vfn_0x04_0076FDB0(); virtual void vfn_0x08_0076FDB0(); virtual void vfn_0x0c_0076FDB0(); virtual void vfn_0x10_0076FDB0();
    virtual void vfn_0x14_0076FDB0(); virtual void vfn_0x18_0076FDB0(); virtual void vfn_0x1c_0076FDB0(); virtual void vfn_0x20_0076FDB0(); virtual void vfn_0x24_0076FDB0();
    virtual void vfn_0x28_0076FDB0(); virtual void vfn_0x2c_0076FDB0(); virtual void vfn_0x30_0076FDB0(); virtual void vfn_0x34_0076FDB0(); virtual void vfn_0x38_0076FDB0();
    virtual void vfn_0x3c_0076FDB0(); virtual void vfn_0x40_0076FDB0(); virtual void vfn_0x44_0076FDB0();
    virtual bool vfn_0x48();
};
class cIGZWinBtn_0076FDB0 : public cIGZUnknown                             // iid 0x8810
{
public:
    virtual cIGZWin *AsIGZWin();                                  // +0x0C
    virtual void vfn_0x10_0076FDB0(); virtual void vfn_0x14_0076FDB0(); virtual void vfn_0x18_0076FDB0(); virtual void vfn_0x1c_0076FDB0(); virtual void vfn_0x20_0076FDB0();
    virtual void vfn_0x24_0076FDB0(); virtual void vfn_0x28_0076FDB0(); virtual void vfn_0x2c_0076FDB0(); virtual void vfn_0x30_0076FDB0(); virtual void vfn_0x34_0076FDB0();
    virtual void vfn_0x38_0076FDB0(); virtual void vfn_0x3c_0076FDB0(); virtual void vfn_0x40_0076FDB0(); virtual void vfn_0x44_0076FDB0(); virtual void vfn_0x48();
    virtual void vfn_0x4c_0076FDB0(); virtual void vfn_0x50_0076FDB0(); virtual void vfn_0x54_0076FDB0();
    virtual void SetTextColor(int state, sColor_0076FDB0 color);           // +0x58
    virtual void vfn_0x5c_0076FDB0(); virtual void vfn_0x60_0076FDB0(); virtual void vfn_0x64_0076FDB0(); virtual void vfn_0x68_0076FDB0(); virtual void vfn_0x6c_0076FDB0();
    virtual void vfn_0x70_0076FDB0(); virtual void vfn_0x74_0076FDB0(); virtual void vfn_0x78_0076FDB0(); virtual void vfn_0x7c_0076FDB0(); virtual void vfn_0x80_0076FDB0();
    virtual void vfn_0x84_0076FDB0(); virtual void vfn_0x88_0076FDB0();
    virtual void SetTipText(const cIGZString &text);              // +0x8C
};
struct cIGZBuffer;
class cIGZWinBMP_0076FDB0 : public cIGZUnknown                             // iid 0xC12CEA13
{
public:
    virtual cIGZWin *AsIGZWin();                                  // +0x0C
    virtual void SetBuffer(cIGZBuffer *buffer);                   // +0x10
};
class cSLBuffer_0076FDB0
{
public:
    cSLBuffer_0076FDB0(int, uint32_t group, uint32_t instance, bool, int); // 0x602B70
    ~cSLBuffer_0076FDB0();                                                 // 0x602BE0
    int field_0x00;
    cIGZBuffer *buffer;                                           // +0x04
    char pad_0x08[0x30 - 8];
};
bool GetPropertyValue_0076FDB0(cISCPropertyHolder_0076FDB0 *properties, uint32_t id, uint32_t &value);   // 0x5FD480
bool GetPropertyValue_0076FDB0(cISCPropertyHolder_0076FDB0 *properties, uint32_t id, int &value);        // 0x5FD450
bool GetPropertyValue_0076FDB0(cISCPropertyHolder_0076FDB0 *properties, uint32_t id, cRZString &value);  // 0x5FD570
bool GetLocalizedString_0076FDB0(cRZString &text, cISCPropertyHolder_0076FDB0 *properties, uint32_t id, bool);   // 0x603220
bool SetWindowVisible_0076FDB0(cIGZWin *parent, uint32_t id, bool visible, bool);               // 0x9AFCFE
typedef std::multimap<int, cSC4Vehicle_0076FDB0 *> VehicleMap_0076FDB0;

class cSC4MySimWinProc_0076FDB0
{
public:
    void DisplayVehicleIcons(cIGZWin *window);

    char pad_0x00[0x1c];
    cMySimTab_0076FDB0 *tabs[11];                                          // +0x1C
    int currentTab;                                               // +0x48
    char pad_0x4c[0x5c - 0x4c];
    int vehicleCount;                                             // +0x5C
    int iconsPerPage;                                             // +0x60
    int page;                                                     // +0x64
    int firstPageButton;                                          // +0x68
    int field_0x6c;
    uint32_t vehicleClass;                                        // +0x70
    bool showMissions;                                            // +0x74
};
#pragma code_seg(".text$0076FDB0")
void cSC4MySimWinProc_0076FDB0::DisplayVehicleIcons(cIGZWin *window)
{
    const VehicleRecords_0076FDB0 &records = (showMissions ? gMissionVehicles_0076FDB0 : gCityVehicles_0076FDB0)->GetVehicles();
    VehicleMap_0076FDB0 vehicles;
    {
        cMySimTab_0076FDB0 *tab = tabs[currentTab];
        VehicleRecords_0076FDB0::const_iterator last = records.end();
        bool available = true;
        if (tab && tab->vfn_0x48())
            available = false;
        for (VehicleRecords_0076FDB0::const_iterator record = records.begin(); record != last; ++record)
        {
            cSC4Vehicle_0076FDB0 *vehicle = record->vehicle;
            cISCPropertyHolder_0076FDB0 *properties = vehicle->GetProperties();
            int order = 0;
            uint32_t vehicleClassValue;
            if (GetPropertyValue_0076FDB0(properties, 0xebfc5e26, vehicleClassValue))
            {
                if (!showMissions)
                {
                    if (vehicleClassValue != vehicleClass)
                        continue;
                }
                else
                {
                    uint32_t flying;
                    if (GetPropertyValue_0076FDB0(properties, 0x2c0c922e, flying) && !flying != !available)
                        continue;
                }
                GetPropertyValue_0076FDB0(properties, 0xebfc5fba, order);
                vehicles.insert(VehicleMap_0076FDB0::value_type(order, vehicle));
            }
        }
    }
    vehicleCount = vehicles.size();
    int pageCount = (iconsPerPage + vehicleCount - 1) / iconsPerPage;
    if (!pageCount)
        pageCount = 1;
    if (page < 0)
        page = 0;
    if (page >= pageCount)
        page = pageCount - 1;
    VehicleMap_0076FDB0::iterator it = vehicles.begin(), end = vehicles.end();
    int offset = page * iconsPerPage;
    if (offset > vehicleCount)
        offset = vehicleCount;
    std::advance(it, offset);
    int i = 0;
    for (; i < iconsPerPage; ++i, ++it)
    {
        if (it == end)
            break;
        cRZAutoRefCount<cIGZWinBtn_0076FDB0> button;
        cRZAutoRefCount<cIGZWinBMP_0076FDB0> picture;
        cSC4Vehicle_0076FDB0 *vehicle = it->second;
        cISCPropertyHolder_0076FDB0 *properties = vehicle->GetProperties();
        if (window->GetChildAsRecursive(i + 0x34560000, 0x8810, button.AsPPVoid()))
        {
            cRZString name;
            button->AsIGZWin()->vfn_0x114();
            if (!GetPropertyValue_0076FDB0(properties, 0x899afbad, name) && !GetLocalizedString_0076FDB0(name, properties, 0x8a416a99, false)
                && !GetPropertyValue_0076FDB0(properties, 0x20, name))
                name = cRZString("(Automata needs a name!)");
            button->SetTipText(name);
            button->AsIGZWin()->SetParam(0x8c0855d4, new cRZVariant(vehicle));
        }
        if (window->GetChildAsRecursive(i + 0x23450000, 0xc12cea13, picture.AsPPVoid()))
        {
            picture->AsIGZWin()->vfn_0x114();
            uint32_t icon;
            if (GetPropertyValue_0076FDB0(properties, 0xebfc5e5e, icon))
            {
                cSLBuffer_0076FDB0 buffer(0, 0x4c06f888, icon, true, 0);
                if (buffer.buffer)
                    picture->SetBuffer(buffer.buffer);
            }
        }
    }
    for (; i < iconsPerPage; ++i)
    {
        SetWindowVisible_0076FDB0(window, i + 0x34560000, false, false);
        SetWindowVisible_0076FDB0(window, i + 0x23450000, false, false);
    }
    firstPageButton = 0;
    if (page >= 6u)
        firstPageButton = page - 5;
    for (uint32_t k = 0; k < 6; ++k)
    {
        cRZAutoRefCount<cIGZWinBtn_0076FDB0> button;
        int buttonPage = firstPageButton + k;
        cRZString number;
        number.Sprintf("%d", buttonPage + 1);
        if (window->GetChildAsRecursive(k + 0xcc07ea2d, 0x8810, button.AsPPVoid()))
        {
            button->AsIGZWin()->SetCaption(number);
            button->AsIGZWin()->SetFlag(2, buttonPage < pageCount);
            button->SetTextColor(0, buttonPage == page ? sColor_0076FDB0(255, 255, 255, 255) : sColor_0076FDB0(255, 0, 0, 255));
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
