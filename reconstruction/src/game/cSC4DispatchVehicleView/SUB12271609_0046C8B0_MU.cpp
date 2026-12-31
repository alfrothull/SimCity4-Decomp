// cSC4DispatchVehicleView_0046C8B0::BuildCallNumberDisplay: builds the texture of a dispatched vehicle (its number as text, or its
// icon) and the corners of the two rectangles that are drawn above it, turned towards the camera.
#include <math.h>
#include <set>
#include <map>
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cGZPersistResourceKey.h"
#include "cIGZFont.h"
#include "cIGZPersistResourceManager.h"

extern float DAT_00b21600_0046C8B0;                  // fill value of an unset vector component
struct cS3DVector3_0046C8B0
{
    float x, y, z;
    cS3DVector3_0046C8B0() : x(DAT_00b21600_0046C8B0), y(DAT_00b21600_0046C8B0), z(DAT_00b21600_0046C8B0) {}
    cS3DVector3_0046C8B0(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    cS3DVector3_0046C8B0 &operator=(const cS3DVector3_0046C8B0 &o) { x = o.x; y = o.y; z = o.z; return *this; }
    cS3DVector3_0046C8B0 operator+(const cS3DVector3_0046C8B0 &o) const { return cS3DVector3_0046C8B0(x + o.x, y + o.y, z + o.z); }
    cS3DVector3_0046C8B0 operator-(const cS3DVector3_0046C8B0 &o) const { return cS3DVector3_0046C8B0(x - o.x, y - o.y, z - o.z); }
    cS3DVector3_0046C8B0 operator*(float f) const { return cS3DVector3_0046C8B0(x * f, y * f, z * f); }
    cS3DVector3_0046C8B0 &operator+=(const cS3DVector3_0046C8B0 &o) { x += o.x; y += o.y; z += o.z; return *this; }
    float &operator[](int i) { return (&x)[i]; }
    const float &operator[](int i) const { return (&x)[i]; }
    float Dot(const cS3DVector3_0046C8B0 &o) const { return x * o.x + y * o.y + z * o.z; }
};
// codegen-only: the __forceinline marks of cS3DMatrix3_0046C8B0 and cS3DTransform_0046C8B0 (each one tested: with plain functions cl leaves calls)
struct cS3DMatrix3_0046C8B0
{
    cS3DVector3_0046C8B0 rows[3];
    __forceinline cS3DMatrix3_0046C8B0() {}
    void SetIdentity()
    {
        SetColumn_0046C8B0(0, cS3DVector3_0046C8B0(1.0f, 0.0f, 0.0f));
        SetColumn_0046C8B0(1, cS3DVector3_0046C8B0(0.0f, 1.0f, 0.0f));
        SetColumn_0046C8B0(2, cS3DVector3_0046C8B0(0.0f, 0.0f, 1.0f));
    }
    cS3DVector3_0046C8B0 operator*(const cS3DVector3_0046C8B0 &v) const { return cS3DVector3_0046C8B0(rows[0].Dot(v), rows[1].Dot(v), rows[2].Dot(v)); }
    cS3DVector3_0046C8B0 Column_0046C8B0(int i) const { return cS3DVector3_0046C8B0(rows[0][i], rows[1][i], rows[2][i]); }
    void SetColumn_0046C8B0(int i, const cS3DVector3_0046C8B0 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
    __forceinline void RotateY(float angle)
    {
        float cosine = (float)cos(angle);
        float sine = (float)sin(angle);
        cS3DVector3_0046C8B0 side = Column_0046C8B0(0);
        cS3DVector3_0046C8B0 front = Column_0046C8B0(2);
        SetColumn_0046C8B0(0, side * cosine - front * sine);
        SetColumn_0046C8B0(2, side * sine + front * cosine);
    }
};
struct cS3DTransform_0046C8B0
{
    unsigned char changeCount_0046C8B0;
    unsigned char changeFlags_0046C8B0;              // 1: moved, 2: scaled, 4: rotated
    cS3DMatrix3_0046C8B0 rotation;                   // +0x04
    cS3DVector3_0046C8B0 position;                   // +0x28
    float scale;                            // +0x34
    __forceinline cS3DTransform_0046C8B0() : changeCount_0046C8B0(0), changeFlags_0046C8B0(0) { SetIdentity(); }
    void SetIdentity()
    {
        rotation.SetIdentity();
        scale = 1.0f;
        position = cS3DVector3_0046C8B0(0.0f, 0.0f, 0.0f);
        changeFlags_0046C8B0 = 0;
        changeCount_0046C8B0 = 0;
    }
    // turns and moves v in place, as in 005B3430; the binary has no trace of the scale (1 here)
    __forceinline void TransformPoint(cS3DVector3_0046C8B0 &v) const
    {
        v = rotation * v;
        v += position;
    }
    __forceinline void RotateY(float angle)
    {
        rotation.RotateY(angle);
        changeFlags_0046C8B0 |= 4;
        changeCount_0046C8B0++;
    }
};

class cISC4Occupant_0046C8B0;
cIGZString &RZStringSprintf_0046C8B0(cIGZString &text, const char *format, ...);                 // 0x0090F574
class cISC4AnimatedModel_0046C8B0 : public virtual cIGZUnknown
{
};
class cS3DModelProcessor_0046C8B0;
class SC4ViewUtilities_0046C8B0
{
public:
    void GetZoomAndRotation(int &zoom, int &rotation);          // 0x007F66A0
    float ViewportUnitsToWorldUnits(float units);               // 0x007F6690
    char pad_0x00[0x18];
    float pitch;                            // +0x18
    char pad_0x1c[0x38];
    cS3DVector3_0046C8B0 direction;                  // +0x54
};
struct cGZPixelFormat
{
    int type;
    int bitsPerPixel;
    cGZPixelFormat(int type);               // 0x0044A490
    cGZPixelFormat(const cGZPixelFormat &o) : type(o.type), bitsPerPixel(o.bitsPerPixel) {}
};
class cIGZBuffer : public cIGZUnknown
{
public:
    virtual bool Init(uint32_t width, uint32_t height, cGZPixelFormat format);              // +0x0c
    virtual void vfn_0x10_0046C8B0(); virtual void vfn_0x14_0046C8B0();
    virtual bool Lock(uint32_t flags);      // +0x18
    virtual bool Unlock(uint32_t flags);    // +0x1c
    virtual void vfn_0x20_0046C8B0();
    virtual int Width();                    // +0x24
    virtual int Height();                   // +0x28
    virtual void vfn_0x2c_0046C8B0(); virtual void vfn_0x30_0046C8B0(); virtual void vfn_0x34_0046C8B0(); virtual void vfn_0x38_0046C8B0(); virtual void vfn_0x3c_0046C8B0(); virtual void vfn_0x40_0046C8B0(); virtual void vfn_0x44_0046C8B0();
    virtual void Fill(uint32_t color, int); // +0x48
};
struct cRZRect;
class cIGZFontManager_0046C8B0 : public cIGZUnknown
{
public:
    virtual void vfn_0x0c_0046C8B0(); virtual void vfn_0x10_0046C8B0();
    virtual cIGZFont *GetFont(uint32_t id); // +0x14
};
cIGZFontManager_0046C8B0 *RZGetFontManager_0046C8B0();        // 0x00913C72
class cIGZGraphicSystem : public cIGZUnknown
{
public:
    virtual bool CreateBuffer(cIGZBuffer *&buffer);             // +0x0c
};
class cIGZImageFactory_0046C8B0 : public cIGZUnknown
{
public:
    virtual void vfn_0x0c_0046C8B0();
    virtual bool CreateImage(const cIGZString &name, cIGZBuffer *&image, int);              // +0x10
};
class cIGZComponentSystem_0046C8B0 : public cIGZUnknown
{
public:
    virtual bool GetClassObject(uint32_t classId, uint32_t iid, void **object);             // +0x0c
};
cIGZComponentSystem_0046C8B0 *RZGetComponentSystem_0046C8B0();                    // 0x0090DDF1
class cIGZImageResource_0046C8B0 : public cIGZUnknown
{
public:
    virtual cIGZBuffer *GetImage();         // +0x0c
};
class cIGZGDriver;
void DeleteTexture_0046C8B0(cIGZGDriver *driver, uint32_t texture);      // 0x00604690
void SetupTexture_0046C8B0(cIGZBuffer *image, cIGZGDriver *driver, uint32_t *texture, int, int, int, int);                       // 0x006046D0
int GetNearestPowerOfTwo_0046C8B0(int size);                 // 0x006046B0

extern cIGZGraphicSystem *DAT_00b43c9c_0046C8B0;
extern cIGZGDriver *DAT_00b43ca4_0046C8B0;
extern cIGZPersistResourceManager *DAT_00b43ca8_0046C8B0;
extern SC4ViewUtilities_0046C8B0 *DAT_00b43dd8_0046C8B0;
extern float DAT_00a88170_0046C8B0[];                // height of the rectangle above the ground for each zoom

struct sIconVertex_0046C8B0
{
    float x, y, z, u, v;
};

struct TrackInfo_0046C8B0                     // 0x110 bytes
{
    TrackInfo_0046C8B0();                     // 0x0046C5A0

