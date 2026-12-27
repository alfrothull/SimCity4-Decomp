struct cS3DVector3_00507120 {
    float x, y, z;
    cS3DVector3_00507120() {}
    cS3DVector3_00507120(float a, float b, float c) : x(a), y(b), z(c) {}
    float &operator[](int i) { return (&x)[i]; }
    cS3DVector3_00507120& operator=(const cS3DVector3_00507120& o) { x = o.x; y = o.y; z = o.z; return *this; }
    cS3DVector3_00507120 operator-(const cS3DVector3_00507120& o) const { return cS3DVector3_00507120(x - o.x, y - o.y, z - o.z); }
    cS3DVector3_00507120 operator+(const cS3DVector3_00507120& o) const { return cS3DVector3_00507120(x + o.x, y + o.y, z + o.z); }
    cS3DVector3_00507120 operator*(float s) const { return cS3DVector3_00507120(x * s, y * s, z * s); }
};
struct IDispatchTarget_00507120 {
    virtual void s0_00507120(); virtual void s1(); virtual void s2(); virtual void s3_00507120();
    virtual void s4_00507120(); virtual void s5_00507120(); virtual void s6_00507120(); virtual void s7_00507120();
    virtual void GetPosition(cS3DVector3_00507120* out);
};
struct ICity_00507120 {
    virtual void s0_00507120(); virtual void s1(); virtual void s2(); virtual void s3_00507120(); virtual void s4_00507120();
    virtual void s5_00507120(); virtual void s6_00507120(); virtual void s7_00507120(); virtual void s8_00507120(); virtual void s9_00507120();
    virtual void s10_00507120(); virtual void s11_00507120(); virtual void s12_00507120(); virtual void s13_00507120(); virtual void s14_00507120();
    virtual void s15_00507120(); virtual void s16_00507120(); virtual void s17_00507120(); virtual void s18_00507120(); virtual void s19_00507120();
    virtual void s20_00507120(); virtual void s21_00507120(); virtual void s22_00507120(); virtual void s23_00507120(); virtual void s24_00507120();
    virtual void s25_00507120(); virtual void s26_00507120(); virtual void s27_00507120(); virtual void s28_00507120(); virtual void s29_00507120();
    virtual void s30_00507120(); virtual void s31_00507120(); virtual void s32_00507120(); virtual void s33_00507120(); virtual void s34_00507120();
    virtual void s35_00507120(); virtual void s36_00507120(); virtual void s37_00507120(); virtual void s38_00507120(); virtual void s39_00507120();
    virtual void s40_00507120(); virtual void s41_00507120(); virtual void s42_00507120(); virtual void s43_00507120(); virtual void s44_00507120();
    virtual void s45_00507120(); virtual void s46_00507120(); virtual void s47_00507120(); virtual void s48_00507120(); virtual void s49_00507120();
    virtual void s50_00507120(); virtual void s51_00507120(); virtual void s52_00507120(); virtual void s53_00507120(); virtual void s54_00507120();
    virtual void s55_00507120(); virtual void s56_00507120(); virtual void s57_00507120(); virtual void s58_00507120(); virtual void s59_00507120();
    virtual void s60_00507120(); virtual void s61_00507120(); virtual void s62_00507120(); virtual void s63_00507120(); virtual void s64_00507120();
    virtual void s65_00507120(); virtual void s66_00507120(); virtual void s67_00507120(); virtual void s68_00507120(); virtual void s69_00507120();
    virtual void s70_00507120(); virtual void s71_00507120(); virtual void s72_00507120(); virtual void s73_00507120(); virtual void s74_00507120();
    virtual void s75_00507120(); virtual void s76_00507120(); virtual void s77_00507120(); virtual void s78_00507120(); virtual void s79_00507120();
    virtual void s80_00507120(); virtual void s81_00507120(); virtual void s82_00507120(); virtual void s83_00507120(); virtual void s84_00507120();
    virtual void s85_00507120(); virtual void s86_00507120(); virtual void s87_00507120(); virtual void s88_00507120(); virtual void s89_00507120();
    virtual void s90_00507120(); virtual void s91_00507120(); virtual void s92_00507120(); virtual void s93_00507120(); virtual void s94_00507120();
    virtual void s95_00507120(); virtual void s96_00507120();
    virtual void CellCenterToPosition(int x, int z, float* px, float* pz);
};
struct ITerrain_00507120 {
    virtual void s0_00507120(); virtual void s1(); virtual void s2(); virtual void s3_00507120(); virtual void s4_00507120();
    virtual void s5_00507120(); virtual void s6_00507120(); virtual void s7_00507120(); virtual void s8_00507120(); virtual void s9_00507120();
    virtual void s10_00507120(); virtual void s11_00507120(); virtual void s12_00507120(); virtual void s13_00507120(); virtual void s14_00507120();
    virtual void s15_00507120(); virtual void s16_00507120(); virtual void s17_00507120();
    virtual float GetAltitude(float x, float z);
};
struct DispatchLocation_00507120 {
    int type;
    union {
        IDispatchTarget_00507120* target;
        struct { float x, y, z; } pos;
        struct { int x, z; } cell;
        struct { int x1, z1, x2, z2; } cells;
    };
};
extern ICity_00507120* g_city_00507120;
extern float gDefaultCoordinate_00507120;   // 0x00B21BA4
extern float gScale_00507120;   // 0x00B09978
struct cSC4AutomataManager_00507120 {
    char p0[0xa7c];
    ITerrain_00507120* terrain;   // 0xa7c
    bool TranslateDispatchLocation(const DispatchLocation_00507120* location, cS3DVector3_00507120* out);
};
#pragma code_seg(".text$00507120")
bool cSC4AutomataManager_00507120::TranslateDispatchLocation(const DispatchLocation_00507120* location, cS3DVector3_00507120* out)
{
    bool ok = true;
    switch (location->type) {
    case 0:
        if (location->target)
            location->target->GetPosition(out);
        else
            ok = false;
        break;
    case 1:
        out->x = location->pos.x;
        out->y = location->pos.y;
        out->z = location->pos.z;
        break;
    case 2:
        g_city_00507120->CellCenterToPosition(location->cell.x, location->cell.z, &(*out)[0], &(*out)[2]);
        (*out)[1] = terrain->GetAltitude((*out)[0], (*out)[2]);
        break;
    case 3: {
        cS3DVector3_00507120 a(gDefaultCoordinate_00507120, gDefaultCoordinate_00507120, gDefaultCoordinate_00507120);
        cS3DVector3_00507120 b(gDefaultCoordinate_00507120, gDefaultCoordinate_00507120, gDefaultCoordinate_00507120);
        g_city_00507120->CellCenterToPosition(location->cells.x1, location->cells.z1, &a[0], &a[2]);
        g_city_00507120->CellCenterToPosition(location->cells.x2, location->cells.z2, &b[0], &b[2]);
        *out = a + (b - a) * (gScale_00507120 * 0.5f);
        (*out)[1] = terrain->GetAltitude((*out)[0], (*out)[2]);
        break;
    }
    default:
        ok = false;
    }
    return ok;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
