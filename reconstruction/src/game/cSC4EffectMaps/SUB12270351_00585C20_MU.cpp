#include <vector>
extern float DAT_00b22c50_00585C20;   // default value of a cS3DVector3_00585C20 component
struct cS3DVector3_00585C20
{
    float x, y, z;
    cS3DVector3_00585C20() : x(DAT_00b22c50_00585C20), y(DAT_00b22c50_00585C20), z(DAT_00b22c50_00585C20) {}
    cS3DVector3_00585C20(float px, float py, float pz) : x(px), y(py), z(pz) {}
    cS3DVector3_00585C20(const cS3DVector3_00585C20 &o) : x(o.x), y(o.y), z(o.z) {}
    cS3DVector3_00585C20 operator*(float s) const { return cS3DVector3_00585C20(x * s, y * s, z * s); }
    cS3DVector3_00585C20 &operator+=(const cS3DVector3_00585C20 &o) { x += o.x; y += o.y; z += o.z; return *this; }
};
struct Box_00585C20
{
    cS3DVector3_00585C20 low, high;
    Box_00585C20(float x0, float y0, float z0, float x1, float y1, float z1)
    {
        low.x = x0; low.y = y0; low.z = z0;
        high.x = x1; high.y = y1; high.z = z1;
    }
};
class cS3DMeshBuilder_00585C20
{
public:
    void Clear();                                  // 0x801660
    cS3DMeshBuilder_00585C20 &SetDirLight(const cS3DVector3_00585C20 &direction);   // 0x800f80
    cS3DMeshBuilder_00585C20 &SetColour(const float *rgb);          // 0x800f30
    cS3DMeshBuilder_00585C20 &SetNormal(const cS3DVector3_00585C20 &normal);        // 0x800f10
};
void BoxCorners_00585C20(const Box_00585C20 &box_00585C20, cS3DVector3_00585C20 *corners);                     // 0x800fa0
void AddBoxMesh_00585C20(cS3DMeshBuilder_00585C20 &mesh, const cS3DVector3_00585C20 *corners);        // 0x8014d0
extern const float DAT_00b0a230_00585C20[3];   // red
extern const float DAT_00b0a23c_00585C20[3];   // yellow
extern const float DAT_00b0a248_00585C20[3];   // blue
class cHeightSource_00585C20   // TODO(layout): only the slot used here is known
{
public:
    virtual void vfn_0x00_00585C20();
    virtual void vfn_0x04_00585C20();
    virtual void vfn_0x08_00585C20();
    virtual void vfn_0x0c_00585C20();
    virtual void vfn_0x10_00585C20();
    virtual void vfn_0x14_00585C20();
    virtual void vfn_0x18_00585C20();
    virtual void vfn_0x1c_00585C20();
    virtual void vfn_0x20_00585C20();
    virtual void vfn_0x24_00585C20();
    virtual void vfn_0x28_00585C20();
    virtual void vfn_0x2c_00585C20();
    virtual void vfn_0x30_00585C20();
    virtual void vfn_0x34_00585C20();
    virtual float GetHeight(int x, int z);   // +0x38
};
class cSC4EffectMaps_00585C20
{
public:
    virtual void vfn_0x00_00585C20();
    virtual void vfn_0x04_00585C20();
    virtual void vfn_0x08_00585C20();
    virtual void vfn_0x0c_00585C20();
    virtual void vfn_0x10_00585C20();
    virtual void vfn_0x14_00585C20();
    virtual void vfn_0x18_00585C20();
    virtual float GetCellHeight_00585C20(int map, int x, int z);      // +0x1c
    virtual cS3DVector3_00585C20 GetNormal_00585C20(int map, float x, float z);       // +0x20
    void UpdateMapsMesh();
    char pad_0x4[8];
    cHeightSource_00585C20 *terrain;                  // +0xc
    int field_0x10;
    std::vector<std::vector<float> > maps;   // +0x14
    char pad_0x20[8];
    unsigned int width;                      // +0x28
    unsigned int depth;                      // +0x2c
    unsigned int cellSize;                   // +0x30
    char pad_0x34[0x18];
    cS3DMeshBuilder_00585C20 mesh;                    // +0x4c
};
#pragma code_seg(".text$00585C20")
void cSC4EffectMaps_00585C20::UpdateMapsMesh()
{
    if (maps.empty())
        return;
    mesh.Clear();
    mesh.SetDirLight(cS3DVector3_00585C20(0.25f, 0.5f, 1.0f));
    mesh.SetColour(DAT_00b0a23c_00585C20);
    mesh.SetNormal(cS3DVector3_00585C20(0.0f, 1.0f, 0.0f));
    float cell = (float)cellSize;
    for (int z = 0; z < depth; ++z)
    {
        for (int x = 0; x < width; ++x)
        {
            if (maps[0][width * z + x] != 0.0f)
            {
                float halfWidth = cell * 0.45;
                float ground = terrain->GetHeight(x, z);
                float height = GetCellHeight_00585C20(0, x, z);
                if (height < ground)
                {
                    height += (ground - height) * 2.0f;
                    mesh.SetColour(DAT_00b0a230_00585C20);
                }
                else
                {
                    mesh.SetColour(DAT_00b0a23c_00585C20);
                }
                Box_00585C20 box_00585C20(x * cell - halfWidth, ground, z * cell - halfWidth, x * cell + halfWidth, height, z * cell + halfWidth);
                cS3DVector3_00585C20 corners[8];
                BoxCorners_00585C20(box_00585C20, corners);
                AddBoxMesh_00585C20(mesh, corners);
                mesh.SetColour(DAT_00b0a248_00585C20);
                cS3DVector3_00585C20 normal = GetNormal_00585C20(0, x * cell, z * cell);
                float capWidth = cell * 0.1;
                Box_00585C20 cap_00585C20(x * cell - capWidth, height, z * cell - capWidth, x * cell + capWidth, height, z * cell + capWidth);
                BoxCorners_00585C20(cap_00585C20, corners);
                corners[2] += normal * cell;
                corners[3] += normal * cell;
                corners[6] += normal * cell;
                corners[7] += normal * cell;
                AddBoxMesh_00585C20(mesh, corners);
            }
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
