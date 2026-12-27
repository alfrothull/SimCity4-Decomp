#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

// default fill value of an unset vector component
extern float g_unsetComponent_00B46778_0064DB30;

struct cS3DVector3_0064DB30 {
    float x, y, z;
    cS3DVector3_0064DB30() : x(g_unsetComponent_00B46778_0064DB30), y(g_unsetComponent_00B46778_0064DB30), z(g_unsetComponent_00B46778_0064DB30) {}
    cS3DVector3_0064DB30(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    float &operator[](int i) { return (&x)[i]; }
};
struct cS3DMatrix3_0064DB30 {
    cS3DVector3_0064DB30 rows[3];
    // codegen-only: __forceinline because the implicit ctor stays a call; the original expands it here
    __forceinline cS3DMatrix3_0064DB30() {}
    void SetColumn_0064DB30(int i, const cS3DVector3_0064DB30 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
    void SetIdentity()
    {
        SetColumn_0064DB30(0, cS3DVector3_0064DB30(1.0f, 0.0f, 0.0f));
        SetColumn_0064DB30(1, cS3DVector3_0064DB30(0.0f, 1.0f, 0.0f));
        SetColumn_0064DB30(2, cS3DVector3_0064DB30(0.0f, 0.0f, 1.0f));
    }
};
struct cS3DTransform_0064DB30 {
    unsigned char changeCount_0064DB30;
    unsigned char changeFlags_0064DB30;
    cS3DMatrix3_0064DB30 rotation;    // +0x04
    cS3DVector3_0064DB30 position;    // +0x28
    float scale;             // +0x34
    // codegen-only: __forceinline because plain inline leaves a call; the original expands it here
    __forceinline cS3DTransform_0064DB30() : changeCount_0064DB30(0), changeFlags_0064DB30(0) { SetIdentity(); }
    void SetIdentity()
    {
        rotation.SetIdentity();
        scale = 1.0f;
        position.Set(0.0f, 0.0f, 0.0f);
        changeFlags_0064DB30 = 0;
        changeCount_0064DB30 = 0;
    }
};

struct cIPowerPole_0064DB30 {                  // vtable 0xAA9CB8 (name inferred)
    virtual void vfn_a_0x00_0064DB30() = 0;
};
struct cISecondInterface_0064DB30 {             // vtable 0xA81174
    virtual void vfn_b_0x00_0064DB30() = 0;
    virtual void vfn_b_0x04_0064DB30() = 0;
    virtual void vfn_b_0x08_0064DB30() = 0;
    virtual void vfn_b_0x0c_0064DB30() = 0;
};

// cSC4Occupant_0064DB30, laid out as in the integrated constructor 0x5E9220
struct cOccupantInterface0_0064DB30 { virtual void a0_0064DB30() = 0; };
struct cOccupantInterface1_0064DB30 { virtual void b0_0064DB30() = 0; };
struct cPropertyBase0_0064DB30 { virtual void c0_0064DB30(); int field_0x4[4]; };
struct cPropertyBase1_0064DB30 { virtual void e0_0064DB30(); };
struct cPropertyHolder_0064DB30 : cPropertyBase0_0064DB30, cPropertyBase1_0064DB30 {
    cPropertyHolder_0064DB30();
    ~cPropertyHolder_0064DB30();
    int field_0x18;
    unsigned type;
    unsigned char field_0x20;
};
struct cOccupantFlags_0064DB30 { short field_0x0; char field_0x2; char field_0x3; };
struct cSC4Occupant_0064DB30 : cOccupantInterface0_0064DB30, cOccupantInterface1_0064DB30, cPropertyHolder_0064DB30, cOccupantFlags_0064DB30 {
    void *field_0x30;
    cSC4Occupant_0064DB30();                    // 0x5E9220
    virtual void a0_0064DB30();
    virtual void b0_0064DB30();
    virtual void c0_0064DB30();
    virtual void e0_0064DB30();
};

// cS3DModelInstanceBasic_0064DB30, laid out as in the integrated constructor 0x801CF0
struct cS3DModelInstanceBase_0064DB30 {
    virtual void d0_0064DB30() = 0;
};
struct cS3DModelInstanceBasic_0064DB30 : public virtual cS3DModelInstanceBase_0064DB30 {
    int field_0x8, field_0xc;
    short field_0x10;
    int kind;                          // +0x14
    bool field_0x18, field_0x19;
    float field_0x1c[3];
    float field_0x28;
    virtual void own();
    void d0_0064DB30();
    cS3DModelInstanceBasic_0064DB30();          // 0x801CF0
};


// element types as in the matched members 0x0064BE50 and 0x0064C2C0
struct cISC4WireOccupant_0064DB30;
struct sPoleConnection_0064DB30 {
    cISC4WireOccupant_0064DB30 *wire;
    char pad_0x04[5];
    bool isRemote;                   // +0x09
    unsigned int cellX, cellZ;       // +0x0c
    char pad_0x14[0x18];
};
struct WallVertex_0064DB30 { float x, y, z; unsigned char r, g, b, a; float u, v; };
typedef std::vector<WallVertex_0064DB30> tVertexList_0064DB30;

class cSC4PowerPoleOccupant_0064DB30 : public cIPowerPole_0064DB30, public cISecondInterface_0064DB30, public cSC4Occupant_0064DB30, public cS3DModelInstanceBasic_0064DB30 {
public:
    cSC4PowerPoleOccupant_0064DB30();
    virtual void vfn_a_0x00_0064DB30();
    virtual void vfn_b_0x00_0064DB30();
    virtual void vfn_b_0x04_0064DB30();
    virtual void vfn_b_0x08_0064DB30();
    virtual void vfn_b_0x0c_0064DB30();
    virtual void a0_0064DB30();
    virtual void b0_0064DB30();
    virtual void c0_0064DB30();
    virtual void e0_0064DB30();
    virtual void own();
    virtual void d0_0064DB30();

