#include <vector>
#include <string>

typedef unsigned int uint32_t;
typedef unsigned short uint16_t;

// Two float constants of this unit. The binary copies their bits into a temporary before it uses the value.
union tFloatBits_005B0FE0 {
    int bits;
    float value;
};
extern tFloatBits_005B0FE0 DAT_00b22d54_005B0FE0;        // value of a vector component that has not been set
extern tFloatBits_005B0FE0 DAT_00b0a5d0_005B0FE0;        // 1.0

inline float ReadFloat_005B0FE0(const tFloatBits_005B0FE0 &constant)
{
    tFloatBits_005B0FE0 copy;
    copy.bits = constant.bits;
    return copy.value;
}

struct cS3DVector3_005B0FE0 {
    float x, y, z;
    explicit cS3DVector3_005B0FE0(const float &v) : x(v), y(v), z(v) {}
    cS3DVector3_005B0FE0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    cS3DVector3_005B0FE0(const cS3DVector3_005B0FE0 &other) : x(other.x), y(other.y), z(other.z) {}
    cS3DVector3_005B0FE0 operator-() const { return cS3DVector3_005B0FE0(-x, -y, -z); }
};
struct cS3DVector2_005B0FE0 {
    float x, y;
    cS3DVector2_005B0FE0(float ax, float ay) : x(ax), y(ay) {}
};
extern cS3DVector3_005B0FE0 DAT_00b0a5d4_005B0FE0;       // (1, 1, 1)

struct cS3DBox3_005B0FE0 {
    cS3DVector3_005B0FE0 min;
    cS3DVector3_005B0FE0 max;
    cS3DBox3_005B0FE0(const cS3DVector3_005B0FE0 &lo, const cS3DVector3_005B0FE0 &hi) : min(lo), max(hi) {}
};

// Elements of the vectors at 0x108 and 0x1b8, from their read functions 0x005B0930 and 0x005B09D0.
struct sEntry_005B0930_005B0FE0 {
    float field_0x00_005B0FE0;
    cS3DVector3_005B0FE0 vector_0x04;
    cS3DVector3_005B0FE0 vector_0x10;
};
struct sEntry_005B09D0_005B0FE0 {
    cS3DVector3_005B0FE0 vector_0x00;
    cS3DVector3_005B0FE0 vector_0x0c;
    float field_0x18_005B0FE0;
    float field_0x1c_005B0FE0;
};

// Element of the vector at 0x1cc, which the destructor destroys out of line (0x006B7180).
struct sParticleModelEntry_005B0FE0 {
    ~sParticleModelEntry_005B0FE0();
    uint32_t pad_0x00;
};

// The members follow the read function 0x005B1DC0, which reads each of them with the reader of its type
// (0x005DA4F0 a cS3DVector2_005B0FE0, 0x005DA550 a cS3DVector3_005B0FE0, 0x005DA5B0 a cS3DBox3_005B0FE0, stream slots for the numbers).
class cSC4ParticlesDescriptionBase_005B0FE0 {
public:
    cSC4ParticlesDescriptionBase_005B0FE0();

    uint32_t field_0x00_005B0FE0;
    uint32_t field_0x04_005B0FE0;
    uint32_t field_0x08_005B0FE0;
    cS3DVector2_005B0FE0 range_0x0c_005B0FE0;
    float field_0x14_005B0FE0;
    uint32_t field_0x18_005B0FE0;
    float field_0x1c_005B0FE0;
    cS3DVector2_005B0FE0 range_0x20_005B0FE0;
    cS3DVector2_005B0FE0 range_0x28_005B0FE0;
    cS3DBox3_005B0FE0 box_0x30_005B0FE0;
    cS3DVector2_005B0FE0 range_0x48_005B0FE0;
    cS3DBox3_005B0FE0 bounds;                       // +0x50
    float field_0x68_005B0FE0;
    float field_0x6c_005B0FE0;
    float field_0x70_005B0FE0;
    float field_0x74_005B0FE0;
    float field_0x78_005B0FE0;
    cS3DVector3_005B0FE0 vector_0x7c_005B0FE0;
    // the vectors are the members that the destructor 0x0059ECB0 frees
    std::vector<float> values_0x88;
    std::vector<cS3DVector3_005B0FE0> values_0x94;
    std::vector<float> values_0xa0;
    std::vector<float> values_0xac;
    std::vector<float> values_0xb8;
    std::vector<float> values_0xc4;
    uint32_t field_0xd0_005B0FE0;
    bool field_0xd4_005B0FE0;
    bool field_0xd5_005B0FE0;
    float field_0xd8_005B0FE0;
    float field_0xdc_005B0FE0;
    cS3DVector3_005B0FE0 vector_0xe0_005B0FE0;
    float field_0xec_005B0FE0;
    float field_0xf0_005B0FE0;
    cS3DVector3_005B0FE0 vector_0xf4_005B0FE0;
    float field_0x100_005B0FE0;
    float field_0x104_005B0FE0;
    std::vector<sEntry_005B0930_005B0FE0> values_0x108;
    float field_0x114_005B0FE0;
    cS3DVector2_005B0FE0 range_0x118_005B0FE0;
    cS3DVector3_005B0FE0 vector_0x120_005B0FE0;
    std::vector<float> values_0x12c;
    float field_0x138_005B0FE0;
    float field_0x13c_005B0FE0;
    float field_0x140_005B0FE0;
    float field_0x144_005B0FE0;
    float field_0x148_005B0FE0;
    float field_0x14c_005B0FE0;
    float field_0x150_005B0FE0;
    float field_0x154_005B0FE0;
    cS3DVector2_005B0FE0 range_0x158_005B0FE0;
    std::string name;                      // +0x160
    uint16_t field_0x16c_005B0FE0;
    uint16_t field_0x16e_005B0FE0;
    float field_0x170_005B0FE0;
    cS3DVector2_005B0FE0 range_0x174_005B0FE0;
    cS3DVector2_005B0FE0 range_0x17c_005B0FE0;
    float field_0x184_005B0FE0;
    float field_0x188_005B0FE0;
    cS3DVector3_005B0FE0 vector_0x18c_005B0FE0;
    float field_0x198_005B0FE0;
    float field_0x19c_005B0FE0;
    float field_0x1a0_005B0FE0;
    std::vector<float> values_0x1a4;
    float field_0x1b0_005B0FE0;
    uint32_t field_0x1b4_005B0FE0;
    std::vector<sEntry_005B09D0_005B0FE0> values_0x1b8;
    float field_0x1c4_005B0FE0;
    uint32_t field_0x1c8;                  // not set here
    std::vector<sParticleModelEntry_005B0FE0> values_0x1cc;
    float field_0x1d8_005B0FE0;
    float field_0x1dc_005B0FE0;
    std::vector<uint32_t> values_0x1e0;
    float field_0x1ec_005B0FE0;
    float field_0x1f0_005B0FE0;
    std::vector<float> values_0x1f4;
    float field_0x200_005B0FE0;
};