    bool HasFlag(uint32_t flag) const { return (flags & flag) != 0; }

    uint32_t id;
    uint32_t type;                          // +0x04, also the key
    cISC4Occupant_0046C8B0 *occupant;                // +0x08
    uint32_t texture;                       // +0x0c
    uint32_t imageId;                       // +0x10
    uint32_t iconId;                        // +0x14
    cRZString iconName;                     // +0x18
    uint32_t color;                         // +0x2c
    sIconVertex_0046C8B0 iconVertices[4];            // +0x30
    sIconVertex_0046C8B0 vertices[4];                // +0x80
    float width;                            // +0xd0
    float height;                           // +0xd4
    cRZRect screenRect;                     // +0xd8
    cS3DVector3_0046C8B0 position;                   // +0xe8
    uint32_t iconState;                     // +0xf4
    float alpha;                            // +0xf8
    uint32_t flags;                         // +0xfc
    cRZAutoRefCount<cISC4AnimatedModel_0046C8B0> model;                  // +0x100
    float field_0x104;
    float field_0x108;
    cS3DModelProcessor_0046C8B0 *processor;          // +0x10c
};
class cSC4DispatchVehicleView_0046C8B0
{
public:
    typedef std::multimap<uint8_t, TrackInfo_0046C8B0> VehicleMap_0046C8B0;
    void BuildCallNumberDisplay(TrackInfo_0046C8B0 &vehicle);             // 0x0046C8B0

