#ifndef SC4_CIGZWINMGR_H
#define SC4_CIGZWINMGR_H
// cIGZWinMgr: the window manager, 54 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll). An overload group is written in reverse, see cIGZBuffer.h.
#include "gzcom.h"

class cIGZCanvas;
class cIGZCursorManager;
class cIGZKeyboard;
class cIGZString;
class cIGZWin;
class cIGZWinMessageFilter;
struct cGZMessage;

class cIGZWinMgr : public cIGZUnknown
{
public:
	virtual cIGZWin *GetMainWindow() = 0;   // slot 3
	virtual bool SetMainWindow(cIGZWin *win) = 0;
	virtual bool GetMainWinAs(uint32_t iid, void **outPtr) = 0;
	virtual void Plot() = 0;
	virtual bool AppendToPlotStrategy(cIGZWin *win) = 0;
	virtual bool ExecutePlotStrategy() = 0;   // slot 8
	virtual bool GZWinMsgPost(uint32_t type, uint32_t data1, uint32_t data2) = 0;
	virtual bool GZWinMsgPost_Mouse(uint32_t type, int32_t x, int32_t y, uint32_t flags) = 0;
	virtual bool GZWinMsgPost_Keyboard(uint32_t type, uint32_t key, uint32_t modifiers) = 0;
	virtual bool SendMessageToTarget(cIGZWin *win, cGZMessage &msg) = 0;   // slot 13, 0x009DAF7E; gzcom-dll has only the message
	virtual bool SendMessageToTarget(cIGZWin *win, uint32_t type, uint32_t data1, uint32_t data2, uint32_t data3) = 0;   // slot 12
	virtual bool PostMessageToTarget(cIGZWin *win, const cGZMessage &msg) = 0;   // slot 15
	virtual bool PostMessageToTarget(cIGZWin *win, uint32_t type, uint32_t data1, uint32_t data2, uint32_t data3) = 0;   // slot 14
	virtual bool ProcessPostedMessages() = 0;
	virtual bool ProcessMouseMessage(cGZMessage &msg) = 0;
	virtual bool ProcessKeyboardMessage(cGZMessage &msg) = 0;
	virtual bool FlushInputMessageQueue() = 0;
	virtual bool AddWindowToValidList(cIGZWin *win) = 0;   // slot 20
	virtual bool RemoveWindowFromValidList(cIGZWin *win) = 0;
	virtual bool CleanUpWindowReferences(cIGZWin *win) = 0;
	virtual bool DestroyWindow(cIGZWin *win) = 0;
	virtual bool IsWindowValid(cIGZWin *win) = 0;
	virtual cIGZWin *GetWindowFromPoint(int32_t x, int32_t y) = 0;   // slot 25
	virtual bool SetCurrentMouseWin(cIGZWin *win) = 0;
	virtual cIGZCanvas *GetCanvas() = 0;
	virtual cIGZWin *GZGetCapture() = 0;
	virtual bool GZSetCapture(cIGZWin *win) = 0;
	virtual bool GZReleaseCapture(cIGZWin *win) = 0;   // slot 30
	virtual bool GZShowCursor(bool show) = 0;
	virtual cIGZCursorManager *GetCursorManager() = 0;
	virtual void GetCursorScreenPosition(int32_t &x, int32_t &y) = 0;   // 0x009DB006 sets no result; gzcom-dll has bool
	virtual bool GetCursorRelativePosition(cIGZWin *win, int32_t &x, int32_t &y) = 0;
	virtual void SetCursorPosition(int32_t x, int32_t y) = 0;   // slot 35; 0x0096E960 sets no result; gzcom-dll has bool
	virtual cIGZWin *GZGetFocus() = 0;
	virtual bool GZSetFocus(cIGZWin *win) = 0;
	virtual cIGZKeyboard *GetKeyboard() = 0;
	virtual bool GZRegisterKeyFilter(cIGZWinMessageFilter *filter) = 0;
	virtual bool GZUnregisterKeyFilter(cIGZWinMessageFilter *filter) = 0;   // slot 40
	virtual int32_t DoModalWin(cIGZWin *win) = 0;
	virtual bool IsModal() = 0;
	virtual int32_t GetModalNestCount() = 0;
	virtual int32_t GZMsgBox(const cIGZString &text, const cIGZString &caption, uint32_t, bool, uint32_t) = 0;
	virtual bool SetGZMsgBoxCMDID(uint32_t, uint32_t, bool) = 0;   // slot 45
	virtual bool GetGZMsgBoxCMDID(uint32_t &, uint32_t &, bool &) = 0;
	virtual bool DebugIsFocusGadgetVisible() = 0;
	virtual void DebugSetFocusGadgetVisible(bool visible) = 0;
	virtual bool DebugIsCaptureGadgetVisible() = 0;
	virtual void DebugSetCaptureGadgetVisible(bool visible) = 0;   // slot 50
	virtual bool DebugIsInvalidateGadgetVisible() = 0;
	virtual void DebugSetInvalidateGadgetVisible(bool visible) = 0;
	virtual void DebugDumpWindowList() = 0;
};

cIGZWinMgr *RZGetWinMgr();   // 0x00913C46, our name

#endif
