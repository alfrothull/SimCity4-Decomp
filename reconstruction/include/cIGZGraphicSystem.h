#ifndef SC4_CIGZGRAPHICSYSTEM_H
#define SC4_CIGZGRAPHICSYSTEM_H
// cIGZGraphicSystem (IID 0x0073283C): screen, screen buffer and colour conversion. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll).
// Declared up to slot 36; the interface goes on to slot 68. An overload group is written in reverse, see cIGZBuffer.h.
#include "gzcom.h"
#include "cIGZBuffer.h"
#include "cRZRect.h"

class cIGZCanvas;
class cIGZString;
struct cGZDisplayMetrics;

class cIGZGraphicSystem : public cIGZUnknown
{
public:
	virtual bool CreateBuffer(uint32_t iid, void **outPtr) = 0;   // slot 4
	virtual bool CreateBuffer(cIGZBuffer **buffer) = 0;   // slot 3
	virtual bool IsForceSystemRAMSurfaces() = 0;
	virtual void SetForceSystemRAMSurfaces(bool force) = 0;
	virtual cIGZBuffer *ScreenBuffer() = 0;
	virtual cIGZBuffer *ActiveDrawBuffer() = 0;   // slot 8
	virtual cGZBufferColorType GetScreenColorType() = 0;   // slot 9, by value: 0x0098ED70; gzcom-dll has a number
	virtual void GetScreenMetrics(cGZDisplayMetrics &metrics) = 0;
	virtual void GetGameMetrics(cGZDisplayMetrics &metrics) = 0;
	virtual bool IsFullScreenMode() = 0;
	virtual bool IsScreenPaletted() = 0;
	virtual bool GetCanvas(uint32_t iid, void **outPtr) = 0;   // slot 15
	virtual cIGZCanvas *GetCanvas() const = 0;   // slot 14
	virtual cRZRect CanvasRect() = 0;   // 0x0098AC70 returns the hidden pointer; gzcom-dll has bool and a reference
	virtual bool Draw() = 0;
	virtual uint32_t PauseDraw() = 0;
	virtual uint32_t UnpauseDraw() = 0;
	virtual bool IsDrawPaused() const = 0;   // slot 20
	virtual uint32_t MessageBoxA(const cIGZString &, const cIGZString &) = 0;
	virtual uint32_t VideoMemoryFree(uint32_t videoMemoryType) = 0;
	virtual uint32_t VideoMemoryTotal(uint32_t videoMemoryType) = 0;
	virtual uint32_t VideoMemory(uint32_t videoMemoryType, bool freeMemory) = 0;
	virtual void TraceDriverInformation() = 0;   // slot 25
	virtual bool GetVideoDriverVersionInformation(uint32_t &, uint32_t &) = 0;
	virtual uint32_t GetVideoDriverInfoCount() = 0;
	virtual bool GetVideoDriverInfo(cIGZString &, cIGZString &, uint32_t) = 0;
	virtual bool GetVideoDriverInfoCurrent(cIGZString &, cIGZString &) = 0;
	virtual int32_t ShowCursor(bool show) = 0;   // slot 30
	virtual void SetCursorBuffer(cIGZBuffer *buffer, int32_t x, int32_t y) = 0;   // 0x0098DFE0 sets no result; gzcom-dll has bool
	virtual bool DoesSystemHaveCursorSupport() = 0;
	virtual bool GetCursorPosition(int32_t &x, int32_t &y) = 0;
	virtual bool ConvertRGBValueToNative(uint32_t &color, uint8_t red, uint8_t green, uint8_t blue) = 0;   // slot 35
	virtual uint32_t ConvertRGBValueToNative(uint8_t red, uint8_t green, uint8_t blue) = 0;   // slot 34; gzcom-dll says bool, but 0x0099BF7A returns it as a colour
	virtual bool ConvertNativeValueToRGB(uint32_t color, uint8_t &red, uint8_t &green, uint8_t &blue) = 0;   // slot 36
};

cIGZGraphicSystem *RZGetGraphicSystem();   // 0x00913C1A, our name

#endif