    char pad_0x00[0x2c];
    uint32_t colors[7];                     // +0x2c
    VehicleMap_0046C8B0 vehicles;                    // +0x48
    std::set<int> hidden;                   // +0x54
    uint32_t maxCount[7];                   // +0x60
    uint32_t count[7];                      // +0x7c
};
#pragma code_seg(".text$0046C8B0")
void cSC4DispatchVehicleView_0046C8B0::BuildCallNumberDisplay(TrackInfo_0046C8B0 &vehicle)
{
    cRZRect iconRect_0046C8B0(0, 0, 1, 1);
    int textureSize = 32;
    float imageZ, iconZ;
    cIGZBuffer *image;
    cIGZGraphicSystem *graphics = DAT_00b43c9c_0046C8B0;
    SC4ViewUtilities_0046C8B0 *camera = DAT_00b43dd8_0046C8B0;
    if (vehicle.HasFlag(0x40))
        return;
    if (vehicle.texture != 0)
    {
        DeleteTexture_0046C8B0(DAT_00b43ca4_0046C8B0, vehicle.texture);
        vehicle.texture = 0;
    }
    if (vehicle.type != 3 && vehicle.type != 4)
    {
        if (vehicle.HasFlag(0x02))
        {
            cRZString text;
            cIGZFont *font = RZGetFontManager_0046C8B0()->GetFont(0x68963c4c);
            font->AddRef();
            int oldAntialiasing = font->GetAntialiasing();
            font->SetAntialiasing(3);
            text = RZStringSprintf_0046C8B0(text, "%d", vehicle.imageId);
            iconRect_0046C8B0.right = font->GetStringWidth(const_cast<char *>(text.c_str()), text.size());
            iconRect_0046C8B0.bottom = font->CharHeight(const_cast<char *>(text.c_str()), text.size());
            if (iconRect_0046C8B0.right > 32 || iconRect_0046C8B0.bottom > 32)
            {
                if (iconRect_0046C8B0.right > iconRect_0046C8B0.bottom)
                    textureSize = GetNearestPowerOfTwo_0046C8B0(iconRect_0046C8B0.right);
                else
                    textureSize = GetNearestPowerOfTwo_0046C8B0(iconRect_0046C8B0.bottom);
            }
            if (graphics != 0)
            {
                if (graphics->CreateBuffer(image))
                {
                    if (image->Init(textureSize, textureSize, cGZPixelFormat(9)))
                    {
                        if (image->Lock(0x8001))
                        {
                            image->Fill(0, 0);
                            image->Unlock(0x8001);
                        }
                        font->DrawTextLine(image, 0, 0, const_cast<char *>(text.c_str()), text.size(), 0xff000000, 0x8000000, 0, 0);
                        if (DAT_00b43ca4_0046C8B0 != 0)
                            SetupTexture_0046C8B0(image, DAT_00b43ca4_0046C8B0, &vehicle.texture, 1, 0, 0, 0);
                    }
                    image->Release();
                }
            }
            font->SetAntialiasing(oldAntialiasing);
            font->Release();
            vehicle.width = (float)iconRect_0046C8B0.right;
            vehicle.height = 14.0f;
            iconZ = 0.3f;
            imageZ = 0.0f;
        }
        else
        {
            vehicle.width = 0.0f;
            vehicle.height = 0.0f;
            imageZ = 0.0f;
            iconZ = 0.0f;
        }
    }
    else
    {
        cIGZImageResource_0046C8B0 *resource = 0;
        if (vehicle.iconId != 0)
        {
            if (!DAT_00b43ca8_0046C8B0->GetResource(cGZPersistResourceKey(0x856ddbac, 0x46a006b0, vehicle.iconId), 0x6f1568e, (void **)&resource, 0, 0))
                return;
            image = resource->GetImage();
        }
        else
        {
            cIGZImageFactory_0046C8B0 *factory;
            RZGetComponentSystem_0046C8B0()->GetClassObject(0xa2ffb5d3, 0x2ffbb60, (void **)&factory);
            if (factory == 0)
                return;
            factory->CreateImage(vehicle.iconName, image, 8);
            factory->Release();
            if (image == 0)
                return;
        }
        if (DAT_00b43ca4_0046C8B0 != 0)
            SetupTexture_0046C8B0(image, DAT_00b43ca4_0046C8B0, &vehicle.texture, 1, 0, 0, 0);
        iconRect_0046C8B0.right = image->Width();
        iconRect_0046C8B0.bottom = image->Height();
        image->Release();
        if (resource != 0)
            resource->Release();
        if (vehicle.type == 4)
        {
            vehicle.width = 35.0f;
            vehicle.height = 35.0f;
            textureSize = GetNearestPowerOfTwo_0046C8B0(iconRect_0046C8B0.right);
            iconRect_0046C8B0.right = (int)(iconRect_0046C8B0.right * 0.25f);
            // the product is written in both lines: the binary multiplies the converted width by the state in place
            // (fild, fld st(0), fimul: 0x0046CC83 to 0x0046CC89); with the product in a local cl loads the state first
            float frameWidth = (float)iconRect_0046C8B0.right;
            iconRect_0046C8B0.left = (int)(frameWidth * (uint8_t)vehicle.iconState);
            iconRect_0046C8B0.right += frameWidth * (uint8_t)vehicle.iconState;
            iconZ = 0.3f;
            imageZ = 0.0f;
        }
        else
        {
            vehicle.width = 32.0f;
            vehicle.height = 32.0f;
            textureSize = 64;
            imageZ = 0.3f;
            iconZ = 0.0f;
        }
    }

    int zoom, rotation;
    camera->GetZoomAndRotation(zoom, rotation);
    float bottom = camera->ViewportUnitsToWorldUnits(DAT_00a88170_0046C8B0[zoom]);
    bottom = bottom / (float)cos(camera->pitch);
    float imageWidth = camera->ViewportUnitsToWorldUnits(64.0f);
    float imageHeight = imageWidth / (float)cos(camera->pitch);
    float halfImageWidth = imageWidth * 0.5f;
    float halfImageHeight = imageHeight * 0.5f;
    float iconHeight = camera->ViewportUnitsToWorldUnits((float)iconRect_0046C8B0.Height());
    float halfIconWidth = camera->ViewportUnitsToWorldUnits((float)iconRect_0046C8B0.Width()) * 0.5f;
    float halfIconHeight = iconHeight / (float)cos(camera->pitch) * 0.5f;
    float texel = 1.0f / (float)textureSize;
    if (vehicle.HasFlag(0x02))
    {
        vehicle.iconVertices[0].x = -halfIconWidth;
        vehicle.iconVertices[0].y = halfIconHeight + halfImageHeight + bottom;
        vehicle.iconVertices[0].z = iconZ;
        vehicle.iconVertices[0].u = iconRect_0046C8B0.left * texel;
        vehicle.iconVertices[0].v = iconRect_0046C8B0.top * texel;
        vehicle.iconVertices[1].x = -halfIconWidth;
        vehicle.iconVertices[1].y = halfImageHeight + bottom - halfIconHeight;
        vehicle.iconVertices[1].z = iconZ;
        vehicle.iconVertices[1].u = iconRect_0046C8B0.left * texel;
        vehicle.iconVertices[1].v = iconRect_0046C8B0.bottom * texel;
        vehicle.iconVertices[2].x = halfIconWidth;
        vehicle.iconVertices[2].y = halfImageHeight + bottom - halfIconHeight;
        vehicle.iconVertices[2].z = iconZ;
        vehicle.iconVertices[2].u = iconRect_0046C8B0.right * texel;
        vehicle.iconVertices[2].v = iconRect_0046C8B0.bottom * texel;
        vehicle.iconVertices[3].x = halfIconWidth;
        vehicle.iconVertices[3].y = halfIconHeight + halfImageHeight + bottom;
        vehicle.iconVertices[3].z = iconZ;
        vehicle.iconVertices[3].u = iconRect_0046C8B0.right * texel;
        vehicle.iconVertices[3].v = iconRect_0046C8B0.top * texel;
    }
    vehicle.vertices[0].x = -halfImageWidth;
    vehicle.vertices[0].y = imageHeight + bottom;
    vehicle.vertices[0].z = imageZ;
    vehicle.vertices[0].u = 0.0f;
    vehicle.vertices[0].v = 0.0f;
    vehicle.vertices[1].x = -halfImageWidth;
    vehicle.vertices[1].y = bottom;
    vehicle.vertices[1].z = imageZ;
    vehicle.vertices[1].u = 0.0f;
    vehicle.vertices[1].v = 1.0f;
    vehicle.vertices[2].x = halfImageWidth;
    vehicle.vertices[2].y = bottom;
    vehicle.vertices[2].z = imageZ;
    vehicle.vertices[2].u = 1.0f;
    vehicle.vertices[2].v = 1.0f;
    vehicle.vertices[3].x = halfImageWidth;
    vehicle.vertices[3].y = imageHeight + bottom;
    vehicle.vertices[3].z = imageZ;
    vehicle.vertices[3].u = 1.0f;
    vehicle.vertices[3].v = 0.0f;

    cS3DTransform_0046C8B0 transform;
    transform.RotateY((float)atan2(-camera->direction.x, -camera->direction.z));
    for (int i = 0; i < 4; i++)
    {
        cS3DVector3_0046C8B0 corner(vehicle.vertices[i].x, vehicle.vertices[i].y, vehicle.vertices[i].z);
        transform.TransformPoint(corner);
        // codegen-only: read by index, as the turned position in matched 0x00581560; with corner.x, .y, .z the factors
        // of the z products of both corners change places (0x0046CFF4, 0x0046D07E)
        vehicle.vertices[i].x = corner[0];
        vehicle.vertices[i].y = corner[1];
        vehicle.vertices[i].z = corner[2];
        if (vehicle.HasFlag(0x02))
        {
            cS3DVector3_0046C8B0 iconCorner_0046C8B0(vehicle.iconVertices[i].x, vehicle.iconVertices[i].y, vehicle.iconVertices[i].z);
            transform.TransformPoint(iconCorner_0046C8B0);
            vehicle.iconVertices[i].x = iconCorner_0046C8B0[0];
            vehicle.iconVertices[i].y = iconCorner_0046C8B0[1];
            vehicle.iconVertices[i].z = iconCorner_0046C8B0[2];
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
