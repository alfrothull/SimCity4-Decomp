//@@block 004AF000
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
struct GVec3_004AF000 { float x, y, z; GVec3_004AF000() {} GVec3_004AF000(float a, float b, float c) : x(a), y(b), z(c) {} GVec3_004AF000 &operator=(const GVec3_004AF000 &o) { x = o.x; y = o.y; z = o.z; return *this; } float &operator[](int i) { return (&x)[i]; } };
struct CellPos_004AF000 { int x, z; };
struct GCell_004AF000 { V4 V4 V1 virtual bool Accepts(int); };
extern float gGInit_004AF000;
inline float GClamp_004AF000(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
struct GGrid_004AF000 {
    V4 V4 V4 V1 V1 virtual GCell_004AF000** At(int x, int z);
    V1 V1 V1 virtual float Height(float x, float z);
    bool FindNearest(GVec3_004AF000* pos, int arg);
};
#pragma code_seg(".text$004AF000")
bool GGrid_004AF000::FindNearest(GVec3_004AF000* pos, int arg)
{
    GVec3_004AF000 best(gGInit_004AF000, gGInit_004AF000, gGInit_004AF000);
    float minD = 3.4028235e38f;
    GCell_004AF000** found = 0;
    int cx = (int)(pos->x * 0.0625f);
    int cz = (int)(pos->z * 0.0625f);
    GCell_004AF000** c = At(cx, cz);
    if (c && *c && (*c)->Accepts(arg))
        return true;
    CellPos_004AF000 cell;
    for (cell.z = cz - 2; cell.z <= cz + 2; cell.z++)
    {
        for (cell.x = cx - 2; cell.x <= cx + 2; cell.x++)
        {
            GCell_004AF000** p = At(cell.x, cell.z);
            if (p && *p && (*p)->Accepts(arg))
            {
                GVec3_004AF000 n;
                n.x = GClamp_004AF000(pos->x, (float)(cell.x * 16), (float)(cell.x * 16 + 16));
                n.y = pos->y;
                n.z = GClamp_004AF000(pos->z, (float)(cell.z * 16), (float)(cell.z * 16 + 16));
                float dx = pos->x - n.x;
                float dy = pos->y - n.y;
                float dz = pos->z - n.z;
                float d = (float)sqrt(dz * dz + dy * dy + dx * dx);
                if (d < minD)
                {
                    minD = d;
                    best = n;
                    found = p;
                }
            }
        }
    }
    if (found)
    {
        *pos = best;
        (*pos)[1] = Height((*pos)[0], (*pos)[2]);
    }
    return found != 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
