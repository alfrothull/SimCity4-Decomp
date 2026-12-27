//@@block 0053E150
extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
#include <hash_map>
#include <vector>
typedef unsigned int uint32_t;
struct cS3DVector3_0053E150 {
    float x, y, z;
    cS3DVector3_0053E150() {}
    cS3DVector3_0053E150(float a, float b, float c) : x(a), y(b), z(c) {}
    cS3DVector3_0053E150 operator-(const cS3DVector3_0053E150 &o) const { return cS3DVector3_0053E150(x - o.x, y - o.y, z - o.z); }
    double Length() const { return sqrt(x * x + y * y + z * z); }
};
struct PathEntry_0053E150 { std::vector<cS3DVector3_0053E150> points; float length; };
typedef std::hash_map<uint32_t, PathEntry_0053E150> PathMap_0053E150;
// std::vector<uint32_t> whose copy constructor is the game's own copy at 0x00462F00, called for the return value.
struct cPathKeyList_0053E150 : public std::vector<uint32_t>
{
    cPathKeyList_0053E150() {}
    // codegen-only: noinline. The plain form gives the same bytes, but then calls the base class constructor, which the
    // build places at 0x008FEC00 (as in integrated 0x004A3DB0). This body is not byte-verified.
    __declspec(noinline) cPathKeyList_0053E150(const cPathKeyList_0053E150 &other) : std::vector<uint32_t>(other) {}
};
struct cSC4PathInfo_0053E150 {
    char pad_0x00[0x1c];
    PathMap_0053E150 paths;
    cPathKeyList_0053E150 GetPathsNearStartPoint(uint32_t type, const cS3DVector3_0053E150 &point, unsigned char entryEdge, unsigned char exitEdge, float radius);
};
#pragma code_seg(".text$0053E150")
// Keys of the paths that start within radius of the point; the nearest one comes first.
cPathKeyList_0053E150 cSC4PathInfo_0053E150::GetPathsNearStartPoint(uint32_t type, const cS3DVector3_0053E150 &point, unsigned char entryEdge, unsigned char exitEdge, float radius)
{
    cPathKeyList_0053E150 result;
    float best = 3.4028235e+38f;
    uint32_t mask = 0xff00ffff;
    if (entryEdge == 0xff)
        mask = 0xff0000ff;
    if (exitEdge == 0xff)
        mask &= 0xffffff00;
    uint32_t want = (((type << 16) | entryEdge) << 8 | exitEdge) & mask;
    PathMap_0053E150::iterator it, end;
    it = paths.begin();
    end = paths.end();
    for (; it != end; ++it)
    {
        uint32_t key = (*it).first;
        if ((key & mask) == want)
        {
            double distance = ((*it).second.points.front() - point).Length();
            if ((float)distance <= radius)
            {
                if ((float)distance < best)
                {
                    if (result.empty())
                        result.push_back(key);
                    else
                        result.insert(result.begin(), key);
                    best = (float)distance;
                }
                else
                    result.push_back(key);
            }
        }
    }
    return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
