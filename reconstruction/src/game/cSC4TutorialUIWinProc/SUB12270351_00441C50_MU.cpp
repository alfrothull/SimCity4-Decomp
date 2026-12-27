// cSC4TutorialUIWinProc_00441C50::FilterLeftMouseClick (00441C50)
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vfn_,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct cS3DVector3_00441C50 { float x, y, z; cS3DVector3_00441C50() {} cS3DVector3_00441C50(float a, float b, float c) : x(a), y(b), z(c) {} };
// TODO(layout): lot bounding rectangle in cells
struct cSC4CellRect_00441C50 { int x0, z0, x1, z1; bool Contains(int x, int z); };
// 0x0043FDE0, inclusive on all sides; its body must be visible: the copied rectangle is stored late (0x00441D1E-0x00441D37)
// integrated in std/GM20_0043FDE0_M.cpp
inline bool cSC4CellRect_00441C50::Contains(int x, int z) { return x >= x0 && z >= z0 && x <= x1 && z <= z1; }
struct cSC4TutorialTask_00441C50 {
    V1
    virtual void AddRef();
    virtual void Release();
    V1 V1
    virtual cSC4CellRect_00441C50 *GetCells();          // +0x14
    V4 V4 V4 V1 V1
    virtual int GetZoneType();                 // +0x50
};
struct cISC4View3D_00441C50 {
    V1
    virtual void AddRef();
    virtual void Release();
    V1 V16 V16
    virtual bool PickTerrain(int x, int y, cS3DVector3_00441C50 *hit_00441C50, bool snap); // +0x90
};
struct cISC4City_00441C50 {
    V64 V16 V4 V4 V4 V1 V1 V1
    virtual void PositionToCell(float x, float z, int &cellX, int &cellZ); // +0x17c
};
// TODO(layout): roles of the globals and slots are guesses from use
extern cISC4View3D_00441C50 *g_view3D_00441C50;
extern cISC4City_00441C50 *g_city_00441C50;
extern float g_invalidCoordinate_00441C50;
template <class T> struct cRZAutoRefCount {
    T *p;
    cRZAutoRefCount(T *q) : p(q) { if (p) p->AddRef(); }
    ~cRZAutoRefCount() { if (p) p->Release(); }
    T *operator->() const { return p; }
    operator T *() const { return p; }
};
struct cSC4TutorialUIWinProc_00441C50 {
    V4 V4 V1
    virtual cSC4TutorialTask_00441C50 *GetCurrentTask_00441C50();          // +0x24
    char pad_0x4[0x39 - 4];
    bool armed;
    bool FilterLeftMouseClick(long &x, long &y, long phase);
};
#pragma code_seg(".text$00441C50")
bool cSC4TutorialUIWinProc_00441C50::FilterLeftMouseClick(long &x, long &y, long phase)
{
    cRZAutoRefCount<cISC4View3D_00441C50> view_00441C50(g_view3D_00441C50);
    if (!view_00441C50)
        return false;

    cS3DVector3_00441C50 hit_00441C50(g_invalidCoordinate_00441C50, g_invalidCoordinate_00441C50, g_invalidCoordinate_00441C50);
    int cellX = 0;
    int cellZ = 0;
    if (view_00441C50->PickTerrain(x, y, &hit_00441C50, false))
    {
        g_city_00441C50->PositionToCell(hit_00441C50.x, hit_00441C50.z, cellX, cellZ);
        cRZAutoRefCount<cSC4TutorialTask_00441C50> task_00441C50(GetCurrentTask_00441C50());
        if (task_00441C50)
        {
            int zone = task_00441C50->GetZoneType();
            if (zone == 1 || zone == 3 || zone == 2 || zone == 0x11 || zone == 5)
            {
                cSC4CellRect_00441C50 rect = *task_00441C50->GetCells();
                switch (phase)
                {
                case 1:
                    if (armed)
                    {
                        armed = false;
                        if (!rect.Contains(cellX, cellZ))
                        {
                            x = rect.x1 - 1;
                            y = rect.z1 - 1;
                        }
                    }
                    break;
                case 0:
                    if (armed && zone != 3)
                        return rect.Contains(cellX, cellZ);
                    break;
                case -1:
                    if (!armed)
                        armed = rect.Contains(cellX, cellZ);
                    return armed;
                }
            }
        }
    }
    else if (phase == 1 && armed)
        armed = false;
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
