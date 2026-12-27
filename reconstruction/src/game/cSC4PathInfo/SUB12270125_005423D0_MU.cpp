// flags:
#include <hash_map>
#include <vector>

struct cS3DVector3_005423D0
{
    float x, y, z;

    cS3DVector3_005423D0() {}
    cS3DVector3_005423D0(const cS3DVector3_005423D0 &other) : x(other.x), y(other.y), z(other.z) {}
};

struct cSC4Path_005423D0
{
    std::vector<cS3DVector3_005423D0> points;
    int length;
    bool flag;
};

typedef std::hash_map<unsigned long, cSC4Path_005423D0> PathMap_005423D0;

class cSC4PathInfo_005423D0
{
public:
    void AddReversedPaths();
    cSC4Path_005423D0 *AddPath_005423D0(unsigned long key);  // 0x00540960

    void *vtbl;
    char pad_0x04[0x18];
    PathMap_005423D0 paths;          // +0x1c
};

#pragma code_seg(".text$005423D0")

void cSC4PathInfo_005423D0::AddReversedPaths()
{
    PathMap_005423D0::iterator it;
    for (it = paths.begin(); it != paths.end(); ++it)
    {
        unsigned long key = (*it).first;
        int type = (key >> 24) & 0xf;
        unsigned char hi = (unsigned char)(key >> 16);
        unsigned char mid = (unsigned char)(key >> 8);
        if ((key & 0xf0000000) == 0 && type == 2)
        {
            unsigned char lo = (unsigned char)key;
            unsigned long newKey = ((type << 8 | hi) << 8 | lo) << 8 | mid;
            PathMap_005423D0::iterator found;
            found = paths.find(newKey);
            while (found != paths.end() && hi < 0x1a)
            {
                hi++;
                newKey = ((type << 8 | hi) << 8 | lo) << 8 | mid;
                found = paths.find(newKey);
            }
            if (found == paths.end())
            {
                cSC4Path_005423D0 *path = AddPath_005423D0(newKey);
                if (path)
                {
                    cSC4Path_005423D0 &src = (*it).second;
                    path->points.reserve(src.points.size());
                    for (std::vector<cS3DVector3_005423D0>::reverse_iterator r = src.points.rbegin(); r != src.points.rend(); ++r)
                        path->points.push_back(*r);
                    path->length = src.length;
                    path->flag = src.flag;
                }
            }
        }
    }
}


#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
