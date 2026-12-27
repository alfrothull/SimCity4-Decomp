#include <hash_map>

struct cS3DVector3_004F1210
{
    cS3DVector3_004F1210(const cS3DVector3_004F1210 &other) : x(other.x), y(other.y), z(other.z) {}
    float x, y, z;
};

class cGroupLayer_004F1210
{
public:
    struct Instance_004F1210;
    typedef std::hash_map<unsigned int, Instance_004F1210 *> InstanceMap_004F1210;

    struct Instance_004F1210
    {
        Instance_004F1210(unsigned int id_, const cS3DVector3_004F1210 &position_, float radius_, InstanceMap_004F1210 *owner_)
            : id(id_), group(0), position(position_), radius_004F1210(radius_), owner(owner_) {}
        static void *operator new(size_t size);      // 0x005E55E0

        unsigned int id;
        void *group;                                 // the group that InsertInstance (0x004F10C0) puts it in
        cS3DVector3_004F1210 position;
        float radius_004F1210;
        InstanceMap_004F1210 *owner;
    };

    bool InsertInstance(unsigned int id, const cS3DVector3_004F1210 &position, float radius_004F1210);
    void InsertInstance(Instance_004F1210 *instance);         // 0x004F10C0

private:
    char pad_0x00[8];
    InstanceMap_004F1210 mInstances;                          // +0x08
};

#pragma code_seg(".text$004F1210")
bool cGroupLayer_004F1210::InsertInstance(unsigned int id, const cS3DVector3_004F1210 &position, float radius_004F1210)
{
    if (mInstances.find(id) != mInstances.end())
        return false;
    Instance_004F1210 *instance = new Instance_004F1210(id, position, radius_004F1210, &mInstances);
    mInstances[id] = instance;
    InsertInstance(instance);
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
