struct cS3DVector3_00581F80 {
    float x, y, z;
    cS3DVector3_00581F80() {}
    cS3DVector3_00581F80(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    float &operator[](int i) { return (&x)[i]; }
};
struct cS3DMatrix3_00581F80 {
    cS3DVector3_00581F80 rows[3];
    void SetColumn_00581F80(int i, const cS3DVector3_00581F80 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
    void SetIdentity()
    {
        SetColumn_00581F80(0, cS3DVector3_00581F80(1.0f, 0.0f, 0.0f));
        SetColumn_00581F80(1, cS3DVector3_00581F80(0.0f, 1.0f, 0.0f));
        SetColumn_00581F80(2, cS3DVector3_00581F80(0.0f, 0.0f, 1.0f));
    }
};
struct cS3DTransform_00581F80 {
    unsigned char changeCount;     // +0x00
    unsigned char changeFlags;     // +0x01, zero for an identity transform
    cS3DMatrix3_00581F80 rotation;          // +0x04
    cS3DVector3_00581F80 position;          // +0x28
    float scale;                   // +0x34
    void MakeIdentity()
    {
        if (changeFlags) {
            rotation.SetIdentity();
            scale = 1.0f;
            position.Set(0.0f, 0.0f, 0.0f);
            changeFlags = 0;
            ++changeCount;
        }
    }
};
struct cTransformUser_00581F80 {
    unsigned char pad_0x00[8];
    bool field_0x08;
    unsigned char pad_0x09[0x70 - 0x09];
    int field_0x70;
    cS3DTransform_00581F80 transform;       // +0x74
    void Reset();
};
#pragma code_seg(".text$00581F80")
void cTransformUser_00581F80::Reset()
{
    field_0x08 = false;
    transform.MakeIdentity();
    field_0x70 = -1;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