#pragma code_seg(".text$005B0FE0")
cSC4ParticlesDescriptionBase_005B0FE0::cSC4ParticlesDescriptionBase_005B0FE0()
    : field_0x00_005B0FE0(0),
      field_0x04_005B0FE0(0),
      field_0x08_005B0FE0(0),
      range_0x0c_005B0FE0(2.0f, 2.0f),
      field_0x14_005B0FE0(1.0f),
      field_0x18_005B0FE0(0),
      field_0x1c_005B0FE0(0.0f),
      range_0x20_005B0FE0(-1.0f, -1.0f),
      range_0x28_005B0FE0(-1.0f, -1.0f),
      box_0x30_005B0FE0(cS3DVector3_005B0FE0(0.0f, 1.0f, 0.0f), cS3DVector3_005B0FE0(0.0f, 1.0f, 0.0f)),
      range_0x48_005B0FE0(0.0f, 0.0f),
      bounds(-cS3DVector3_005B0FE0(ReadFloat_005B0FE0(DAT_00b0a5d0_005B0FE0)), cS3DVector3_005B0FE0(ReadFloat_005B0FE0(DAT_00b0a5d0_005B0FE0))),
      field_0x68_005B0FE0(0.0f),
      field_0x6c_005B0FE0(0.0f),
      field_0x70_005B0FE0(0.0f),
      field_0x74_005B0FE0(0.0f),
      field_0x78_005B0FE0(0.0f),
      vector_0x7c_005B0FE0(ReadFloat_005B0FE0(DAT_00b22d54_005B0FE0)),
      field_0xd0_005B0FE0(0),
      field_0xd4_005B0FE0(false),
      field_0xd5_005B0FE0(false),
      field_0xd8_005B0FE0(0.0f),
      field_0xdc_005B0FE0(0.0f),
      vector_0xe0_005B0FE0(ReadFloat_005B0FE0(DAT_00b22d54_005B0FE0)),
      field_0xec_005B0FE0(0.0f),
      field_0xf0_005B0FE0(0.0f),
      vector_0xf4_005B0FE0(ReadFloat_005B0FE0(DAT_00b22d54_005B0FE0)),
      field_0x100_005B0FE0(0.0f),
      field_0x104_005B0FE0(0.0f),
      field_0x114_005B0FE0(0.0f),
      range_0x118_005B0FE0(1.0f, 0.0f),
      vector_0x120_005B0FE0(0.0f, 1.0f, 0.0f),
      field_0x138_005B0FE0(0.0f),
      field_0x13c_005B0FE0(0.0f),
      field_0x140_005B0FE0(0.0f),
      field_0x144_005B0FE0(0.0f),
      field_0x148_005B0FE0(0.0f),
      field_0x14c_005B0FE0(-1.0e9f),
      field_0x150_005B0FE0(0.0f),
      field_0x154_005B0FE0(1.0f),
      range_0x158_005B0FE0(-10000.0f, 10000.0f),
      field_0x16c_005B0FE0(0),
      field_0x16e_005B0FE0(1),
      field_0x170_005B0FE0(1.0f),
      range_0x174_005B0FE0(5.0f, 5.0f),
      range_0x17c_005B0FE0(50.0f, 50.0f),
      field_0x184_005B0FE0(0.1f),
      field_0x188_005B0FE0(0.2f),
      vector_0x18c_005B0FE0(ReadFloat_005B0FE0(DAT_00b22d54_005B0FE0)),
      field_0x198_005B0FE0(0.0f),
      field_0x19c_005B0FE0(0.0f),
      field_0x1a0_005B0FE0(0.0f),
      field_0x1b0_005B0FE0(1.0f),
      field_0x1b4_005B0FE0(0),
      field_0x1c4_005B0FE0(0.0f),
      field_0x1d8_005B0FE0(0.0f),
      field_0x1dc_005B0FE0(0.0f),
      field_0x1ec_005B0FE0(0.0f),
      field_0x1f0_005B0FE0(4.0f),
      field_0x200_005B0FE0(4.0f)
{
    values_0x88.push_back(30.0f);
    values_0x94.push_back(DAT_00b0a5d4_005B0FE0);
    values_0xa0.push_back(1.0f);
    values_0xac.push_back(1.0f);
    values_0xb8.push_back(1.0f);
    values_0xc4.push_back(0.0f);
    values_0x1f4.push_back(400.0f);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
