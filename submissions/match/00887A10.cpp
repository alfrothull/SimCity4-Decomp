// nSGLDX7::cGDriver::CreateDevice, the Direct3D 7 driver (names of members and
// helpers are inferred). Takes the DirectX objects from the D3DX context and
// sets up the 2D projection for the whole viewport.
#include "GLDriver.h"
#include "cRZAutoRefCount.h"
#include <windows.h>

#define SC4_ASSERT(name, c) typedef char sc4_assert_##name[(c) ? 1 : -1]

struct IUnknownStd
{
	virtual long __stdcall QueryInterface(const void *iid, void **out) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
};

namespace nSGLDX7
{
using nSGLGL::cIGZGDriver;
using nSGLGL::cIGZGBufferRegionExtension;
using nSGLGL::cIGZGSnapshotExtension;
using nSGLGL::cIGZGLightingExtension;

struct D3DVIEWPORT7 { uint32_t x, y, width, height; float minZ, maxZ; };
struct D3DMATRIX { float m[4][4]; };
extern const D3DMATRIX kIdentityMatrix;   // 0x00AC4B08

class IDirectDraw7 : public IUnknownStd {};
class IDirect3D7 : public IUnknownStd {};
class IDirectDrawSurface7 : public IUnknownStd {};
// IDirect3DDevice7 (slots as in the DirectX 7 SDK, as far as used here)
class IDirect3DDevice7 : public IUnknownStd
{
public:
	virtual long __stdcall GetCaps(void *) = 0;
	virtual long __stdcall EnumTextureFormats(void *, void *) = 0;
	virtual long __stdcall BeginScene() = 0;
	virtual long __stdcall EndScene() = 0;
	virtual long __stdcall GetDirect3D(void **) = 0;
	virtual long __stdcall SetRenderTarget(void *, uint32_t) = 0;
	virtual long __stdcall GetRenderTarget(void **surface) = 0;
	virtual long __stdcall Clear(uint32_t count, void *rects, uint32_t flags, uint32_t color, float z, uint32_t stencil) = 0;
	virtual long __stdcall SetTransform(uint32_t type, const D3DMATRIX *matrix) = 0;
	virtual long __stdcall GetTransform(uint32_t type, D3DMATRIX *matrix) = 0;
	virtual long __stdcall SetViewport(const D3DVIEWPORT7 *viewport) = 0;
	virtual long __stdcall MultiplyTransform(uint32_t type, const D3DMATRIX *matrix) = 0;
	virtual long __stdcall GetViewport(D3DVIEWPORT7 *viewport) = 0;
};

// the D3DX context that owns the DirectX objects (thiscall; slots 3..7 return them)
class cDXContext
{
public:
	virtual long QueryInterface(uint32_t iid, void **out) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual IDirectDraw7 *GetDD() = 0;
	virtual IDirect3D7 *GetD3D() = 0;
	virtual IDirect3DDevice7 *GetD3DDevice() = 0;
	virtual IDirectDrawSurface7 *GetPrimary() = 0;
	virtual IDirectDrawSurface7 *GetZBuffer() = 0;
};

// COM reference; the typed pointers share one out-of-line assignment
class cComPtr
{
public:
	cComPtr &Assign(IUnknownStd *other);   // 0x00886EF0
	IUnknownStd *ptr;
};
template <class T> class cComRef : public cComPtr
{
public:
	T *operator->() const { return static_cast<T *>(ptr); }
	operator T *() const { return static_cast<T *>(ptr); }
	// for functions that return an interface: releases the current object first
	void **AsPPVoid()
	{
		if (ptr)
		{
			IUnknownStd *old = ptr;
			ptr = 0;
			old->Release();
		}
		return (void **)&ptr;
	}
};

// Member offsets are relative to the cIGZGDriver base (object +0x0C).
class cGDriver : public cIGZGBufferRegionExtension, public cIGZGSnapshotExtension,
	public cIGZGLightingExtension, public cIGZGDriver, public cRZRefCount
{
public:
	bool CreateDevice();    // 0x00887A10
	long CreateContext();   // 0x008876C0
private:
	uint8_t pad_0x0C[0x08];
	uint32_t deviceCaps;                      // +0x14 (D3DDEVICEDESC7::dwDevCaps)
	uint8_t pad_0x18[0xF8];
	uint32_t lastError;                       // +0x110
	uint8_t pad_0x114[0x7C];
	RECT viewportRect;                        // +0x190
	uint8_t pad_0x1A0[0x70];
	cComRef<IDirectDraw7> directDraw;         // +0x210
	cComRef<IDirect3D7> direct3D;             // +0x214
	cComRef<IDirect3DDevice7> device;         // +0x218
	cComRef<IDirectDrawSurface7> primary;     // +0x21C
	cComRef<IDirectDrawSurface7> renderTarget;   // +0x220
	cComRef<IDirectDrawSurface7> depthBuffer;    // +0x224
	cComRef<IDirectDrawSurface7> surface228;     // +0x228
	D3DVIEWPORT7 viewport;                    // +0x22C
	uint8_t pad_0x244[0x08];
	cDXContext *context;                      // +0x24C
};
SC4_ASSERT(cGDriver, sizeof(cGDriver) == 0x25C);

// 0x887601C2 is DDERR_SURFACELOST, which is not an error for the caller
inline uint32_t MapHR(long hr) { return (hr == (long)0x887601C2 || hr == 0) ? 0 : 1; }

#pragma code_seg(".text$00887A10")
bool cGDriver::CreateDevice()
{
	long hr = CreateContext();
	if (hr)
	{
		MessageBoxA(NULL, "Could not initialize graphics card.", "Hardware Driver Error", MB_OK);
		lastError = MapHR(hr);
		return false;
	}
	if (!(deviceCaps & 0x80000))   // D3DDEVCAPS_HWRASTERIZATION
	{
		MessageBoxA(NULL, "Driver does not support DirectX.\nThis may mean you have a Microsoft driver installed instead of the vendor driver.Try reinstalling your graphics driver.\n",
			"Hardware Driver Error", MB_OK);
		return false;
	}
	if (context)
	{
		directDraw.Assign(context->GetDD());
		direct3D.Assign(context->GetD3D());
		device.Assign(context->GetD3DDevice());
		primary.Assign(context->GetPrimary());
		depthBuffer.Assign(context->GetZBuffer());
		device->GetViewport(&viewport);
		device->GetRenderTarget(renderTarget.AsPPVoid());
		viewportRect.left = viewport.x;
		viewportRect.top = viewport.y;
		viewportRect.right = viewport.x + viewport.width;
		viewportRect.bottom = viewport.y + viewport.height;
		float width = (float)viewport.width;
		float height = (float)viewport.height;
		D3DMATRIX view = kIdentityMatrix;
		D3DMATRIX projection = kIdentityMatrix;
		device->SetTransform(2, &view);   // D3DTRANSFORMSTATE_VIEW
		MatrixMode(0);
		LoadMatrix(&kIdentityMatrix.m[0][0]);
		projection.m[0][0] = 2.0f / width;
		projection.m[1][1] = -2.0f / height;
		projection.m[3][0] = -1.0f;
		projection.m[3][1] = 1.0f;
		projection.m[2][2] = -1.0f;
		projection.m[3][3] = 1.0f;
		MatrixMode(1);
		LoadMatrix(&projection.m[0][0]);
		MatrixMode(0);
		Clear(0x7000);
		return true;
	}
	MessageBoxA(NULL, "Internal Error.", "Hardware Driver Error", MB_OK);
	return false;
}
}  // namespace nSGLDX7
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
