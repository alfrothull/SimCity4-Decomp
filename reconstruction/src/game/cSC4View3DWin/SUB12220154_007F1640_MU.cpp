#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZFile.h"
#include "cISC4App.h"

// cSC4View3DWin_007F1640::AddBackgroundImageToRenderer (007F1640)
struct cIGZImage_007F1640
{
    virtual void vfn_0x00_007F1640(); virtual void vfn_0x04_007F1640();
    virtual unsigned Release();
    virtual void vfn_0x0c_007F1640(); virtual void vfn_0x10_007F1640(); virtual void vfn_0x14_007F1640(); virtual void vfn_0x18_007F1640(); virtual void vfn_0x1c_007F1640();
    virtual void vfn_0x20_007F1640();
    virtual int GetWidth();                        // +0x24
    virtual int GetHeight();                       // +0x28
};
struct cIGZImageFactory_007F1640
{
    virtual void vfn_0x00_007F1640(); virtual void vfn_0x04_007F1640(); virtual void vfn_0x08_007F1640(); virtual void vfn_0x0c_007F1640();
    virtual bool CreateImage(const cIGZString &path, cIGZImage_007F1640 **image, int flags); // +0x10
};
struct cISC4Renderer_007F1640
{
    virtual void vfn_0x00_007F1640(); virtual void vfn_0x04_007F1640(); virtual void vfn_0x08_007F1640(); virtual void vfn_0x0c_007F1640(); virtual void vfn_0x10_007F1640();
    virtual void vfn_0x14_007F1640(); virtual void vfn_0x18_007F1640(); virtual void vfn_0x1c_007F1640(); virtual void vfn_0x20_007F1640(); virtual void vfn_0x24_007F1640();
    virtual void vfn_0x28_007F1640(); virtual void vfn_0x2c_007F1640(); virtual void vfn_0x30_007F1640(); virtual void vfn_0x34_007F1640(); virtual void vfn_0x38_007F1640();
    virtual void vfn_0x3c_007F1640(); virtual void vfn_0x40_007F1640(); virtual void vfn_0x44_007F1640(); virtual void vfn_0x48_007F1640(); virtual void vfn_0x4c_007F1640();
    virtual void vfn_0x50_007F1640(); virtual void vfn_0x54_007F1640(); virtual void vfn_0x58_007F1640(); virtual void vfn_0x5c_007F1640(); virtual void vfn_0x60_007F1640();
    virtual void vfn_0x64_007F1640(); virtual void vfn_0x68_007F1640(); virtual void vfn_0x6c_007F1640(); virtual void vfn_0x70_007F1640(); virtual void vfn_0x74_007F1640();
    virtual void vfn_0x78_007F1640(); virtual void vfn_0x7c_007F1640(); virtual void vfn_0x80_007F1640(); virtual void vfn_0x84_007F1640(); virtual void vfn_0x88_007F1640();
    virtual void vfn_0x8c_007F1640(); virtual void vfn_0x90_007F1640(); virtual void vfn_0x94_007F1640(); virtual void vfn_0x98_007F1640(); virtual void vfn_0x9c_007F1640();
    virtual void vfn_0xa0_007F1640(); virtual void vfn_0xa4_007F1640(); virtual void vfn_0xa8_007F1640(); virtual void vfn_0xac_007F1640(); virtual void vfn_0xb0_007F1640();
    virtual void vfn_0xb4_007F1640(); virtual void vfn_0xb8_007F1640(); virtual void vfn_0xbc_007F1640(); virtual void vfn_0xc0_007F1640(); virtual void vfn_0xc4_007F1640();
    virtual void vfn_0xc8_007F1640(); virtual void vfn_0xcc_007F1640(); virtual void vfn_0xd0_007F1640(); virtual void vfn_0xd4_007F1640();
    virtual void SetBackgroundImage(cIGZImage_007F1640 *image, bool followsZoom); // +0xD8
};
struct cS3DCameraControl_007F1640
{
    char pad_0x00[0x108];
    int zoom;                                      // +0x108
};
class cRZDirectory_007F1640 { public: static bool DoesAnyEntryExistThatMatchesPattern(const cRZString &pattern); }; // 0x91B312
extern cISC4App *gApp_007F1640;
class cSC4View3DWin_007F1640
{
public:
    bool AddBackgroundImageToRenderer();

    enum { kBackgroundUnknown, kBackground2D, kBackground3D };
    char pad_0x000[0xf0];
    cS3DCameraControl_007F1640 *cameraControl;              // +0xF0
    cISC4Renderer_007F1640 *renderer;                       // +0xF4
    char pad_0x0f8[0x150 - 0xf8];
    cIGZImageFactory_007F1640 *imageFactory;                // +0x150
    char pad_0x154[4];
    int backgroundKind;                            // +0x158
};
#pragma code_seg(".text$007F1640")
bool cSC4View3DWin_007F1640::AddBackgroundImageToRenderer()
{
    cRZString directory;
    cRZString path;
    cRZString pattern;
    cIGZImage_007F1640 *image = 0;
    const char extensions[][6] = {".bmp", ".jpg", ".png", ".gif", ".tga", ""};
    bool added = false;
    gApp_007F1640->GetPluginDirectory(directory);
    if (backgroundKind != kBackground3D)
    {
        pattern = directory + "Background2D.*";
        if (cRZDirectory_007F1640::DoesAnyEntryExistThatMatchesPattern(pattern))
        {
        // the original tests the pointer, not the text, so the loop only ends on a loaded image
        for (const char *extension = extensions[0]; extension && !image; extension += sizeof(extensions[0]))
        {
            path = directory;
            path += "Background2D";
            path += extension;
            if (cRZFile::FileExists(path) && imageFactory->CreateImage(path, &image, 8))
            {
                // the renderer needs a square image with a power of two size
                int width = image->GetWidth();
                if (width != image->GetHeight() || (width & (width - 1)) != 0)
                {
                    image->Release();
                    image = 0;
                }
            }
        }
        }
        if (image && backgroundKind == kBackgroundUnknown)
            backgroundKind = kBackground2D;
    }
    if (backgroundKind != kBackground2D)
    {
        int zoom = (int)(float)cameraControl->zoom;
        pattern = directory + "Background3D";
        pattern.push_back('0' + zoom);
        pattern += ".*";
        if (cRZDirectory_007F1640::DoesAnyEntryExistThatMatchesPattern(pattern))
        {
        for (const char *extension = extensions[0]; extension && !image; extension += sizeof(extensions[0]))
        {
            path = directory;
            path += "Background3D";
            path.push_back('0' + zoom);
            path += extension;
            if (cRZFile::FileExists(path) && imageFactory->CreateImage(path, &image, 8))
            {
                // the renderer needs a square image with a power of two size
                int width = image->GetWidth();
                if (width != image->GetHeight() || (width & (width - 1)) != 0)
                {
                    image->Release();
                    image = 0;
                }
            }
        }
        }
        if (image && backgroundKind == kBackgroundUnknown)
            backgroundKind = kBackground3D;
    }
    if (image)
    {
        renderer->SetBackgroundImage(image, backgroundKind == kBackground3D);
        image->Release();
        added = true;
    }
    return added;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
