#include "cIGZVariant.h"
// cSC4OccupantGroupTemplate_0051C3D0: does the occupant belong to this group (and does it pass the group's chance)?
#include "cRZRandom.h"
#include "cISC4Occupant.h"
#include "cISCPropertyHolder.h"

class cISCProperty {
public:
    virtual void vfn_0x00_0051C3D0(); virtual void vfn_0x04_0051C3D0(); virtual void vfn_0x08_0051C3D0(); virtual void vfn_0x0C_0051C3D0(); virtual void vfn_0x10_0051C3D0();
    virtual cIGZVariant *GetPropertyValue();             // +0x14
};
class cSC4OccupantGroupTemplate_0051C3D0 {
public:
    bool IsOccupantIncluded(cISC4Occupant *occupant);    // slot 3 of the vtable at 00A96C0C

    // The group list of the occupant (property 0xaa1dd396) contains this group.
    // codegen-only: __forceinline (a plain inline body of this size becomes a call)
    __forceinline bool IsInOccupantGroup_0051C3D0(cISC4Occupant *occupant)
    {
        bool found = false;
        cISCProperty *property = occupant->AsPropertyHolder()->GetProperty(0xaa1dd396);
        if (id != 0 && property != 0)
        {
            cIGZVariant *value = property->GetPropertyValue();
            unsigned int *groups = value->RefUint32();
            for (unsigned int i = 0; i < value->GetCount(); i++)
            {
                if (groups[i] == id)
                {
                    found = true;
                    break;
                }
            }
        }
        return found;
    }

    char pad_0x00[0xc];
    cSC4OccupantGroupTemplate_0051C3D0 *parent;                   // +0x0c
    unsigned int id;                                     // +0x10
    char pad_0x14[0x2c - 0x14];
    float chance;                                        // +0x2c, 1.0f by default
};
#pragma code_seg(".text$0051C3D0")
bool cSC4OccupantGroupTemplate_0051C3D0::IsOccupantIncluded(cISC4Occupant *occupant)
{
    bool included = IsInOccupantGroup_0051C3D0(occupant);
    if (included && chance < 1.0f)
    {
        cRZRandom random(-1);
        included = random.RandomDoubleUniform() <= chance;
    }
    return included;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
