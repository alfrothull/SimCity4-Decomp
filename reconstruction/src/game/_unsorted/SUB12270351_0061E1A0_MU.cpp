#include "gzcom.h"
#include "cRZAutoRefCount.h"

// default fill value of an unset vector component
extern float DAT_00b45298_0061E1A0;

struct cS3DVector3_0061E1A0 {
    float x, y, z;
    cS3DVector3_0061E1A0() : x(DAT_00b45298_0061E1A0), y(DAT_00b45298_0061E1A0), z(DAT_00b45298_0061E1A0) {}
    cS3DVector3_0061E1A0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    float &operator[](int i) { return (&x)[i]; }
};
struct cS3DMatrix3_0061E1A0 {
    cS3DVector3_0061E1A0 rows[3];
    cS3DMatrix3_0061E1A0() {}
    void SetColumn_0061E1A0(int i, const cS3DVector3_0061E1A0 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
    void SetIdentity()
    {
        SetColumn_0061E1A0(0, cS3DVector3_0061E1A0(1.0f, 0.0f, 0.0f));
        SetColumn_0061E1A0(1, cS3DVector3_0061E1A0(0.0f, 1.0f, 0.0f));
        SetColumn_0061E1A0(2, cS3DVector3_0061E1A0(0.0f, 0.0f, 1.0f));
    }
};
struct cS3DTransform_0061E1A0 {
    unsigned char changeCount_0061E1A0;
    unsigned char changeFlags_0061E1A0;
    cS3DMatrix3_0061E1A0 rotation;    // +0x04
    cS3DVector3_0061E1A0 position;    // +0x28
    float scale;             // +0x34
    cS3DTransform_0061E1A0() : changeCount_0061E1A0(0), changeFlags_0061E1A0(0) { SetIdentity(); }
    void SetIdentity()
    {
        rotation.SetIdentity();
        scale = 1.0f;
        position.Set(0.0f, 0.0f, 0.0f);
        changeFlags_0061E1A0 = 0;
        changeCount_0061E1A0 = 0;
    }
};
// cSC4Occupant_0061E1A0, laid out as in the integrated constructor 0x5E9220
struct cOccupantInterface0_0061E1A0 { virtual void a0_0061E1A0() = 0; };
struct cOccupantInterface1_0061E1A0 { virtual void b0_0061E1A0() = 0; };
struct cPropertyBase0_0061E1A0 { virtual void c0_0061E1A0(); int field_0x4[4]; };
struct cPropertyBase1_0061E1A0 { virtual void e0_0061E1A0(); };
struct cPropertyHolder_0061E1A0 : cPropertyBase0_0061E1A0, cPropertyBase1_0061E1A0 {
    cPropertyHolder_0061E1A0();
    ~cPropertyHolder_0061E1A0();
    int field_0x18;
    unsigned type;
    unsigned char field_0x20;
};
struct cOccupantFlags_0061E1A0 { short field_0x0; char field_0x2; char field_0x3; };
struct cSC4Occupant_0061E1A0 : cOccupantInterface0_0061E1A0, cOccupantInterface1_0061E1A0, cPropertyHolder_0061E1A0, cOccupantFlags_0061E1A0 {
    void *field_0x30;
    cSC4Occupant_0061E1A0();                    // 0x5E9220
    virtual void a0_0061E1A0();
    virtual void b0_0061E1A0();
    virtual void c0_0061E1A0();
    virtual void e0_0061E1A0();
};

// cS3DModelInstanceBasic_0061E1A0, laid out as in the integrated constructor 0x801CF0
struct cS3DModelInstanceBase_0061E1A0 {
    virtual void d0_0061E1A0() = 0;
};
struct cS3DModelInstanceBasic_0061E1A0 : public virtual cS3DModelInstanceBase_0061E1A0 {
    int field_0x8, field_0xc;
    short field_0x10;
    int kind;                          // +0x14
    bool field_0x18, field_0x19;
    float field_0x1c[3];
    float field_0x28;
    virtual void own();
    void d0_0061E1A0();
    cS3DModelInstanceBasic_0061E1A0();          // 0x801CF0
};


struct cISC4NetworkOccupant_0061E1A0            // vtable 0x00AA7DB8
{
	virtual void vfn_0x00_0061E1A0() = 0;
};

// Members at +0x10c. TODO(layout): the last one is cleared first (0x0061BF30), as a member initialised ahead of the
// constructor body (possibly a smart pointer).
struct cOccupantState_0x10c_0061E1A0
{
	bool active;
	int first;
	int second;
	cOccupantState_0x10c_0061E1A0() : second(0) { active = false; first = 0; }
};
class cSC4NetworkOccupant_0061E1A0 : public cISC4NetworkOccupant_0061E1A0, public cSC4Occupant_0061E1A0, public cS3DModelInstanceBasic_0061E1A0
{
public:
	cSC4NetworkOccupant_0061E1A0();
	virtual void vfn_0x00_0061E1A0();
	virtual void a0_0061E1A0();
	virtual void b0_0061E1A0();
	virtual void c0_0061E1A0();
	virtual void e0_0061E1A0();
	virtual void own();
	virtual void d0_0061E1A0();

