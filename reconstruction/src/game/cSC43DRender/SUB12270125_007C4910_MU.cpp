//@@block 007C4910
// cSC43DRender_007C4910::UpdateVisibleTerrainMetrics: finds the centre_007C4910 and the radius of the terrain that the window shows, from five
// samples around the middle of the window or, when none of them hits land, from the border cell nearest to the middle.
#include <algorithm>
#include <math.h>
#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vfn_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

extern float DAT_00b4e1f8_007C4910_007C4910;   // value of an unset vector
extern float DAT_00b0dc20_007C4910;            // 1.0

struct cS3DVector3_007C4910 {
    float x, y, z;
    cS3DVector3_007C4910() : x(DAT_00b4e1f8_007C4910_007C4910), y(DAT_00b4e1f8_007C4910_007C4910), z(DAT_00b4e1f8_007C4910_007C4910) {}
    cS3DVector3_007C4910(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    cS3DVector3_007C4910(const cS3DVector3_007C4910 &other) : x(other.x), y(other.y), z(other.z) {}
    cS3DVector3_007C4910 &operator=(const cS3DVector3_007C4910 &other) { x = other.x; y = other.y; z = other.z; return *this; }
    float &operator[](int i) { return (&x)[i]; }           // as in the integrated 0x005F1730 and 0x0061BDD0
    cS3DVector3_007C4910 &operator+=(const cS3DVector3_007C4910 &other) { x += other.x; y += other.y; z += other.z; return *this; }
};
inline cS3DVector3_007C4910 operator*(const cS3DVector3_007C4910 &v, float s) { return cS3DVector3_007C4910(v.x * s, v.y * s, v.z * s); }

struct cS3DVector2_007C4910 {
    float x, y;
    cS3DVector2_007C4910(float ax, float ay) : x(ax), y(ay) {}
};

struct cRect_007C4910 { int left, top, right, bottom; cRect_007C4910() {} cRect_007C4910(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {} };

// walks the border cells of an area, same class as in 0x0072E2B0 and 0x006D8A90
class cCellScanner_007C4910 {
public:
    cCellScanner_007C4910() : state(0), visitAll_007C4910(false), x(0), z(0), step(1) {}
    void SetRect(const cRect_007C4910 &r)
    {
        rect = r;
        if (rect.right < rect.left) rect.right = rect.left;
        if (rect.bottom < rect.top) rect.bottom = rect.top;
    }
    bool NextBorder(int *outX, int *outZ);

    char state;                     // 0 before the first cell, 1 running, 2 finished
    bool visitAll_007C4910;
    int x;
    int z;
    int step;
    cRect_007C4910 rect;
};

// 0x0060CEE0 (not byte-verified here). Visible in the original: with a declaration only the frame is one slot smaller
// and most locals change places.
inline bool cCellScanner_007C4910::NextBorder(int *outX, int *outZ)
{
    if (state == 2)
        return false;
    if (state == 0)
        state = 1;
    else if (!visitAll_007C4910) {
        x += step;
        if (x > rect.right) {
            if (z >= rect.bottom) {
                state = 2;
                return false;
            }
            x = rect.left;
            ++z;
            if (z < rect.bottom)
                step = std::max(rect.right - rect.left, 1);
            else
                step = 1;
        }
    }
    *outX = x;
    *outZ = z;
    return true;
}

class SC4ViewUtilities_007C4910 {
public:
    void ProjectPointToViewportCoordinates(float *point) const;
    void ClipWorldPositionToCityPosition(float *point) const;

    char pad_0x0[0xc];
    int zoom;                       // 0x0c
    char pad_0x10[0x3dc - 0x10];
    cS3DVector3_007C4910 terrainCentre;      // 0x3dc
    float terrainRadius;            // 0x3e8
    float minX;                     // 0x3ec
    float minZ;                     // 0x3f0
    float maxX;                     // 0x3f4
    float maxZ;                     // 0x3f8
};

class cISTETerrain_007C4910 {
public:
    V4 V1 V1 V1
    virtual int CellCountX();    // 0x1c
    virtual int CellCountZ();    // 0x20
    V4 V1
    virtual float GetAltitudeAtVertex(int x, int z);    // 0x38
    V4 V1 V1
    virtual float MinHeight();    // 0x54
};

class cSC43DRender_007C4910 {
public:
    V16 V16 V16 V4 V4 V4
    virtual bool PickTerrain_007C4910(int x, int y, cS3DVector3_007C4910 *hit, bool flag, void *extra);   // 0xf0
    void UpdateVisibleTerrainMetrics();

