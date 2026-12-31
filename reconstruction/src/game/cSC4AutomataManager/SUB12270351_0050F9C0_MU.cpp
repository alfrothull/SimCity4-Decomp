#include <string.h>
#include <hash_map>
#include "cIGZVariant.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"
#pragma intrinsic(memset)
class cISCProperty {
public:
    virtual void vfn_0x00_0050F9C0_0050F9C0(); virtual void vfn_0x04_0050F9C0_0050F9C0(); virtual void vfn_0x08_0050F9C0_0050F9C0(); virtual void vfn_0x0C_0050F9C0_0050F9C0(); virtual void vfn_0x10_0050F9C0_0050F9C0();
    virtual cIGZVariant *GetPropertyValue();         // +0x14
};
class cSC4OccupantGroupTemplate_0050F9C0 {
public:
    bool IsOccupantGroup(unsigned int group);        // 0051C380
    unsigned int GetSourceGroup();                   // 00505330
    unsigned int GetId() const { return id; }
    char pad_0x00[0xc];
    cSC4OccupantGroupTemplate_0050F9C0 *parent;               // +0x0c
    unsigned int id;                                 // +0x10
    char pad_0x14[0x6c - 0x14];
    unsigned int sourceGroup;                        // +0x6c
};
class cISC4OccupantGroupTemplateManager_0050F9C0 {
public:
    virtual void vfn_0x00_0050F9C0_0050F9C0(); virtual void vfn_0x04_0050F9C0_0050F9C0(); virtual void vfn_0x08_0050F9C0_0050F9C0(); virtual void vfn_0x0C_0050F9C0_0050F9C0(); virtual void vfn_0x10_0050F9C0_0050F9C0(); virtual void vfn_0x14_0050F9C0_0050F9C0(); virtual void vfn_0x18_0050F9C0_0050F9C0(); virtual void vfn_0x1C_0050F9C0_0050F9C0(); virtual void vfn_0x20_0050F9C0_0050F9C0(); virtual void vfn_0x24_0050F9C0_0050F9C0(); virtual void vfn_0x28_0050F9C0_0050F9C0();
    virtual cSC4OccupantGroupTemplate_0050F9C0 *GetTemplate(unsigned int id);   // +0x2c
};
struct tExemplarData_0050F9C0 {
    unsigned int masks[4];                           // +0x00
    int values[3];                                   // +0x10
    char flags[0x18];                                // +0x1c
    bool flag;                                       // +0x34
    unsigned int unknown_0x38;
    unsigned int groups[10];                         // +0x3c
    unsigned char groupCount;                        // +0x64
    unsigned int type;                               // +0x68
};
bool GetPropertyValue(cISCPropertyHolder *properties, unsigned int id, void *flags);           // 005FD570
bool GetPropertyValue(cISCPropertyHolder *properties, unsigned int id, unsigned int &value);   // 005FD480
bool GetPropertyValue(cISCPropertyHolder *properties, unsigned int id, bool &value);           // 005FD390
class cSC4AutomataManager_0050F9C0 {
public:
    void InitExemplarData(tExemplarData_0050F9C0 &data, cISCResExemplar *exemplar);
    char pad_0x000[0xa44];
    unsigned int defaultType;                        // +0xa44
    char pad_0xa48[0xa64 - 0xa48];
    std::hash_map<unsigned int, int> sourceGroups;   // +0xa64
    char pad_0xa78[0xa80 - 0xa78];
    cISC4OccupantGroupTemplateManager_0050F9C0 *templateManager;   // +0xa80
};
#pragma code_seg(".text$0050F9C0")
void cSC4AutomataManager_0050F9C0::InitExemplarData(tExemplarData_0050F9C0 &data, cISCResExemplar *exemplar)
{
    cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
    data.flag = false;
    data.unknown_0x38 = 0;
    data.masks[0] = 0;
    data.masks[1] = 0;
    data.masks[2] = 0;
    data.masks[3] = 0;
    data.values[2] = 0;
    data.values[0] = 0;
    data.values[1] = 0;
    data.type = defaultType;
    data.groupCount = 0;
    memset(data.groups, 0, sizeof(data.groups));
    GetPropertyValue(properties, 0x20, data.flags);
    cISCProperty *property = properties->GetProperty(0xaa1dd396);
    if (property)
    {
        cSC4OccupantGroupTemplate_0050F9C0 *typeTemplate = 0;
        cIGZVariant *value = property->GetPropertyValue();
        unsigned int *ids = value->RefUint32();
        unsigned char i;
        for (i = 0; i < 10; i++)
        {
            if (i >= value->GetCount())
                break;
            data.groups[data.groupCount] = ids[i];
            data.groupCount++;
        }
        data.groupCount = i;
        for (unsigned char j = 0; j < value->GetCount(); j++)
        {
            cSC4OccupantGroupTemplate_0050F9C0 *group = templateManager->GetTemplate(ids[j]);
            if (group)
            {
                // Add the parents that are not in the list yet.
                for (cSC4OccupantGroupTemplate_0050F9C0 *parent = group->parent; parent && j < 10; parent = parent->parent)
                {
                    unsigned int count = data.groupCount;
                    unsigned int k;
                    for (k = 0; k < data.groupCount; k++)
                    {
                        if (data.groups[k] == parent->GetId())
                            break;
                    }
                    if (k >= count && data.groupCount < 10)
                    {
                        data.groups[count] = parent->GetId();
                        data.groupCount++;
                    }
                }
            }
        }
        if (!GetPropertyValue(properties, 0x2c23a3a1, data.type))
        {
            // Take the last group that no other group of the list belongs to.
            for (unsigned char j = 0; j < data.groupCount; j++)
            {
                cSC4OccupantGroupTemplate_0050F9C0 *candidate = templateManager->GetTemplate(data.groups[j]);
                if (candidate)
                {
                    bool contained = false;
                    for (unsigned int k = 0; k < data.groupCount; k++)
                    {
                        if (k != j)
                        {
                            cSC4OccupantGroupTemplate_0050F9C0 *other = templateManager->GetTemplate(data.groups[k]);
                            if (other && other->IsOccupantGroup(candidate->GetId()))
                            {
                                contained = true;
                                break;
                            }
                        }
                    }
                    if (!contained)
                    {
                        data.type = candidate->GetId();
                        typeTemplate = candidate;
                    }
                }
            }
        }
        else
        {
            typeTemplate = templateManager->GetTemplate(data.type);
        }
        if (typeTemplate)
        {
            unsigned int sourceGroup = typeTemplate->sourceGroup;
            if (sourceGroup || (typeTemplate->parent && (sourceGroup = typeTemplate->parent->GetSourceGroup()) != 0))
            {
                if (sourceGroups.find(sourceGroup) == sourceGroups.end())
                    sourceGroups.insert(std::pair<const unsigned int, int>(sourceGroup, 0));
            }
        }
    }
    property = properties->GetProperty(0x696e88db);
    if (property)
    {
        cIGZVariant *value = property->GetPropertyValue();
        unsigned char *bits = value->RefUint8();
        for (unsigned int i = 0; i < value->GetCount(); i++)
        {
            if (bits[i] == 0)
            {
                data.masks[0] = 0xffffffff;
                break;
            }
            data.masks[0] |= 1 << (bits[i] - 1);
        }
    }
    else
    {
        data.masks[0] = 0xffffffff;
    }
    property = properties->GetProperty(0x296e88e9);
    if (property)
    {
        cIGZVariant *value = property->GetPropertyValue();
        unsigned char *bits = value->RefUint8();
        for (unsigned int i = 0; i < value->GetCount(); i++)
        {
            if (bits[i] == 0)
            {
                data.masks[1] = 0xffffffff;
                break;
            }
            data.masks[1] |= 1 << (bits[i] - 1);
        }
    }
    else
    {
        data.masks[1] = 0xffffffff;
    }
    property = properties->GetProperty(0x496e88f1);
    if (property)
    {
        cIGZVariant *value = property->GetPropertyValue();
        unsigned char *bits = value->RefUint8();
        for (unsigned int i = 0; i < value->GetCount(); i++)
        {
            if (bits[i] == 0)
            {
                data.masks[2] = 0xffffffff;
                break;
            }
            data.masks[2] |= 1 << (bits[i] - 1);
        }
    }
    else
    {
        data.masks[2] = 0xffffffff;
    }
    property = properties->GetProperty(0xc973c9aa);
    if (property)
    {
        cIGZVariant *value = property->GetPropertyValue();
        unsigned char *bits = value->RefUint8();
        for (unsigned int i = 0; i < value->GetCount(); i++)
        {
            if (bits[i] != 0)
                data.masks[3] |= 1 << bits[i];
        }
    }
    else
    {
        data.masks[3] = 0;
    }
    property = properties->GetProperty(0x9c80416);
    if (property)
    {
        cIGZVariant *value = property->GetPropertyValue();
        unsigned int *values = value->RefUint32();
        if (value->GetCount() == 3)
        {
            data.values[0] = values[0];
            data.values[1] = values[1];
            data.values[2] = values[2];
        }
    }
    GetPropertyValue(properties, 0xaa5a9633, data.flag);
    GetPropertyValue(properties, 0x2a62d9f3, data.unknown_0x38);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
