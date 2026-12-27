#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct cS3DVector3_004B8D10 { float x, y, z; };
struct Rect_004B8D10 { int x0, y0, x1, y1; };
struct Occ_004B8D10 {
    virtual bool QueryInterface(unsigned riid, void **ppv);
    V1
    virtual void Release();
    V4 V1
    virtual void GetPosition(cS3DVector3_004B8D10 *position);
    V1 V1
    virtual void Set(Rect_004B8D10*);
};
struct IFoo_004B8D10 { V1 V1 virtual void Release(); V4 V1 virtual void Get(int*, int*); };
struct Picker_004B8D10 { V16 V16 V4 virtual bool PickTerrain(int x, int y, cS3DVector3_004B8D10 &position, bool); };   // slot 0x90
struct G43cf4_004B8D10 { V64 V16 V1 V1 V1 virtual bool vfn_0x14c(); };
struct View_004B8D10 { V64 V16 V4 V4 V4 V1 V1 V1 virtual void PositionToCell(float x, float z, int &cellX, int &cellZ); };   // slot 0x17c
struct XX_004B8D10 { V1 V1 V1 virtual int V3(); };
struct Zone_004B8D10 { V1 V1 virtual void Release(); virtual bool V3(int); };
struct cISC4View3DWin_004B8D10 { V16 V1 V1 virtual void V18(Zone_004B8D10**); };
struct LotO_004B8D10 {
    V4 V4 V4 V1 V1
    virtual void V14(Rect_004B8D10*);
    V16 V4 V4
    virtual bool V39();
    V4 V4
    virtual XX_004B8D10* V48();
};
struct Grid_004B8D10 { V4 V1 V1 virtual LotO_004B8D10* V6(int, int, int); };
extern G43cf4_004B8D10* g_b43cf4_004B8D10;
extern cISC4View3DWin_004B8D10* g_b43dc4_004B8D10;
struct Ctl_004B8D10 {
    char pad_0x00[0x1c]; Picker_004B8D10* f1c; char pad_0x20[0xc]; View_004B8D10* f2c; char pad_0x30[8]; Grid_004B8D10* f38;
    char pad_0x3c[0x34]; Occ_004B8D10* f70;
    unsigned Pick_004B8D10(int, int, Occ_004B8D10**);
    bool DoLotPick(int x, int z, Rect_004B8D10* out);
};
#pragma code_seg(".text$004B8D10")
bool Ctl_004B8D10::DoLotPick(int x, int z, Rect_004B8D10* out)
{
    if (!f1c)
        return false;
    if (f70) {
        Occ_004B8D10 *t = f70;
        f70 = 0;
        t->Release();
    }
    Pick_004B8D10(x, z, &f70);
    cS3DVector3_004B8D10 position;
    if (f70)
        f70->GetPosition(&position);
    else {
        // (loaded before the receiver f1c, so it is a local in the original)
        G43cf4_004B8D10 *view = g_b43cf4_004B8D10;
        if (!f1c->PickTerrain(x, z, position, view->vfn_0x14c()))
            return false;
    }
    int a, b;
    f2c->PositionToCell(position.x, position.z, a, b);
    LotO_004B8D10 *lot = f38->V6(a, b, 0);
    Zone_004B8D10 *zn = 0;
    g_b43dc4_004B8D10->V18(&zn);
    Zone_004B8D10 *zp = zn;
    if (lot && lot->V39()) {
        XX_004B8D10 *t = lot->V48();
        if (!t || !zp || zp->V3(t->V3())) {
            lot->V14(out);
            goto done;
        }
    }
    if (f70) {
        IFoo_004B8D10 *foo;
        if (f70->QueryInterface(0xa8c86142, (void **)&foo)) {
            int p, q;
            foo->Get(&p, &q);
            out->x1 = p;
            out->x0 = p;
            out->y1 = q;
            out->y0 = q;
            foo->Release();
        } else
            f70->Set(out);
    } else {
        out->x1 = a;
        out->x0 = a;
        out->y1 = b;
        out->y0 = b;
    }
done:
    if (zn)
        zn->Release();
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
