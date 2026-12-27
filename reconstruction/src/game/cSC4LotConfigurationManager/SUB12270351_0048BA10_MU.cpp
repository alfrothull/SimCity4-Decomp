#include <hash_set>
#include <vector>

typedef std::vector<unsigned long> IdVector_0048BA10;
typedef std::hash_set<unsigned long> IdSet_0048BA10;

struct cSC4LotConfigurationObject_0048BA10
{
    unsigned char type;
    char pad_0x01[0x27];
    IdVector_0048BA10 ids;           // +0x28
};

struct cISC4FloraSimulator_0048BA10
{
    virtual void vfn_0x00_0048BA10(); virtual void vfn_0x04_0048BA10(); virtual void vfn_0x08_0048BA10(); virtual void vfn_0x0c_0048BA10();
    virtual void vfn_0x10_0048BA10(); virtual void vfn_0x14_0048BA10(); virtual void vfn_0x18_0048BA10(); virtual void vfn_0x1c_0048BA10();
    virtual void vfn_0x20_0048BA10(); virtual void vfn_0x24_0048BA10(); virtual void vfn_0x28_0048BA10();
    virtual bool IsFloraTypeValid(unsigned long id);                     // +0x2c
    virtual void vfn_0x30_0048BA10(); virtual void vfn_0x34_0048BA10();
    virtual void GetFloraTypesByFamily(IdSet_0048BA10 *out, unsigned long id);   // +0x38
};

struct cISC4PropManager_0048BA10
{
    virtual void vfn_0x00_0048BA10(); virtual void vfn_0x04_0048BA10(); virtual void vfn_0x08_0048BA10(); virtual void vfn_0x0c_0048BA10();
    virtual void vfn_0x10_0048BA10(); virtual void vfn_0x14_0048BA10(); virtual void vfn_0x18_0048BA10(); virtual void vfn_0x1c_0048BA10();
    virtual bool IsPropTypeValid(unsigned long id);                          // +0x20
    virtual void GetPropTypesByFamily(IdVector_0048BA10 *out, unsigned long id); // +0x24
};

struct cISC4BuildingDevelopmentSimulator_0048BA10
{
    virtual void vfn_0x00_0048BA10(); virtual void vfn_0x04_0048BA10(); virtual void vfn_0x08_0048BA10(); virtual void vfn_0x0c_0048BA10();
    virtual void vfn_0x10_0048BA10(); virtual void vfn_0x14_0048BA10(); virtual void vfn_0x18_0048BA10(); virtual void vfn_0x1c_0048BA10();
    virtual void vfn_0x20_0048BA10(); virtual void vfn_0x24_0048BA10(); virtual void vfn_0x28_0048BA10(); virtual void vfn_0x2c_0048BA10();
    virtual void vfn_0x30_0048BA10(); virtual void vfn_0x34_0048BA10(); virtual void vfn_0x38_0048BA10();
    virtual bool IsBuildingTypeValid(unsigned long id);                             // +0x3c
    virtual void vfn_0x40_0048BA10(); virtual void vfn_0x44_0048BA10();
    virtual void GetBuildingTypesByFamily(IdVector_0048BA10 &out, unsigned long id);     // +0x48
};

extern cISC4BuildingDevelopmentSimulator_0048BA10 *DAT_00b43d68_0048BA10;
extern cISC4PropManager_0048BA10 *DAT_00b43d10_0048BA10;
extern cISC4FloraSimulator_0048BA10 *DAT_00b43d80_0048BA10;

struct cSC4LotConfigurationManager_0048BA10
{
    void GetObjectIDArray(cSC4LotConfigurationObject_0048BA10 *obj, IdVector_0048BA10 &out) const;
};

#pragma code_seg(".text$0048BA10")
void cSC4LotConfigurationManager_0048BA10::GetObjectIDArray(cSC4LotConfigurationObject_0048BA10 *obj, IdVector_0048BA10 &out) const
{
    out.clear();
    if (obj && !obj->ids.empty())
    {
        int count = obj->ids.size();
        cISC4BuildingDevelopmentSimulator_0048BA10 *flora = DAT_00b43d68_0048BA10;
        cISC4PropManager_0048BA10 *props = DAT_00b43d10_0048BA10;
        cISC4FloraSimulator_0048BA10 *buildings = DAT_00b43d80_0048BA10;
        for (int i = 0; i < count; i++)
        {
            unsigned long id = obj->ids[i];
            switch (obj->type)
            {
            case 0:
                if (flora->IsBuildingTypeValid(id))
                    out.push_back(id);
                else
                    flora->GetBuildingTypesByFamily(out, id);
                break;
            case 1:
                if (props->IsPropTypeValid(id))
                    out.push_back(id);
                else
                {
                    IdVector_0048BA10 family;
                    props->GetPropTypesByFamily(&family, id);
                    out.insert(out.end(), family.begin(), family.end());
                }
                break;
            case 4:
                if (buildings->IsFloraTypeValid(id))
                    out.push_back(id);
                else
                {
                    IdSet_0048BA10 family(100);
                    buildings->GetFloraTypesByFamily(&family, id);
                    IdSet_0048BA10::iterator it, end;
                    it = family.begin();
                    end = family.end();
                    for (; it != end; ++it)
                        out.push_back(*it);
                }
                break;
            }
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