    char pad_0x4[0x68 - 4];
    int viewportWidth_;             // 0x68
    int viewportHeight_;            // 0x6c
    char pad_0x70[0x10c - 0x70];
    float cityWidth_;               // 0x10c
    float cityDepth_;               // 0x110
    SC4ViewUtilities_007C4910 *viewUtilities_;   // 0x114
    char pad_0x118[0x19c - 0x118];
    cISTETerrain_007C4910 *terrain_;         // 0x19c
};

#pragma code_seg(".text$007C4910")
void cSC43DRender_007C4910::UpdateVisibleTerrainMetrics()
{
    terrain_->MinHeight();
    cS3DVector3_007C4910 samples[5];
    int cx = viewportWidth_ / 2;
    int cy = viewportHeight_ / 2;
    cS3DVector3_007C4910 corner;
    cS3DVector3_007C4910 sum;
    int count = 0;

    PickTerrain_007C4910(cx, cy, &samples[0], true, 0);
    if (samples[0][1] > 1.0f) {
        count++;
        sum += samples[0];
    }
    PickTerrain_007C4910(cx + 100, cy, &samples[1], true, 0);
    if (samples[1][1] > 1.0f) {
        count++;
        sum += samples[1];
    }
    PickTerrain_007C4910(cx, cy + 100, &samples[2], true, 0);
    if (samples[2][1] > 1.0f) {
        count++;
        sum += samples[2];
    }
    PickTerrain_007C4910(cx - 100, cy, &samples[3], true, 0);
    if (samples[3][1] > 1.0f) {
        count++;
        sum += samples[3];
    }
    PickTerrain_007C4910(cx, cy - 100, &samples[4], true, 0);
    if (samples[4][1] > 1.0f) {
        count++;
        sum += samples[4];
    }

    if (count != 0) {
        float inverse = DAT_00b0dc20_007C4910 / count;
        viewUtilities_->terrainCentre = sum * inverse;
        PickTerrain_007C4910(viewportWidth_, viewportHeight_, &corner, true, 0);
        SC4ViewUtilities_007C4910 *vu = viewUtilities_;
        float dz = fabsf(corner.z - vu->terrainCentre.z);
        float dx = fabsf(corner.x - vu->terrainCentre.x);
        vu->terrainRadius = std::max(dx, dz);
    } else {
        cS3DVector2_007C4910 centre_007C4910(viewportWidth_ / 2, viewportHeight_ / 2);
        bool found = false;
        float best = 3.4028235e+38f;
        cS3DVector3_007C4910 bestPoint_007C4910(0.0f, 0.0f, 0.0f);
        cCellScanner_007C4910 scanner;
        int cellsZ = terrain_->CellCountZ() / 4;
        int cellsX = terrain_->CellCountX() / 4;
        scanner.SetRect(cRect_007C4910(0, 0, cellsX, cellsZ));
        int i, j;
        while (scanner.NextBorder(&i, &j)) {
            cS3DVector3_007C4910 world_007C4910((float)(i * 64), terrain_->GetAltitudeAtVertex(i * 4, j * 4), (float)(j * 64));
            cS3DVector3_007C4910 projected_007C4910(world_007C4910);
            viewUtilities_->ProjectPointToViewportCoordinates(&projected_007C4910.x);
            if (projected_007C4910.x > 0.0f && (float)viewportWidth_ > projected_007C4910.x &&
                projected_007C4910.y > 0.0f && (float)viewportHeight_ > projected_007C4910.y) {
                found = true;
                float dx = projected_007C4910.x - centre_007C4910.x;
                float dy = projected_007C4910.y - centre_007C4910.y;
                float distance = dy * dy + dx * dx;
                if (best > distance) {
                    best = distance;
                    bestPoint_007C4910 = world_007C4910;
                }
            }
        }
        viewUtilities_->terrainCentre = bestPoint_007C4910;
        if (found)
            viewUtilities_->terrainRadius = (float)((16 << viewUtilities_->zoom) / 2);
        else
            viewUtilities_->terrainRadius = 1.0f;
    }

    viewUtilities_->minX = viewUtilities_->terrainCentre.x - viewUtilities_->terrainRadius;
    viewUtilities_->maxX = viewUtilities_->terrainRadius + viewUtilities_->terrainCentre.x;
    viewUtilities_->minZ = viewUtilities_->terrainCentre.z - viewUtilities_->terrainRadius;
    viewUtilities_->maxZ = viewUtilities_->terrainRadius + viewUtilities_->terrainCentre.z;
    if (viewUtilities_->maxX <= viewUtilities_->minX)
        viewUtilities_->maxX = viewUtilities_->minX + 1.0f;
    if (viewUtilities_->maxZ <= viewUtilities_->minZ)
        viewUtilities_->maxZ = viewUtilities_->minZ + 1.0f;
    viewUtilities_->ClipWorldPositionToCityPosition(&viewUtilities_->terrainCentre.x);
    if (viewUtilities_->minX < 0.0f)
        viewUtilities_->minX = 0.0f;
    if (viewUtilities_->minZ < 0.0f)
        viewUtilities_->minZ = 0.0f;
    if (viewUtilities_->maxX >= cityWidth_)
        viewUtilities_->maxX = cityWidth_;
    if (viewUtilities_->maxZ >= cityDepth_)
        viewUtilities_->maxZ = cityDepth_;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
