// Software rasterizer: window procedure of the window-owning GDI driver
// (class layout as in SWWinDrv77.cpp; names inferred).
#include "cRZAutoRefCount.h"

typedef unsigned char u8_008E1A70;
typedef unsigned short u16_008E1A70;
typedef unsigned int u32_008E1A70;
typedef int i32_008E1A70;

struct sRect77_008E1A70 { i32_008E1A70 l, t, r, b; };
struct sPaint77_008E1A70 { void *hdc; int erase; sRect77_008E1A70 paint; int restore; int incUpdate; u8_008E1A70 reserved[32]; };
struct sMinMax77_008E1A70 { i32_008E1A70 reserved[2]; i32_008E1A70 maxSize[2]; i32_008E1A70 maxPos[2]; i32_008E1A70 minTrack[2]; i32_008E1A70 maxTrack[2]; };

extern "C"
{
	__declspec(dllimport) int __stdcall KillTimer_008E1A70(void *hwnd, u32_008E1A70 id);
	__declspec(dllimport) void *__stdcall GetDC_008E1A70(void *hwnd);
	__declspec(dllimport) int __stdcall ReleaseDC_008E1A70(void *hwnd, void *dc);
	__declspec(dllimport) int __stdcall GetDeviceCaps_008E1A70(void *dc, int index);
	__declspec(dllimport) void *__stdcall BeginPaint_008E1A70(void *hwnd, sPaint77_008E1A70 *ps);
	__declspec(dllimport) int __stdcall EndPaint_008E1A70(void *hwnd, const sPaint77_008E1A70 *ps);
	__declspec(dllimport) void *__stdcall GetMenu_008E1A70(void *hwnd);
	__declspec(dllimport) long __stdcall GetWindowLongA_008E1A70(void *hwnd, int index);
	__declspec(dllimport) int __stdcall AdjustWindowRect_008E1A70(sRect77_008E1A70 *rc, u32_008E1A70 style, int menu);
	__declspec(dllimport) int __stdcall IsIconic_008E1A70(void *hwnd);
	__declspec(dllimport) int __stdcall GetClientRect_008E1A70(void *hwnd, sRect77_008E1A70 *rc);
	__declspec(dllimport) void *__stdcall GetFocus_008E1A70();
	__declspec(dllimport) int __stdcall InvalidateRect_008E1A70(void *hwnd, const sRect77_008E1A70 *rc, int erase);
}

extern u8_008E1A70 gB623E8_008E1A70;   // 0x00B623E8
extern u8_008E1A70 gB623E9_008E1A70;   // 0x00B623E9 (windowed mode)

// The DIB back buffer interface (see f33_dib.cpp); only the slots used here.
class cBackBufIf77_008E1A70
{
public:
	virtual bool QueryInterface(u32_008E1A70 iid, void **ppv) = 0;
	virtual u32_008E1A70 AddRef() = 0;
	virtual u32_008E1A70 Release() = 0;
	virtual bool Init() = 0;
	virtual void Shutdown() = 0;
	virtual void Reset() = 0;
	virtual bool v6_008E1A70() = 0;
	virtual int v7_008E1A70() = 0;
	virtual void v8_008E1A70(int, void *) = 0;
	virtual int v9() = 0;
	virtual int Open(void *hwnd, int w, int h, int bpp, u8_008E1A70 fullscreen) = 0;
	virtual void Close() = 0;
	virtual bool IsOpen() = 0;
	virtual bool v13_008E1A70() = 0;
	virtual int v14_008E1A70() = 0;
	virtual bool Lock(void *out) = 0;
	virtual void v16_008E1A70() = 0;
	virtual int v17_008E1A70() = 0;
	virtual void v18_008E1A70(int a) = 0;
	virtual bool Realize(bool a) = 0;
};

// the DirectDraw back buffer (BackBufferDib.cpp), 0x78 bytes
class cDDraw_008E1A70
{
public:
	cDDraw_008E1A70();   // 0x008F4110
	char pad_0x00[0x78];
};

// reference holder_008E1A70: the constructor AddRefs (0x004F20C0), assignment swaps references (0x0054DB10)

typedef long (__stdcall *tWndProc77)(void *hwnd, u32_008E1A70 msg, u32_008E1A70 wParam, long lParam);

class cWinDrv77_008E1A70
{
public:
	char pad_0x000[0x384];
	cRZAutoRefCount<cBackBufIf77_008E1A70> device;   // +0x384
	u8_008E1A70 keepDevice, deviceOpen;
	u8_008E1A70 pad2[2];
	void *hwnd;             // +0x38c
	u8_008E1A70 pad3[0x398 - 0x390];
	u8_008E1A70 flag398;
	u8_008E1A70 pad3b[0x39c - 0x399];
	tWndProc77 windowProc;    // +0x39c
	u8_008E1A70 pad3c[0x3b4 - 0x3a0];
	u32_008E1A70 width, height, bitsPerPixel;   // +0x3b4
	u8_008E1A70 pad4[0x3d0 - 0x3c0];
	u8_008E1A70 fullscreen;          // +0x3d0
	bool Reopen_008E1A70();          // 0x008E12E0
	void Present(i32_008E1A70 x, i32_008E1A70 y, i32_008E1A70 w, i32_008E1A70 h, bool useList);   // 0x008E18E0
	void ResetSurfaces_008E1A70();   // 0x008DC300
	void ReleaseSurfaces_008E1A70(); // 0x008DCD80
	long WndProc(void *wnd, u32_008E1A70 msg, u32_008E1A70 wParam, long lParam);
};

