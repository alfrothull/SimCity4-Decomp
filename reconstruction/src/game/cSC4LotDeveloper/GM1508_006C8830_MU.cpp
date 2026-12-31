//@@block 006C8830
// rewrite of cSC4LotDeveloper::DoOccupantRemoved (006C8830)
#include <deque>
#include <algorithm>
#include "cIGZMessage2.h"
#include "cISC4BuildingOccupant.h"
struct cSC4LotDeveloper_6C8830_006C8830 {
    char pad_u1[0x64];
    std::deque<cISC4BuildingOccupant *> occ;
    std::deque<cISC4BuildingOccupant *>::iterator cur;
    void DoOccupantRemoved(cIGZMessage2 *msg);
};
#pragma code_seg(".text$006C8830")
void cSC4LotDeveloper_6C8830_006C8830::DoOccupantRemoved(cIGZMessage2 *msg)
{
    cISC4BuildingOccupant *o = 0;
    if (msg->QueryInterface(0x87dda3a9, (void **)&o))
    {
        std::deque<cISC4BuildingOccupant *>::iterator r = std::find(occ.begin(), occ.end(), o);
        if (r != occ.end())
        {
            if (cur == r)
            {
                cur = occ.erase(r);
            }
            else
            {
                int idx = cur - occ.begin();
                std::deque<cISC4BuildingOccupant *>::iterator b = occ.begin();
                occ.erase(r);
                if (idx > r - b)
                    idx--;
                cur = occ.begin() + idx;
            }
            o->Release();
        }
    }
    if (o)
        o->Release();
}
#pragma code_seg()

