//@@block 00535BF0
// default fill value of an unset vector component
extern float DAT_00b22898_00535BF0;

struct cS3DVector3_00535BF0 {
    float x, y, z;
    cS3DVector3_00535BF0() : x(DAT_00b22898_00535BF0), y(DAT_00b22898_00535BF0), z(DAT_00b22898_00535BF0) {}
    cS3DVector3_00535BF0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float &operator[](int i) { return (&x)[i]; }
};
struct cS3DMatrix3_00535BF0 {
    cS3DVector3_00535BF0 rows[3];
    // codegen-only: __forceinline because the implicit ctor stays a call; the original expands it here
    __forceinline cS3DMatrix3_00535BF0() {}
    void SetColumn_00535BF0(int i, const cS3DVector3_00535BF0 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
    void SetIdentity()
    {
        SetColumn_00535BF0(0, cS3DVector3_00535BF0(1.0f, 0.0f, 0.0f));
        SetColumn_00535BF0(1, cS3DVector3_00535BF0(0.0f, 1.0f, 0.0f));
        SetColumn_00535BF0(2, cS3DVector3_00535BF0(0.0f, 0.0f, 1.0f));
    }
};
struct cS3DTransform_00535BF0 {
    unsigned char changeCount_00535BF0;
    unsigned char changeFlags_00535BF0;
    cS3DMatrix3_00535BF0 rotation;    // +0x04
    cS3DVector3_00535BF0 position;    // +0x28
    float scale;             // +0x34
    // codegen-only: __forceinline because plain inline leaves a call; the original expands it here
    __forceinline cS3DTransform_00535BF0() : changeCount_00535BF0(0), changeFlags_00535BF0(0) { SetIdentity(); }
    void SetIdentity()
    {
        rotation.SetIdentity();
        scale = 1.0f;
        position[0] = 0.0f;
        position[1] = 0.0f;
        position[2] = 0.0f;
        changeFlags_00535BF0 = 0;
        changeCount_00535BF0 = 0;
    }
};
// one dynamic-object instance of a helicopter: its position and two transforms
struct DYOBJ_INST_00535BF0
{
	int field_0x00[6];
	cS3DVector3_00535BF0 position;          // +0x18
	cS3DTransform_00535BF0 transform;       // +0x24
	cS3DTransform_00535BF0 field_0x5c;      // +0x5c
	DYOBJ_INST_00535BF0();
};
#pragma code_seg(".text$00535BF0")
DYOBJ_INST_00535BF0::DYOBJ_INST_00535BF0()
{
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