#pragma code_seg(".text$008E1A70")
long cWinDrv77_008E1A70::WndProc(void *wnd, u32_008E1A70 msg, u32_008E1A70 wParam, long lParam)
{
	switch (msg)
	{
	case 0x02:   // WM_DESTROY
		KillTimer_008E1A70(wnd, 0x39a6);
		break;
	case 0x05:   // WM_SIZE
		if (wParam != 1 && gB623E9_008E1A70 && !fullscreen)
		{
			u32_008E1A70 newWidth = ((u16_008E1A70)lParam + 3) & ~3u;
			u32_008E1A70 newHeight = (u32_008E1A70)lParam >> 16;
			if (width != newWidth || height != newHeight)
			{
				height = newHeight;
				width = newWidth;
				Reopen_008E1A70();
			}
		}
		break;
	case 0x1c:   // WM_ACTIVATEAPP
		if (wParam && !gB623E8_008E1A70 && device->IsOpen() && !device->v9())
		{
			void *dc = GetDC_008E1A70(wnd);
			if (fullscreen || GetDeviceCaps_008E1A70(dc, 0x18) < 0)
			{
				cRZAutoRefCount<cBackBufIf77_008E1A70> holder_008E1A70((cBackBufIf77_008E1A70 *)new cDDraw_008E1A70);
				if (fullscreen)
					device->Close();
				if (!keepDevice)
					holder_008E1A70->Reset();
				if (holder_008E1A70->Init() && holder_008E1A70->Open(wnd, width, height, bitsPerPixel, fullscreen) == 0)
				{
					device->Shutdown();
					device = holder_008E1A70;
					ResetSurfaces_008E1A70();
					ReleaseSurfaces_008E1A70();
				}
				else if (fullscreen)
					device->Open(wnd, width, height, bitsPerPixel, fullscreen);
			}
			ReleaseDC_008E1A70(wnd, dc);
		}
		break;
	case 0x14:   // WM_ERASEBKGND
		return 1;
	case 0x0f:   // WM_PAINT
	{
		sPaint77_008E1A70 ps;
		BeginPaint_008E1A70(wnd, &ps);
		Present(ps.paint.l, ps.paint.t, ps.paint.r - ps.paint.l, ps.paint.b - ps.paint.t, false);
		EndPaint_008E1A70(wnd, &ps);
		if (flag398)
			return 0;
	}
	case 0x06:   // WM_ACTIVATE
		if ((u16_008E1A70)wParam == 0)
			break;
		flag398 = 0;
		InvalidateRect_008E1A70(wnd, 0, 0);
		break;
	case 0x24:   // WM_GETMINMAXINFO
		if (gB623E9_008E1A70)
			break;
		{
			sRect77_008E1A70 rc;
			rc.l = 0;
			rc.t = 0;
			rc.r = width;
			rc.b = height;
			AdjustWindowRect_008E1A70(&rc, GetWindowLongA_008E1A70(wnd, -16), GetMenu_008E1A70(wnd) != 0);
			sMinMax77_008E1A70 *info = (sMinMax77_008E1A70 *)lParam;
			i32_008E1A70 frameWidth = rc.r - rc.l;
			i32_008E1A70 frameHeight = rc.b - rc.t;
			info->maxSize[0] = frameWidth;
			info->minTrack[0] = frameWidth;
			info->maxTrack[0] = frameWidth;
			info->maxSize[1] = frameHeight;
			info->minTrack[1] = frameHeight;
			info->maxTrack[1] = frameHeight;
		}
		return 0;
	case 0x100:  // WM_KEYDOWN
		// The binary keeps this case (sub eax, 0x100; je at 0x008E1D75) and jumps straight to the call below. A case with
		// nothing but a break leaves no compare (181 rows differ). What stood here is not known: an if without a body or
		// an unused local gives the same bytes as this goto (used the same way in the merged 0x007A65D0, case 0).
		goto callPrevious;
	case 0x113:  // WM_TIMER
		if (wParam == 0x39a6)
		{
			if (GetFocus_008E1A70() == wnd && Reopen_008E1A70())
				KillTimer_008E1A70(hwnd, 0x39a6);
			return 0;
		}
		break;
	case 0x232:  // WM_EXITSIZEMOVE
		if (!IsIconic_008E1A70(wnd) && !fullscreen && gB623E9_008E1A70)
		{
			sRect77_008E1A70 rc;
			GetClientRect_008E1A70(wnd, &rc);
			width = (rc.r + 3) & ~3;
			height = rc.b;
			Reopen_008E1A70();
		}
		break;
	case 0x311:  // WM_PALETTECHANGED
		if (wParam == (u32_008E1A70)wnd)
			break;
	case 0x30f:  // WM_QUERYNEWPALETTE
		if (device->Realize(false))
			InvalidateRect_008E1A70(wnd, 0, 0);
		break;
	}
callPrevious:
	// read into a register before the four pushes (0x008E1E51) and called through it (0x008E1E5B)
	tWndProc77 proc_008E1A70 = windowProc;
	return proc_008E1A70(wnd, msg, wParam, lParam);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
