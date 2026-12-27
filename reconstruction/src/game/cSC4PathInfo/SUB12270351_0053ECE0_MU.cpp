//@@block 0053ECE0
extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
#include <hash_map>
#include <vector>
struct cS3DVector3_0053ECE0 {
    float x, y, z;
    cS3DVector3_0053ECE0() {}
    cS3DVector3_0053ECE0(float a, float b, float c) : x(a), y(b), z(c) {}

    cS3DVector3_0053ECE0 &operator=(const cS3DVector3_0053ECE0 &o) { x = o.x; y = o.y; z = o.z; return *this; }
    cS3DVector3_0053ECE0 operator-(const cS3DVector3_0053ECE0 &o) const { return cS3DVector3_0053ECE0(x - o.x, y - o.y, z - o.z); }
    float Length() const { return (float)sqrt(x * x + (y * y + z * z)); }
};
extern float DAT_00b228c4_0053ECE0;
struct PathEntry_0053ECE0 { std::vector<cS3DVector3_0053ECE0> points; float length; };
typedef std::hash_map<unsigned long, PathEntry_0053ECE0> PathMap_0053ECE0;
struct cSC4PathInfo_0053ECE0 {
    virtual void vfn_0x00_0053ECE0(); virtual void vfn_0x04_0053ECE0(); virtual void vfn_0x08_0053ECE0(); virtual void vfn_0x0c_0053ECE0();
    virtual void vfn_0x10_0053ECE0(); virtual void vfn_0x14_0053ECE0(); virtual void vfn_0x18_0053ECE0(); virtual void vfn_0x1c_0053ECE0();
    virtual void vfn_0x20_0053ECE0(); virtual void vfn_0x24_0053ECE0(); virtual void vfn_0x28_0053ECE0(); virtual void vfn_0x2c_0053ECE0();
    virtual void vfn_0x30_0053ECE0(); virtual void vfn_0x34_0053ECE0(); virtual void vfn_0x38_0053ECE0(); virtual void vfn_0x3c_0053ECE0();
    virtual bool UseElevation_0053ECE0(); virtual void vfn_0x44_0053ECE0(); virtual void vfn_0x48_0053ECE0();
    virtual int SnapPointToPath_0053ECE0(cS3DVector3_0053ECE0 &point, const PathEntry_0053ECE0 &path);
    virtual int SnapPointToAnyPath(cS3DVector3_0053ECE0 &point, unsigned long type, unsigned long *keyOut);
    char pad_0x04[0x18];
    PathMap_0053ECE0 paths;
};
#pragma code_seg(".text$0053ECE0")
int cSC4PathInfo_0053ECE0::SnapPointToAnyPath(cS3DVector3_0053ECE0 &point, unsigned long type, unsigned long *keyOut)
{
    int result = -1;
    float best = 3.4028235e+38f;
    cS3DVector3_0053ECE0 snapped_0053ECE0(DAT_00b228c4_0053ECE0, DAT_00b228c4_0053ECE0, DAT_00b228c4_0053ECE0);
    cS3DVector3_0053ECE0 original;
    original = point;
    PathMap_0053ECE0::iterator it;
    for (it = paths.begin(); it != paths.end(); ++it)
    {
        unsigned long key = (*it).first;
        if ((key & 0xf0000000) == 0 && (type == 0 || ((key >> 24) & 0xf) == type))
        {
            snapped_0053ECE0 = original;
            int segment = SnapPointToPath_0053ECE0(snapped_0053ECE0, (*it).second);
            if (segment != -1)
            {
                cS3DVector3_0053ECE0 delta;
                delta = snapped_0053ECE0 - original;
                float distance = delta.Length();
                if (distance < best)
                {
                    best = distance;
                    result = segment;
                    point = snapped_0053ECE0;
                    if (keyOut)
                        *keyOut = key;
                    if (distance <= 0.001f)
                        break;
                }
            }
        }
    }
    return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
