// cSC4NetworkTool::ComputeReferencePlaneForVertexMovement: the plane through the end corners of two
// runs of network cells. A height of zero or less is replaced by the terrain height at that end.
#include <vector>
#include "cS3DVector3.h"

struct cS3DPlane { float a, b, c, d; };

struct tCellPoint_00637780
{
    int x, z;

    tCellPoint_00637780() {}
};

struct tCellRun_00637780 { int first, last, type; };

extern const int kEndCornersA_00AA8AE0[8][2];
extern const int kEndCornersB_00AA8AA0[8][2];

void TriangleToPlaneEquation_00637780(const cS3DVector3* p0, const cS3DVector3* p1, const cS3DVector3* p2, cS3DPlane* plane);

#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
typedef unsigned int uint;
struct Alloc { V1 V1 V1 virtual void* Allocate(uint); virtual void Free(void*); };
struct Fw_00637780 { V4 V1 virtual void Get(uint, uint, void*); };
extern Alloc* DAT_00b207e4_00637780;
Fw_00637780* FUN_008793ec_00637780();
struct SP_00637780 { void* p; void FUN_00411870(); };
struct LNode__00637780 { LNode__00637780* next; LNode__00637780* prev; };
struct List_00637780 { LNode__00637780* head; void FUN_00413e60(); void FUN_00413fe0(); };
struct Q_00637780 { V4 V4 V1 virtual char s9(int); };
struct Rc_00637780 { V1 V1 virtual void Release(); };
struct Occ_00637780 { virtual void QI(uint, Q_00637780**); V1 virtual void Release(); };
struct Grid44_00637780 { V4 V4 V4 virtual float s12(uint); };
struct Map4c_00637780 { V16 V4 V4 V1 V1 virtual void s26(uint, uint, void*, float*); };
struct Map48_00637780 { V16 V16 virtual char s32(Occ_00637780**, uint, uint, int); };
struct HNode_00637780 { HNode_00637780* next; uint key; };
extern int DAT_00aa8a7c_00637780[4];
extern int DAT_00aa8a8c_00637780[4];
__forceinline Alloc* GetAlloc_00637780(void** sp) {
    Alloc* a = DAT_00b207e4_00637780;
    if (a == 0) {
        *sp = 0;
        Fw_00637780* f = FUN_008793ec_00637780();
        if (f) f->Get(0x3ae4bea3, 0x3ae4beab, sp);
        DAT_00b207e4_00637780 = (Alloc*)*sp;
        ((SP_00637780*)sp)->FUN_00411870();
        a = DAT_00b207e4_00637780;
    }
    return a;
}
class cSC4NetworkTool;
struct HIt_00637780 { HNode_00637780* cur; cSC4NetworkTool* ht; HIt_00637780(HNode_00637780* c, cSC4NetworkTool* h) : cur(c), ht(h) {} bool operator==(const HIt_00637780& o) const { return cur == o.cur; } };

class cSC4NetworkTool
{
public:
    void ComputeReferencePlaneForVertexMovement(cS3DPlane* plane, int firstRun, int lastRun, float firstHeight, float lastHeight);
    void GetElevationForReferencePlaneVertex(int vertex, float& elevation, bool& fixed);

    __forceinline HIt_00637780 Find(uint key) {
        HNode_00637780* n;
        for (n = b[key % (uint)(e - b)]; n && n->key != key; n = n->next) {}
        return HIt_00637780(n, this);
    }
    __forceinline HIt_00637780 End() { return HIt_00637780(0, this); }

    char pad_0x00[0x44];
    Grid44_00637780* g44;                        // 0x44
    Map48_00637780* m48;                         // 0x48
    Map4c_00637780* m4c;                         // 0x4c
    char pad_0x50[0x54 - 0x50];
    std::vector<tCellRun_00637780> mRuns;        // 0x54
    std::vector<tCellPoint_00637780> mCells;     // 0x60
    char pad_0x6c[0x74 - 0x6c];
    int mFirstRun;                      // 0x74
    int field_0x78;
    int mDirection;                     // 0x7c
    int mPreviousDirection;             // 0x80
    char pad_0x84[0xa8 - 0x84];
    HNode_00637780** b;                          // 0xa8
    HNode_00637780** e;                          // 0xac
    char pad_0xb0[0x238 - 0xb0];
    float mCellSize;                    // 0x238
    char pad_0x23c[0x240 - 0x23c];
    uint w;                             // 0x240
    uint h;                             // 0x244
    uint mVertexStride;                 // 0x248
    char pad_0x24c[0x360 - 0x24c];
    int f360;                           // 0x360
    int f364;                           // 0x364
};

