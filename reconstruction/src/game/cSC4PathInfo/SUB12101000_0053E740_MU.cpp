//@@block 0053E740
#include <hash_map>
#include "cS3DVector3.h"

struct PathInfo_53E_0053E740 {
    char pad_0xad0[0x1c];
    std::hash_map<unsigned long, cS3DVector3*> stops;
    bool GetStopPoint(cS3DVector3* out, unsigned long key);
};
#pragma code_seg(".text$0053E740")
bool PathInfo_53E_0053E740::GetStopPoint(cS3DVector3* out, unsigned long key)
{
    std::hash_map<unsigned long, cS3DVector3*>::iterator f = stops.find(key);
    if (f != stops.end())
    {
        *out = *(*f).second;
        return true;
    }
    unsigned long wild = (key & 0x0fffffff) | 0x10000000;
    std::hash_map<unsigned long, cS3DVector3*>::const_iterator it;
    for (it = stops.begin(); it != stops.end(); ++it)
    {
        unsigned long k = (*it).first;
        unsigned long mask = 0xffffffff;
        if ((unsigned char)(k >> 8) == 0xff)
        {
            mask = 0xffff00ff;
        }
        if ((unsigned char)k == 0xff)
        {
            mask &= 0xffffff00;
        }
        if ((unsigned char)(key >> 8) == 0xff)
        {
            mask &= 0xffff00ff;
        }
        if ((unsigned char)key == 0xff)
        {
            mask &= 0xffffff00;
        }
        if ((k & mask) == (wild & mask))
        {
            break;
        }
    }
    if (it != stops.end())
    {
        *out = *(*it).second;
        return true;
    }
    return false;
}
#pragma code_seg()


// submitted: noratheexplora; model claude-opus-5-5
