// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZUnknown.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "models/RZSysServPtr.h"
#include "cIGZCOM.h"
#include "cIGZSystemService.h"

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade : public cIGZUnknown
{
public:
	virtual void SetFade(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) = 0;   // slot 3
};


typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// (a buffer's drawing access: slot 4)
class cIGZBufferPixels : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual cIGZDrawContext *GetPixels() = 0;   // slot 4
};

#pragma warning(disable: 4716)
// ---- cGZWinDnDMgr_009CC999 (Mac name cGZWinDragAndDropManager, GZIID 0x4C0874D7): the
// drag and drop manager, a cGZWin (at +0x24) that is also a system service
// and a window message filter. Bases: the manager interface (+0), a message
// filter (+4), cRZSystemService_009CC999 (+8) and cGZWin (+0x24).
class cVarMem_009CC999
{
public:
	cVarMem_009CC999();   // 0x009166D4
	cVarMem_009CC999(cIGZUnknown *src);   // 0x0091673D
	~cVarMem_009CC999();   // 0x00915EB5
	cVarMem_009CC999 &operator=(const cVarMem_009CC999 &other);   // 0x00915EC0
	uint8_t data[0x14];
};
template <class T>
class cRefX_009CC999
{
public:
	cRefX_009CC999() : p(0) {}
	cRefX_009CC999(T *q) : p(q)   // 0x004F20C0 (not byte-verified) (visible: src stays in a register although the constructor gets its address)
	{
		if (p)
			p->AddRef();
	}
	cRefX_009CC999(const cRefX_009CC999 &o);   // 0x004E4BB0
	cRefX_009CC999 &operator=(T *q);   // 0x005447B0
	cRefX_009CC999 &operator=(const cRefX_009CC999 &o);   // 0x0054DB10
	bool operator==(const cRefX_009CC999 &o) const { return p == o.p; }
	T *operator->() const { return p; }
	operator T *() const { return p; }
	void **AsPPVoid()
	{
		if (p)
		{
			T *old = p;
			p = 0;
			old->Release();
		}
		return (void **)&p;
	}
	~cRefX_009CC999()
	{
		if (p)
			p->Release();
	}
	T *p;
};

typedef cRefX_009CC999<cIGZWin> cWinRef_009CC999;
typedef cRefX_009CC999<cIGZBuffer> cBufRef_009CC999;

// (the drag state, 0x44 bytes: Mac DragData)
struct cDragData_009CC999
{
	cDragData_009CC999();   // 0x009CC3DD
	~cDragData_009CC999();   // 0x009CC53A
	cDragData_009CC999 &operator=(const cDragData_009CC999 &other);   // 0x009CC576
	uint32_t type;        // +0x00
	cVarMem_009CC999 variant;      // +0x04
	cWinRef_009CC999 source;       // +0x18
	int32_t startX;       // +0x1C
	int32_t startY;       // +0x20
	cWinRef_009CC999 target;       // +0x24
	int32_t curX;         // +0x28
	int32_t curY;         // +0x2C
	cBufRef_009CC999 image;        // +0x30
	cBufRef_009CC999 mask;         // +0x34
	int32_t imageSel;     // +0x38
	bool pending;         // +0x3C
	uint32_t kind;        // +0x40
};

class cIGZWinDnDMgr_009CC999 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool StartDrag_009CC999(cDragData_009CC999 *data, bool pending) = 0;   // 5
	virtual bool CancelDrag_009CC999() = 0;   // 6
	virtual bool Drop_009CC999() = 0;   // 7
	virtual bool IsDragging_009CC999() = 0;   // 8
	virtual cDragData_009CC999 *GetDragData_009CC999() = 0;   // 9
	virtual void SetDragData_009CC999(cDragData_009CC999 *data) = 0;   // 10
	virtual void CreateDragData_009CC999(cDragData_009CC999 *out, uint32_t type, cVarMem_009CC999 &value, cIGZWin *source, uint32_t kind, int32_t x, int32_t y, cIGZBuffer *image, cIGZBuffer *mask) = 0;   // 11
	virtual bool AddDropSourceProxyID_009CC999(uint32_t id, cIGZWin *parent, bool add) = 0;   // 12
	virtual bool AddDropSourceProxy_009CC999(cIGZWin *win, bool add) = 0;   // 13
};

class cRZSystemService_009CC999 : public cIGZSystemService, public cRZUnknown
{
public:
	cRZSystemService_009CC999(uint32_t id, int32_t priority);
	cRZSystemService_009CC999(uint32_t id, int32_t priority, int32_t tickPriority);   // 0x0091DDCF
	virtual ~cRZSystemService_009CC999();   // 0x0091DD53

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();   // 0x009297A0
	virtual uint32_t Release();   // 0x0091DD89

	virtual uint32_t GetServiceID();
	virtual void SetServiceID(uint32_t dwServiceId);
	virtual int32_t GetServicePriority();
	virtual bool IsServiceRunning();
	virtual void SetServiceRunning(bool bRunning);
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick(uint32_t unknown1);
	virtual bool OnIdle(uint32_t unknown1);
	virtual int32_t GetServiceTickPriority();

protected:
	uint32_t serviceId;        // +0x0C
	int32_t servicePriority;   // +0x10
	int32_t tickPriority;      // +0x14
	bool running;              // +0x18
};