    cS3DTransform_0064DB30 mTransform;        // +0x68
    cS3DVector3_0064DB30 mPosition_0064DB30;           // +0xa0
    std::vector<sPoleConnection_0064DB30> mConnections;   // +0xac
    uint32_t field_0xb8_0064DB30;
    cRZAutoRefCount<cIGZUnknown> field_0xbc;
    int field_0xc0_0064DB30, field_0xc4_0064DB30;
    uint32_t field_0xc8_0064DB30, field_0xcc_0064DB30;
    bool field_0xd0_0064DB30;
    uint32_t pad_0xd4[4];            // not set here
    uint32_t field_0xe4_0064DB30;
    tVertexList_0064DB30 mVertices;   // +0xe8
    tVertexList_0064DB30 mWalls[2];           // +0xf4 (two vectors, from the destructor 0x0064DFC0)
    float mBaseHeight_0064DB30;               // +0x10c
    bool field_0x110_0064DB30, field_0x111_0064DB30, field_0x112_0064DB30;
    cRZAutoRefCount<cIGZUnknown> field_0x114;
    bool field_0x118_0064DB30;
};

#pragma code_seg(".text$0064DB30")
cSC4PowerPoleOccupant_0064DB30::cSC4PowerPoleOccupant_0064DB30()
    : mPosition_0064DB30(0.0f, 0.0f, 0.0f), field_0xb8_0064DB30(0),
      field_0xc0_0064DB30(-1), field_0xc4_0064DB30(-1),
      field_0xc8_0064DB30(0), field_0xcc_0064DB30(0),
      field_0xd0_0064DB30(true),
      field_0xe4_0064DB30(0),
      mBaseHeight_0064DB30(0.0f),
      field_0x110_0064DB30(false), field_0x111_0064DB30(false), field_0x112_0064DB30(false),
      field_0x118_0064DB30(false)
{
    type = 0x2890d4de;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