#pragma code_seg(".text$006374B0")
void cSC4NetworkTool::GetElevationForReferencePlaneVertex(int vertex, float& elevation, bool& fixed)
{
    uint z = 0;
    LNode__00637780* head;
    float ht;
    int tmp;
    int off;
    uint x = (uint)vertex % mVertexStride;
    z = (uint)vertex / mVertexStride;
    fixed = false;
    elevation = g44->s12(vertex);
    m4c->s26(x, z, &tmp, &ht);
    if (ht == 0.0f)
    {
        fixed = true;
        return;
    }

    {
        void* sp;
        head = (LNode__00637780*)GetAlloc_00637780(&sp)->Allocate(0xc);
    }
    head->next = head;
    head->prev = head;
    {
        List_00637780 lst;
        lst.head = head;
        for (off = 0; off < 0x10; off += 4)
        {
            uint cx =*(int*)((char*)DAT_00aa8a8c_00637780 + off) + x;
            uint cz = *(int*)((char*)DAT_00aa8a7c_00637780 + off) + z;
            if (cx < w)
            {
                if (cz < h)
                {
                    uint key = (cz << 16) + cx;
                    if (Find(key) == End())
                    {
                        Occ_00637780* oc = 0;
                        if (m48->s32(&oc, cx, cz, f364))
                        {
                            Q_00637780* q = 0;
                            oc->QI(0xa821ef94, &q);
                            if (q->s9(f360))
                            {
                                fixed = true;
                                if (q)
                                {
                                    ((Rc_00637780*)q)->Release();
                                }
                                if (oc)
                                {
                                    oc->Release();
                                }
                                lst.FUN_00413fe0();
                                return;
                            }
                            if (q)
                            {
                                ((Rc_00637780*)q)->Release();
                            }
                        }
                        if (oc)
                        {
                            oc->Release();
                        }
                    }
                }
            }
        }
        lst.FUN_00413e60();
    }
    {
        void* sp2;
        GetAlloc_00637780(&sp2)->Free(head);
    }
    return;
}
#pragma code_seg(".text$00637780")
void cSC4NetworkTool::ComputeReferencePlaneForVertexMovement(cS3DPlane* plane, int firstRun, int lastRun, float firstHeight, float lastHeight)
{
    int firstCell = mRuns[firstRun].first;
    int lastCell = mRuns[lastRun].first;
    int direction = mFirstRun > 0 ? mDirection : mPreviousDirection;
    int opposite = (direction + 4) % 8;
    const tCellPoint_00637780& start = mCells[firstCell];
    const tCellPoint_00637780& end = mCells[lastCell];
    tCellPoint_00637780 startCorners[2], endCorners[2];
    bool fixed = false;

    startCorners[0].x = kEndCornersA_00AA8AE0[direction][0] + start.x;
    startCorners[0].z = kEndCornersA_00AA8AE0[direction][1] + start.z;
    startCorners[1].x = kEndCornersB_00AA8AA0[direction][0] + start.x;
    startCorners[1].z = kEndCornersB_00AA8AA0[direction][1] + start.z;
    endCorners[0].x = kEndCornersA_00AA8AE0[opposite][0] + end.x;
    endCorners[0].z = kEndCornersA_00AA8AE0[opposite][1] + end.z;
    endCorners[1].x = kEndCornersB_00AA8AA0[opposite][0] + end.x;
    endCorners[1].z = kEndCornersB_00AA8AA0[opposite][1] + end.z;

    cS3DVector3 points[4];
    for (int side = 0; side < 2; ++side)
    {
        points[side].x = startCorners[side].x * mCellSize;
        points[side].z = startCorners[side].z * mCellSize;
        points[side + 2].x = endCorners[side].x * mCellSize;
        points[side + 2].z = endCorners[side].z * mCellSize;
    }

    float elevationB, elevationA;
    float startHeight, endHeight;
    if (firstHeight <= 0.0f)
    {
        int vertexA = (int)mVertexStride * startCorners[0].z + startCorners[0].x;
        int vertexB = (int)mVertexStride * startCorners[1].z + startCorners[1].x;
        GetElevationForReferencePlaneVertex(vertexA, elevationA, fixed);
        if (fixed)
            startHeight = elevationA;
        else
        {
            GetElevationForReferencePlaneVertex(vertexB, elevationB, fixed);
            if (fixed)
                startHeight = elevationB;
            else
                startHeight = (elevationA + elevationB) * 0.5f;
        }
    }
    else
        startHeight = firstHeight;

    if (lastHeight <= 0.0f)
    {
        int vertexA = (int)mVertexStride * endCorners[0].z + endCorners[0].x;
        int vertexB = (int)mVertexStride * endCorners[1].z + endCorners[1].x;
        GetElevationForReferencePlaneVertex(vertexA, elevationA, fixed);
        if (fixed)
            endHeight = elevationA;
        else
        {
            GetElevationForReferencePlaneVertex(vertexB, elevationB, fixed);
            if (fixed)
                endHeight = elevationB;
            else
                endHeight = (elevationA + elevationB) * 0.5f;
        }
    }
    else
        endHeight = lastHeight;

    points[0].y = startHeight;
    points[1].y = startHeight;
    points[2].y = endHeight;
    points[3].y = endHeight;
    if (firstRun == lastRun && firstRun >= mFirstRun)
    {
        plane->a = plane->c = 0.0f;
        plane->b = 1.0f;
        plane->d = -startHeight;
        return;
    }
    TriangleToPlaneEquation_00637780(&points[0], &points[1], &points[2], plane);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