// (a window's window manager, slot 6: only the slots used here)
class cIGZWinMgrD_009CC999 : public cIGZUnknown
{
public:
	virtual void u03_009CC999() = 0;
	virtual void u04_009CC999() = 0;
	virtual void u05_009CC999() = 0;
	virtual void u06_009CC999() = 0;
	virtual void u07_009CC999() = 0;
	virtual void u08_009CC999() = 0;
	virtual void u09_009CC999() = 0;
	virtual void u10_009CC999() = 0;
	virtual void u11_009CC999() = 0;
	virtual void u12_009CC999() = 0;
	virtual void u13_009CC999() = 0;
	virtual void u14_009CC999() = 0;
	virtual void u15_009CC999() = 0;
	virtual void u16_009CC999() = 0;
	virtual void u17_009CC999() = 0;
	virtual void u18_009CC999() = 0;
	virtual void u19_009CC999() = 0;
	virtual void u20_009CC999() = 0;
	virtual void u21_009CC999() = 0;
	virtual void u22_009CC999() = 0;
	virtual void u23_009CC999() = 0;
	virtual bool IsWindowValid(cIGZWin *win) = 0;
	virtual void u25_009CC999() = 0;
	virtual void u26_009CC999() = 0;
	virtual void u27_009CC999() = 0;
	virtual void u28_009CC999() = 0;
	virtual void u29_009CC999() = 0;
	virtual void u30_009CC999() = 0;
	virtual void u31_009CC999() = 0;
	virtual void u32_009CC999() = 0;
	virtual void GetCursorScreenPosition_009CC999(int32_t &x, int32_t &z) = 0;
};

class cIGZMsgTargetD_009CC999 : public cIGZUnknown
{
public:
	virtual bool DoMessage(cGZMessage *msg) = 0;
};

class cIGZWinD_009CC999 : public cIGZUnknown
{
public:
	virtual void u03_009CC999() = 0; virtual void u04_009CC999() = 0; virtual void u05_009CC999() = 0;
	virtual cIGZWinMgrD_009CC999 *GetWinMgr() = 0;   // slot 6
};

typedef std::list<cWinRef_009CC999> cWinRefList_009CC999;
cIGZCOM *GZCOM();   // 0x0090DDF1
struct cDnDSvcPtr_009CC999 { cIGZWinMgrD_009CC999 *p; cDnDSvcPtr_009CC999(); ~cDnDSvcPtr_009CC999(); };   // 0x004177C0, 0x004177F0
bool __cdecl DnDEnumCb_009CC999(cIGZWin *parent, uint32_t id, void *object, void *context);   // 0x009CC417

class cGZWinDnDMgr_009CC999 : public cIGZWinDnDMgr_009CC999, public cIGZWinMessageFilter, public cRZSystemService_009CC999, public cGZWin
{
public:
	cGZWinDnDMgr_009CC999();   // 0x009CCF9C
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool StartDrag_009CC999(cDragData_009CC999 *data, bool pending);
	virtual bool CancelDrag_009CC999();
	virtual bool Drop_009CC999();
	virtual bool IsDragging_009CC999();
	virtual cDragData_009CC999 *GetDragData_009CC999();
	virtual void SetDragData_009CC999(cDragData_009CC999 *data);
	virtual void CreateDragData_009CC999(cDragData_009CC999 *out, uint32_t type, cVarMem_009CC999 &value, cIGZWin *source, uint32_t kind, int32_t x, int32_t y, cIGZBuffer *image, cIGZBuffer *mask);
	virtual bool AddDropSourceProxyID_009CC999(uint32_t id, cIGZWin *parent, bool add);
	virtual bool AddDropSourceProxy_009CC999(cIGZWin *win, bool add);
	virtual bool DoMessage(cIGZWin *win, cGZMessage &msg);
	virtual bool GZPaint();
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseDownR(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpR(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseWheel(int32_t x, int32_t z, uint32_t flags, int32_t delta);
	virtual bool GZOnCaptureChanged(cIGZWin *oldCapture, cIGZWin *newCapture);
	virtual ~cGZWinDnDMgr_009CC999();
	void DetachFromParent_009CC999();   // 0x009CC3C4
	void Send_009CC999(cIGZWin *a, cIGZWin *b, uint32_t type, cDragData_009CC999 *data, int32_t x, int32_t y);   // 0x009CC95C
	void SendTo_009CC999(cIGZWin *a, cIGZWin *b, cGZMessage *msg);   // 0x009CC7F4
	void StartCapture_009CC999();   // 0x009CC8AA
	void PlaceImage_009CC999();   // 0x009CC740
	void EndCapture();   // 0x009CC999
	void ClearDragState_009CC999();   // 0x009CC6F3

protected:
	bool initialized;          // +0xFC
	bool savedFlag;            // +0xFD
	uint8_t pad[2];
	cDragData_009CC999 *dragData;       // +0x100
	cWinRefList_009CC999 sources;       // +0x104
};
#pragma code_seg(".text$009CC999")
void cGZWinDnDMgr_009CC999::EndCapture()
{
	if (IsDragging_009CC999() && !(dragData->image && dragData->mask))
	{
		cRefX_009CC999<cIGZBuffer> image;
		GZCOM()->GetClassObject(0xC470D325, 0x20732180, image.AsPPVoid());
		cRefX_009CC999<cIGZBuffer> screen_009CC999(dragData->source->GetPrivateBuffer());
		if (screen_009CC999)
		{
			image->Init(screen_009CC999->Width(), screen_009CC999->Height(), cGZBufferColorType(9));
			uint32_t transparent;
			image->GetTransparentColor(transparent);
			image->Fill(transparent, 0);
			cRZRect sourceArea;
			screen_009CC999->GetBufferArea(sourceArea);
			cRZRect targetArea;
			image->GetBufferArea(targetArea);
			image->Blt(screen_009CC999, sourceArea, targetArea, 0);
			dragData->image = image;
			dragData->mask = image;
			SetSize(screen_009CC999->Width(), screen_009CC999->Height());
		}
		dragData->source->SetFlag(0x10000, savedFlag);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