	cS3DTransform_0061E1A0 transform;           // +0x64
	int edgeData[24];                  // +0x9c
	int field_0xfc;
	int field_0x100;
	bool field_0x104;
	bool field_0x105;
	char pad_0x106[2];
	bool field_0x108;
	char pad_0x109[3];
	cOccupantState_0x10c_0061E1A0 state_0x10c;  // +0x10c
	int field_0x118;
	int field_0x11c;
	int field_0x120;
	char pad_0x124[0x18];
	unsigned int networkFlags;         // +0x13c
	int field_0x140;
	int cornerData[8];                 // +0x144
	int field_0x164;
	int field_0x168;
	int field_0x16c;
	int field_0x170;
	int field_0x174;
};

class cISC4PreBuiltModel_0061E1A0 : public cIGZUnknown {};

class cSC4NetworkOccupantWithPreBuiltModel_0061E1A0 : public cSC4NetworkOccupant_0061E1A0    // vtable 0x00AA7038
{
public:
	cSC4NetworkOccupantWithPreBuiltModel_0061E1A0();
	virtual void vfn_0x00_0061E1A0();
	virtual void a0_0061E1A0();
	virtual void b0_0061E1A0();
	virtual void c0_0061E1A0();
	virtual void e0_0061E1A0();
	virtual void own();
	virtual void d0_0061E1A0();

	int pad_0x178[3];
	cS3DVector3_0061E1A0 field_0x184;
	cS3DVector3_0061E1A0 field_0x190;
	int field_0x19c;
	int pad_0x1a0;
	cS3DVector3_0061E1A0 field_0x1a4;
	int field_0x1b0_0061E1A0;
	bool field_0x1b4_0061E1A0;
	int field_0x1b8_0061E1A0;
	int field_0x1bc_0061E1A0;
	signed char field_0x1c0_0061E1A0;
	signed char field_0x1c1_0061E1A0;
	cRZAutoRefCount<cISC4PreBuiltModel_0061E1A0> mModel;             // +0x1c4
	cRZAutoRefCount<cISC4PreBuiltModel_0061E1A0> mSecondaryModel;    // +0x1c8
	int pad_0x1cc;
};

#pragma code_seg(".text$0061E1A0")
cSC4NetworkOccupantWithPreBuiltModel_0061E1A0::cSC4NetworkOccupantWithPreBuiltModel_0061E1A0()
	: field_0x1b0_0061E1A0(0), field_0x1b4_0061E1A0(false), field_0x1b8_0061E1A0(-1), field_0x1bc_0061E1A0(-1), field_0x1c0_0061E1A0(-1), field_0x1c1_0061E1A0(-1)
{
	field_0x16c = 0;
	field_0x168 = 0;
	networkFlags |= 0x400000;
	field_0x184.Set(0.0f, 0.0f, 0.0f);
	field_0x190.Set(0.0f, 0.0f, 0.0f);
	field_0x19c = 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
