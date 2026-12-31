#include <hash_map>
#include <vector>
#pragma intrinsic(sqrt)
#include "cS3DVector3.h"

__forceinline float Distance_005403F0(const cS3DVector3 &a, const cS3DVector3 &b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return (float)sqrt(dx * dx + dy * dy + dz * dz);
}

typedef std::hash_map<unsigned long, std::vector<cS3DVector3> > PathMap_005403F0;

struct cSC4PathInfo_005403F0
{
    void *vtbl0;
    char pad_0x04[0x18];
    PathMap_005403F0 paths;          // +0x1c

    void RemoveDuplicatePaths();
};

#pragma code_seg(".text$005403F0")

void cSC4PathInfo_005403F0::RemoveDuplicatePaths()
{
    PathMap_005403F0::iterator it;
    for (it = paths.begin(); it != paths.end(); )
    {
        unsigned long key = it->first;
        bool found = false;
        PathMap_005403F0::iterator other;
        for (other = paths.begin(); other != paths.end(); ++other)
        {
            if (key != other->first && ((other->first ^ key) & 0xff00ffff) == 0
                && Distance_005403F0(it->second.front(), other->second.front()) < 1.0f
                && Distance_005403F0(it->second.back(), other->second.back()) < 1.0f)
            {
                found = true;
                break;
            }
        }
        if (found)
        {
            paths.erase(it);
            it = paths.begin();
        }
        else
            ++it;
    }
}

#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
