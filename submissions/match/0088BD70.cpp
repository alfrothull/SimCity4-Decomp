// The Direct3D 7 graphics driver (the Mac build's nSGLDX7::cGDriver; the PC
// namespace name and the member names are inferred). The same cIGZGDriver
// interface as the OpenGL driver; the object has the three extension
// interfaces at +0, +4 and +8, the driver interface at +0xC and the
// reference count at +0x10. Members are listed relative to the driver
// interface (cIGZGDriver is a non-primary base, so its methods take that
// pointer). The Direct3D device is called through a declared vtable.
#include "GLDriver.h"
#include "cRZAutoRefCount.h"
#include <math.h>

namespace nSGLDX7
{
using nSGLGL::cIGZGDriver;
using nSGLGL::cIGZGSnapshotExtension;
using nSGLGL::cIGZGLightingExtension;
using nSGLGL::sGDMode;
using nSGLGL::cGDCombiner;
using nSGLGL::eGDTextureStageCombineScaleParamType;
using nSGLGL::eGDTextureStageCombineScaleParam;
using nSGLGL::eGDTextureStageCombineOperandType;
using nSGLGL::eGDBlend;
using nSGLGL::eGDTextureStageCombineSourceParamType;
using nSGLGL::eGDTextureStageCombineSourceParam;
using nSGLGL::eGDTextureStageCombineParamType;
using nSGLGL::eGDTextureStageCombineModeParam;

struct D3DVIEWPORT7 { uint32_t x, y, width, height; float minZ, maxZ; };

// IDirect3DDevice7 (slots as in the DirectX 7 SDK; stdcall with explicit this)
class IDirect3DDevice7
{
public:
	virtual long __stdcall QueryInterface(void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
	virtual long __stdcall GetCaps(void *) = 0;
	virtual long __stdcall EnumTextureFormats(void *, void *) = 0;
	virtual long __stdcall BeginScene() = 0;
	virtual long __stdcall EndScene() = 0;
	virtual long __stdcall GetDirect3D(void **) = 0;
	virtual long __stdcall SetRenderTarget(void *, uint32_t) = 0;
	virtual long __stdcall GetRenderTarget(void **) = 0;
	virtual long __stdcall Clear(uint32_t count, void *rects, uint32_t flags, uint32_t color, float z, uint32_t stencil) = 0;
	virtual long __stdcall SetTransform(uint32_t type, const float *m) = 0;
	virtual long __stdcall GetTransform(uint32_t type, float *m) = 0;
	virtual long __stdcall SetViewport(const D3DVIEWPORT7 *vp) = 0;
	virtual long __stdcall MultiplyTransform(uint32_t type, const float *m) = 0;
	virtual long __stdcall GetViewport(D3DVIEWPORT7 *vp) = 0;
	virtual long __stdcall SetMaterial(const float *material) = 0;
	virtual long __stdcall GetMaterial(float *material) = 0;
	virtual long __stdcall SetLight(uint32_t index, const void *light) = 0;
	virtual long __stdcall GetLight(uint32_t index, void *light) = 0;
	virtual long __stdcall SetRenderState(uint32_t state, uint32_t value) = 0;
	virtual long __stdcall GetRenderState(uint32_t state, uint32_t *value) = 0;
	virtual long __stdcall BeginStateBlock() = 0;
	virtual long __stdcall EndStateBlock(uint32_t *) = 0;
	virtual long __stdcall PreLoad(void *) = 0;
	virtual long __stdcall DrawPrimitive(uint32_t type, uint32_t fvf, void *v, uint32_t count, uint32_t flags) = 0;
	virtual long __stdcall DrawIndexedPrimitive(uint32_t type, uint32_t fvf, void *v, uint32_t count, uint16_t *idx, uint32_t idxCount, uint32_t flags) = 0;
	virtual long __stdcall SetClipStatus(void *) = 0;
	virtual long __stdcall GetClipStatus(void *) = 0;
	virtual long __stdcall DrawPrimitiveStrided(uint32_t, uint32_t, void *, uint32_t, uint32_t) = 0;
	virtual long __stdcall DrawIndexedPrimitiveStrided(uint32_t, uint32_t, void *, uint32_t, uint16_t *, uint32_t, uint32_t) = 0;
	virtual long __stdcall DrawPrimitiveVB(uint32_t, void *, uint32_t, uint32_t, uint32_t) = 0;
	virtual long __stdcall DrawIndexedPrimitiveVB(uint32_t, void *, uint32_t, uint32_t, uint16_t *, uint32_t, uint32_t) = 0;
	virtual long __stdcall ComputeSphereVisibility(void *, float *, uint32_t, uint32_t, uint32_t *) = 0;
	virtual long __stdcall GetTexture(uint32_t stage, void **tex) = 0;
	virtual long __stdcall SetTexture(uint32_t stage, void *tex) = 0;
	virtual long __stdcall GetTextureStageState(uint32_t stage, uint32_t type, uint32_t *value) = 0;
	virtual long __stdcall SetTextureStageState(uint32_t stage, uint32_t type, uint32_t value) = 0;
	virtual long __stdcall ValidateDevice(uint32_t *) = 0;
	virtual long __stdcall ApplyStateBlock(uint32_t) = 0;
	virtual long __stdcall CaptureStateBlock(uint32_t) = 0;
	virtual long __stdcall DeleteStateBlock(uint32_t) = 0;
	virtual long __stdcall CreateStateBlock(uint32_t, uint32_t *) = 0;
	virtual long __stdcall Load(void *, void *, void *, void *, uint32_t) = 0;
	virtual long __stdcall LightEnable(uint32_t index, int enable) = 0;
};

// IDirectDraw7 (only as far as used here)
class IDirectDraw7
{
public:
	virtual long __stdcall QueryInterface(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
	virtual long __stdcall Compact() = 0;
	virtual long __stdcall CreateClipper(uint32_t, void **, void *) = 0;
	virtual long __stdcall CreatePalette(uint32_t, void *, void **, void *) = 0;
	virtual long __stdcall CreateSurface(void *, void **, void *) = 0;
	virtual long __stdcall DuplicateSurface(void *, void **) = 0;
	virtual long __stdcall EnumDisplayModes(uint32_t flags, void *desc, void *context, long (__stdcall *callback)(void *, void *)) = 0;
	virtual long __stdcall EnumSurfaces(uint32_t, void *, void *, void *) = 0;
	virtual long __stdcall FlipToGDISurface() = 0;
	virtual long __stdcall GetCaps(void *, void *) = 0;
	virtual long __stdcall GetDisplayMode(void *) = 0;
	virtual long __stdcall GetFourCCCodes(uint32_t *, uint32_t *) = 0;
	virtual long __stdcall GetGDISurface(void **) = 0;
	virtual long __stdcall GetMonitorFrequency(uint32_t *) = 0;
	virtual long __stdcall GetScanLine(uint32_t *) = 0;
	virtual long __stdcall GetVerticalBlankStatus(int *) = 0;
	virtual long __stdcall Initialize(void *) = 0;
	virtual long __stdcall RestoreDisplayMode() = 0;
	virtual long __stdcall SetCooperativeLevel(void *, uint32_t) = 0;
	virtual long __stdcall SetDisplayMode(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) = 0;
	virtual long __stdcall WaitForVerticalBlank(uint32_t, void *) = 0;
	virtual long __stdcall GetAvailableVidMem(void *, uint32_t *, uint32_t *) = 0;
	virtual long __stdcall GetSurfaceFromDC(void *, void **) = 0;
	virtual long __stdcall RestoreAllSurfaces() = 0;
};
typedef long (__stdcall *PFNDIRECTDRAWCREATEEX)(void *guid, void **dd, const void *iid, void *outer);
extern const char kIIDDirectDraw7[16];   // 0x00AED0C0

struct sRect4i { int32_t left, top, right, bottom; };
struct sDDPixelFormat { uint32_t data[8]; };
struct sDDSurfaceDesc2
{
	uint32_t size, flags, height, width;   // +0x00
	uint32_t data10[14];                   // +0x10
	sDDPixelFormat pixelFormat;            // +0x48
	uint32_t caps, caps2, caps3, caps4;    // +0x68
	uint32_t textureStage;                 // +0x78
};
// IDirectDrawSurface7 (slots as in the DirectX 7 SDK)
class IDDSurface7
{
public:
	virtual long __stdcall QueryInterface(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
	virtual long __stdcall AddAttachedSurface(void *) = 0;
	virtual long __stdcall AddOverlayDirtyRect(void *) = 0;
	virtual long __stdcall Blt(const sRect4i *dest, IDDSurface7 *src, const sRect4i *srcRect, uint32_t flags, void *fx) = 0;   // 5
	virtual long __stdcall BltBatch(void *, uint32_t, uint32_t) = 0;
	virtual long __stdcall BltFast(uint32_t, uint32_t, void *, void *, uint32_t) = 0;
	virtual long __stdcall DeleteAttachedSurface(uint32_t, void *) = 0;
	virtual long __stdcall EnumAttachedSurfaces(void *, void *) = 0;
	virtual long __stdcall EnumOverlayZOrders(uint32_t, void *, void *) = 0;
	virtual long __stdcall Flip(void *, uint32_t) = 0;
	virtual long __stdcall GetAttachedSurface(void *, void **) = 0;
	virtual long __stdcall GetBltStatus(uint32_t) = 0;
	virtual long __stdcall GetCaps(void *) = 0;
	virtual long __stdcall GetClipper(void **) = 0;
	virtual long __stdcall GetColorKey(uint32_t, void *) = 0;
	virtual long __stdcall GetDC(void **) = 0;
	virtual long __stdcall GetFlipStatus(uint32_t) = 0;
	virtual long __stdcall GetOverlayPosition(long *, long *) = 0;
	virtual long __stdcall GetPalette(void **) = 0;
	virtual long __stdcall GetPixelFormat(sDDPixelFormat *) = 0;   // 21
	virtual long __stdcall GetSurfaceDesc(sDDSurfaceDesc2 *) = 0;  // 22
	virtual long __stdcall Initialize(void *, void *) = 0;
	virtual long __stdcall IsLost() = 0;                          // 24
	virtual long __stdcall Lock(void *, void *, uint32_t, void *) = 0;
	virtual long __stdcall ReleaseDC(void *) = 0;
	virtual long __stdcall Restore() = 0;                         // 27
	virtual long __stdcall SetClipper(void *) = 0;
};
// IDirect3D7 (only as far as used here)
class IDirect3D7
{
public:
	virtual long __stdcall QueryInterface(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
	virtual long __stdcall EnumDevices(void *, void *) = 0;
	virtual long __stdcall CreateDevice(const void *, void *, void **) = 0;
	virtual long __stdcall CreateVertexBuffer(void *, void **, uint32_t) = 0;
	virtual long __stdcall EnumZBufferFormats(const void *, void *, void *) = 0;
	virtual long __stdcall EvictManagedTextures() = 0;
};

void RZMemSet(void *dest, uint8_t value, uint32_t size);   // 0x0090FFB1

inline uint32_t MapHR(long hr) { if (hr == (long)0x887601C2 || hr == 0) return 0; return 1; }
#define CHECK(expr) do { long hr_ = (expr); if (hr_) lastError = MapHR(hr_); } while (0)

struct sRect4 { int32_t l, t, r, b; void Set(int32_t l_, int32_t t_, int32_t r_, int32_t b_) { l = l_; t = t_; r = r_; b = b_; } };

inline void SetRect4(sRect4 *p, int32_t l, int32_t t, int32_t r, int32_t b) { p->l = l; p->t = t; p->r = r; p->b = b; }

// The DirectDraw/Direct3D setup object of the Direct3D 7 driver (class and member
// names inferred; object size 0x48, vtable 0x00AC5060): it loads ddraw.dll, makes
// the DirectDraw object, the Direct3D object, the front/back/depth surfaces and
// the device. Interface at +0, cRZRefCount at +4.
extern const uint32_t kGuidTnLDevice[4];   // 0x00AED080
extern const uint32_t kGuidHalDevice[4];   // 0x00AED090

struct sGuid { uint32_t d[4]; };
extern const sGuid kGuidRgbDevice;   // 0x00AED070
struct sD3DDeviceDesc
{
	uint32_t caps;           // +0x00
	char pad_0xad04[0x70];
	uint32_t unknown74;      // +0x74
	char pad_0xad78[0x4C];
	sGuid guid;              // +0xC4
	char pad_0xadd4[0x18];
};

class IDDClipper
{
public:
	virtual long __stdcall QueryInterface(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
	virtual long __stdcall GetClipList(void *, void *, uint32_t *) = 0;
	virtual long __stdcall GetHWnd(void **) = 0;
	virtual long __stdcall Initialize(void *, uint32_t) = 0;
	virtual long __stdcall IsClipListChanged(int *) = 0;
	virtual long __stdcall SetClipList(void *, uint32_t) = 0;
	virtual long __stdcall SetHWnd(uint32_t, HWND) = 0;
};

class cIDXContext : public cIGZUnknown
{
public:
	virtual IDirectDraw7 *GetDirectDraw() = 0;
	virtual IDirect3D7 *GetDirect3D() = 0;
	virtual IDirect3DDevice7 *GetDevice() = 0;
	virtual IDDSurface7 *GetFrontSurface() = 0;
	virtual IDDSurface7 *GetDepthSurface() = 0;
	virtual long CreateSurfaces() = 0;
	virtual void ReleaseSurfaces() = 0;
	virtual long Present(long flags) = 0;
	virtual long RestoreAll() = 0;
};

class cDXContext : public cIDXContext, public cRZRefCount
{
public:
	cDXContext();
	virtual ~cDXContext();
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual IDirectDraw7 *GetDirectDraw();
	virtual IDirect3D7 *GetDirect3D();
	virtual IDirect3DDevice7 *GetDevice();
	virtual IDDSurface7 *GetFrontSurface();
	virtual IDDSurface7 *GetDepthSurface();
	virtual long CreateSurfaces();
	virtual void ReleaseSurfaces();
	virtual long Present(long flags);
	virtual long RestoreAll();
	long Init();                                  // 0x0088BEC0
	long Setup(int32_t deviceChoice, bool fullscreen, bool unknown, HWND hwnd, int32_t a5, int32_t a6, int32_t w, int32_t h);   // 0x0088BF50
private:
	IDirectDraw7 *dd;        // +0x0C
	IDirect3D7 *d3d;         // +0x10
	IDirect3DDevice7 *device;   // +0x14
	IDDSurface7 *front;      // +0x18
	IDDSurface7 *back;       // +0x1C
	IDDSurface7 *depth;      // +0x20
	HMODULE ddrawModule;     // +0x24
	HWND window;             // +0x28
	bool unknown2C, unknown2D, unknown2E, unknown2F, unknown30;
	int32_t deviceChoice;    // +0x34
	int32_t unknown38, unknown3C, width, height;   // +0x38..+0x44
};





#pragma code_seg(".text$0088BD70")
bool cDXContext::QueryInterface(uint32_t iid, void **out)
{
	switch (iid)
	{
	case 0x49D3D984:
		*out = this;
		break;
	case 1:
		*out = this;
		break;
	default:
		return false;
	}
	AddRef();
	return true;
}












}  // namespace nSGLDX7
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
