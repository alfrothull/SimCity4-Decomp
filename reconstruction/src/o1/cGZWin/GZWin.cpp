// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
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
#include "cRZVariant.h"
#include "models/RZSysServPtr.h"

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade : public cIGZUnknown
{
public:
	virtual void SetFade(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) = 0;   // slot 3
};

//@DEF_BEGIN
#pragma code_seg(".text$0099D922")
cGZWinChildList::cGZWinChildList(const cGZWinChildList &other)
	: children(other.children), lockCount(0)
{
}
#pragma code_seg()
//@DEF_END






typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720


// (a buffer's drawing access: slot 4)
class cIGZBufferPixels : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual cIGZDrawContext *GetPixels() = 0;   // slot 4
};


#pragma code_seg(".text$0099B7A3")
uint32_t cGZWin::Release()
{
	if (refCount > 1)
		return --refCount;
	delete this;
	return 0;
}

#pragma code_seg(".text$0099B7BD")
void cGZWin::InvalidateParentChain()
{
	for (cIGZWin *win = GetParentWin(); win; win = win->GetParentWin())
	{
		win->InvalidateSelf();
		if (win->GetFlag(0x8000000))
			break;
	}
}

#pragma code_seg(".text$0099B7EE")
cIGZWin *cGZWin::GetParentWin()
{
	return parent;
}

#pragma code_seg(".text$0099B7F2")
bool cGZWin::SetParentWin(cIGZWin *win)
{
	cIGZWin *oldParent = parent;
	if (oldParent != win)
	{
		if (oldParent && win)
		{
			if (!oldParent->ChildRemove(this))
				return false;
			if (notificationTarget == oldParent)
				notificationTarget = NULL;
		}
		if (!notificationTarget)
			notificationTarget = win;
		parent = win;
	}
	return true;
}

#pragma code_seg(".text$0099B833")
bool cGZWin::ChildDelete(cIGZWin *win)
{
	return winMgr->DestroyWindow(win);
}

#pragma code_seg(".text$0099B83B")
bool cGZWin::ChildToFront(uint32_t id)
{
	return ChildToFront(GetChildWindowFromID(id));
}

#pragma code_seg(".text$0099B856")
bool cGZWin::PullToFront()
{
	if (parent)
		return parent->ChildToFront(this);
	return false;
}

#pragma code_seg(".text$0099B86B")
bool cGZWin::SendToBack()
{
	if (parent)
		return parent->ChildToBack(this);
	return false;
}

#pragma code_seg(".text$0099B880")
bool cGZWin::MoveRelativeTo(cIGZWin *win, bool above)
{
	if (GetParentWin())
		return GetParentWin()->ChildMoveRelative(this, win, above);
	return false;
}

#pragma code_seg(".text$0099B8AB")
bool cGZWin::GetChildAs(uint32_t id, uint32_t iid, void **outPtr)
{
	cIGZWin *child = GetChildWindowFromID(id);
	if (child)
		return child->QueryInterface(iid, outPtr);
	return false;
}

#pragma code_seg(".text$0099B8D0")
bool cGZWin::GetChildAsRecursive(uint32_t id, uint32_t iid, void **outPtr)
{
	cIGZWin *child = GetChildWindowFromIDRecursive(id);
	if (child)
		return child->QueryInterface(iid, outPtr);
	return false;
}

#pragma code_seg(".text$0099B8F5")
bool cGZWin::WindowToWindowCoordinates(cIGZWin *other, int32_t &x, int32_t &y) const
{
	if (other)
	{
		WindowToScreenCoordinates(x, y);
		other->ScreenToWindowCoordinates(x, y);
		return true;
	}
	return false;
}

#pragma code_seg(".text$0099B929")
bool cGZWin::IsWinInParentChain(cIGZWin *win)
{
	for (cIGZWin *parentWin = GetParentWin(); parentWin; parentWin = parentWin->GetParentWin())
	{
		if (parentWin == win)
			return true;
	}
	return false;
}

#pragma code_seg(".text$0099B94A")
cGZWinChildList *cGZWin::LockChildren()
{
	cGZWinChildList *list = childList;
	list->lockCount++;
	return list;
}

#pragma code_seg(".text$0099B951")
cIGZWinKeyAccelerator *cGZWin::GetKeyboardAccelerator()
{
	return keyAccelerator;
}

#pragma code_seg(".text$0099B955")
void cGZWin::SetKeyboardAccelerator(cIGZWinKeyAccelerator *accelerator)
{
	if (accelerator != keyAccelerator)
	{
		if (keyAccelerator)
			keyAccelerator->Release();
		keyAccelerator = accelerator;
		if (accelerator)
			accelerator->AddRef();
	}
}

#pragma code_seg(".text$0099B980")
bool cGZWin::AccelerateKeyboardMsg(cGZMessage const &msg)
{
	if (keyAccelerator)
		return keyAccelerator->ProcessAccelerator(msg);
	return false;
}

#pragma code_seg(".text$0099B993")
void cGZWin::SetCursor(cIGZCursor *cursor, bool update)
{
	this->cursor = cursor;
	if (update)
		UpdateCursor();
}

#pragma code_seg(".text$0099BA07")
bool cGZWin::Plot()
{
	bool result = PlotComposite() && PlotPresent();
	if (!suppressPresent)
		winMgr->ExecutePlotStrategy();
	return result;
}

#pragma code_seg(".text$0099BA92")
bool cGZWin::SetSurfaceEffect(bool enable)
{
	if (!surface)
		return false;
	if (enable)
	{
		cIGZWinCtrlMgr *service = RZGetWinCtrlMgr();
		if (!service)
			return false;
		surface->SetTransparency(service->DefaultColor(0x08963F6C));
	}
	else
		surface->RemoveTransparency();
	return true;
}

#pragma code_seg(".text$0099BADC")
uint32_t cGZWin::MakeFillColor(uint8_t red, uint8_t green, uint8_t blue)
{
	if (member68)
		return member68->ConvertRGBValueToNative(red, green, blue);
	cIGZGraphicSystem *graphics = RZGetGraphicSystem();
	if (graphics)
		return graphics->ConvertRGBValueToNative(red, green, blue);
	return 0;
}

#pragma code_seg(".text$0099BB08")
uint32_t cGZWin::ConvertPackedRGBToNative(uint32_t packed)
{
	uint8_t red = (uint8_t)(packed >> 16);
	uint8_t green = (uint8_t)(packed >> 8);
	if (member68)
		return member68->ConvertRGBValueToNative(red, green, (uint8_t)packed);
	cIGZGraphicSystem *graphics = RZGetGraphicSystem();
	if (graphics)
		return graphics->ConvertRGBValueToNative(red, green, (uint8_t)packed);
	return 0;
}

#pragma code_seg(".text$0099BB5A")
uint32_t cGZWin::ConvertNativeToPackedRGB(uint32_t color)
{
	uint8_t red, green, blue;
	if (member68)
		member68->ConvertNativeValueToRGB(color, red, green, blue);
	else
	{
		cIGZGraphicSystem *graphics = RZGetGraphicSystem();
		if (graphics)
			graphics->ConvertNativeValueToRGB(color, red, green, blue);
	}
	return 0xFF000000 | (red << 16) | (green << 8) | blue;
}

#pragma code_seg(".text$0099BBBE")
bool cGZWin::IsTransparentAt(int32_t x, int32_t y)
{
	if (surface && surface->GetTransparency() && surface->Lock(0x800))
	{
		bool result = surface->IsPixelTransparent(x, y);
		surface->Unlock(0x800);
		return result;
	}
	return false;
}

#pragma code_seg(".text$0099BC0E")
bool cGZWin::CompareIDs(cIGZWin *a, cIGZWin *b, void *context)
{
	return a->GetID() < b->GetID();
}

#pragma code_seg(".text$0099BC31")
bool cGZWin::IsInitialized()
{
	return GetFlag(0x4000);
}

#pragma code_seg(".text$0099BC3F")
uint32_t cGZWin::SetInitialized(bool value)
{
	return SetFlag(0x4000, value);
}

#pragma code_seg(".text$0099BC53")
int32_t cGZWin::GetL() const
{
	return area.left;
}

#pragma code_seg(".text$0099BC5A")
int32_t cGZWin::GetR() const
{
	return area.right;
}

#pragma code_seg(".text$0099BC61")
int32_t cGZWin::GetB() const
{
	return area.bottom;
}

#pragma code_seg(".text$0099BC68")
void cGZWin::SetW(int32_t width)
{
	return SetArea(area.left, area.top, area.left + width, area.bottom);
}

#pragma code_seg(".text$0099BC8F")
void cGZWin::SetH(int32_t height)
{
	return SetArea(area.left, area.top, area.right, area.top + height);
}

#pragma code_seg(".text$0099BCB6")
void cGZWin::SetSize(int32_t width, int32_t height)
{
	return SetArea(area.left, area.top, area.left + width, area.top + height);
}

#pragma code_seg(".text$0099BCE1")
const cRZRect *cGZWin::GetArea() const
{
	return &area;
}

#pragma code_seg(".text$0099BCE8")
const cRZRect *cGZWin::GetAreaAbsolute() const
{
	return &areaAbsolute;
}

#pragma code_seg(".text$0099BCEC")
void cGZWin::GetArea(cRZRect &rect) const
{
	rect = area;
}

#pragma code_seg(".text$0099BD01")
void cGZWin::GetAreaAbsolute(cRZRect &rect) const
{
	rect = areaAbsolute;
}

#pragma code_seg(".text$0099BD13")
void cGZWin::SetSizeFromPoint(cRZPoint const &size)
{
	return SetSize(size.x, size.y);
}

#pragma code_seg(".text$0099BD27")
void cGZWin::GZWinOffset(int32_t dx, int32_t dy)
{
	return SetArea(area.left + dx, area.top + dy, area.right + dx, area.bottom + dy);
}

#pragma code_seg(".text$0099BD5E")
void cGZWin::WindowToScreenCoordinates(int32_t &x, int32_t &y) const
{
	x += areaAbsolute.left;
	y += areaAbsolute.top;
}

#pragma code_seg(".text$0099BD73")
void cGZWin::ScreenToWindowCoordinates(int32_t &x, int32_t &y) const
{
	int32_t dx = 0;
	int32_t dy = 0;
	WindowToScreenCoordinates(dx, dy);
	x -= dx;
	y -= dy;
}

#pragma code_seg(".text$0099BDA4")
void cGZWin::SetMemberA0(uint32_t a, uint32_t b)
{
	unknownA0 = a;
	unknownA4 = b;
}

#pragma code_seg(".text$0099BDBB")
bool cGZWin::GetFlag(uint32_t flag) const
{
	return (flags & flag) != 0;
}

#pragma code_seg(".text$0099BDCE")
bool cGZWin::IsVisible() const
{
	return GetFlag(1);
}

#pragma code_seg(".text$0099BDD9")
bool cGZWin::IsEnabled() const
{
	return GetFlag(2);
}

#pragma code_seg(".text$0099BDE4")
bool cGZWin::SetFocusSelf()
{
	return winMgr->GZSetFocus(this);
}

#pragma code_seg(".text$0099BDF3")
cIGZWin *cGZWin::GetFocusWindow()
{
	return winMgr->GZGetFocus();
}

#pragma code_seg(".text$0099BDFE")
bool cGZWin::CaptureMouse()
{
	return winMgr->GZSetCapture(this);
}

#pragma code_seg(".text$0099BE0A")
bool cGZWin::IsMouseCaptured()
{
	return winMgr->GZGetCapture() == this;
}

#pragma code_seg(".text$0099BE1E")
bool cGZWin::ReleaseMouse()
{
	return winMgr->GZReleaseCapture(this);
}

#pragma code_seg(".text$0099BE2A")
cIGZWin *cGZWin::GetMainWindow()
{
	return winMgr->GetMainWindow();
}

#pragma code_seg(".text$0099BE32")
bool cGZWin::IsWindowValid(cIGZWin *win)
{
	return winMgr->IsWindowValid(win);
}

#pragma code_seg(".text$0099BE3A")
cIGZWin *cGZWin::GetWindowFromPoint(int32_t x, int32_t z)
{
	return winMgr->GetWindowFromPoint(x, z);
}

#pragma code_seg(".text$0099BE42")
void cGZWin::SetNotificationTarget(cIGZWin *target)
{
	notificationTarget = target;
}

#pragma code_seg(".text$0099BE4C")
cIGZWin *cGZWin::GetNotificationTarget()
{
	return notificationTarget;
}

#pragma code_seg(".text$0099BE50")
cIGZString *cGZWin::GetCaption() const
{
	return const_cast<cRZString *>(&caption);
}

#pragma code_seg(".text$0099BE54")
cIGZString &cGZWin::SetCaption(cIGZString const &text)
{
	return static_cast<cIGZString &>(caption) = text;
}

#pragma code_seg(".text$0099BE5C")
void cGZWin::SetID(uint32_t id)
{
	this->id = id;
}

#pragma code_seg(".text$0099BE6A")
bool cGZWin::SetInstanceID(uint32_t id)
{
	instanceID = id;
	return true;
}

#pragma code_seg(".text$0099BE79")
uint32_t cGZWin::GetInstanceID() const
{
	return instanceID;
}

#pragma code_seg(".text$0099BE80")
uint32_t cGZWin::GetKeyEquivalent()
{
	return keyEquivalent;
}

#pragma code_seg(".text$0099BE87")
void cGZWin::SetKeyEquivalent(uint32_t value)
{
	keyEquivalent = value;
}

#pragma code_seg(".text$0099BE94")
bool cGZWin::CheckKeyEquivalent(uint32_t key, uint32_t modifiers)
{
	return MakeKeyEquivalent(key, modifiers) == keyEquivalent;
}

#pragma code_seg(".text$0099BEB6")
uint32_t cGZWin::MakeKeyEquivalent(uint32_t key, uint32_t modifiers)
{
	return (modifiers << 16) | (key & 0xFFFF);
}

#pragma code_seg(".text$0099BECC")
void cGZWin::InvalidateSelf()
{
	dirty = true;
}

#pragma code_seg(".text$0099BED1")
void cGZWin::InvalidateSelfAndParents()
{
	InvalidateSelf();
	if (!GetFlag(0x8000000))
		InvalidateParentChain();
}

#pragma code_seg(".text$0099BEF9")
cIGZDrawContext *cGZWin::GetDrawContext()
{
	return member6C;
}

#pragma code_seg(".text$0099BEFD")
cIGZBuffer *cGZWin::GetBufferToDrawTo()
{
	return member68;
}

#pragma code_seg(".text$0099BF01")
bool cGZWin::SetKeyboard(cIGZKeyboard *keyboard)
{
	this->keyboard = keyboard;
	return keyboard != NULL;
}

#pragma code_seg(".text$0099BF14")
cIGZCursorManager *cGZWin::GetCursorManager()
{
	return winMgr->GetCursorManager();
}

#pragma code_seg(".text$0099BF1F")
void cGZWin::SetFillColor(uint32_t color)
{
	uint32_t red, green, blue;
	cIGZGraphicSystem *graphics = RZGetGraphicSystem();
	graphics->ConvertNativeValueToRGB(color, (uint8_t &)red, (uint8_t &)green, (uint8_t &)blue);
	SetFillColor((uint8_t)red, (uint8_t)green, (uint8_t)blue);
}

#pragma code_seg(".text$0099BF5E")
bool cGZWin::SetFillColor(cRZColor color)
{
	fillColor = color;
	return true;
}

#pragma code_seg(".text$0099BF6D")
void cGZWin::SetFillColorRGB(uint32_t color)
{
	fillColor = color;
}

#pragma code_seg(".text$0099BF7A")
uint32_t cGZWin::GetFillColor()
{
	cIGZGraphicSystem *graphics = RZGetGraphicSystem();
	const uint8_t *c = (const uint8_t *)&fillColor;
	return graphics->ConvertRGBValueToNative(c[2], c[1], c[0]);
}

#pragma code_seg(".text$0099BFA5")
uint32_t cGZWin::GetFillColorRGB()
{
	return fillColor;
}

#pragma code_seg(".text$0099BFAC")
void cGZWin::SetFillColor(uint8_t red, uint8_t green, uint8_t blue)
{
	fillColor = (((red << 8) | green) << 8) | blue;
}

#pragma code_seg(".text$0099BFC9")
void cGZWin::GetFillColor(uint8_t &red, uint8_t &green, uint8_t &blue)
{
	const uint8_t *c = (const uint8_t *)&fillColor;
	red = c[2];
	green = c[1];
	blue = c[0];
}

#pragma code_seg(".text$0099BFEC")
bool cGZWin::SendMsg(cIGZWin *win, cGZMessage const &msg)
{
	if (winMgr->IsWindowValid(win))
		return win->DoMessage(const_cast<cGZMessage &>(msg));
	return false;
}

#pragma code_seg(".text$0099C011")
bool cGZWin::PostMsg(cIGZWin *win, cGZMessage const &msg)
{
	winMgr->PostMessageToTarget(win, msg);
	return true;
}

#pragma code_seg(".text$0099C25F")
void cGZWin::SetFadeEffectPeriod(int32_t a, int32_t b)
{
	fadeA = a;
	fadeB = b;
}

#pragma code_seg(".text$0099C276")
void cGZWin::GetFadeEffectPeriod(int32_t &a, int32_t &b)
{
	a = fadeA;
	b = fadeB;
}

#pragma code_seg(".text$0099C2C3")
bool cGZWin::Init()
{
	if (!IsInitialized())
	{
		SetInitialized(true);
		if ((flags & 0x10000) && (flags & 1))
			PrivateBuffer(true);
		SetBufferToDrawToRecursive();
	}
	return true;
}

#pragma code_seg(".text$0099C303")
void cGZWin::CenterWindowInRect(const cRZRect *rect)
{
	if (rect)
	{
		int32_t x = rect->left + (rect->Width() - area.Width()) / 2;
		int32_t y = rect->top + (rect->Height() - area.Height()) / 2;
		SetArea(x, y, x + area.Width(), y + area.Height());
	}
}

#pragma code_seg(".text$0099C373")
void cGZWin::CenterWindowInRect(const cRZRect &rect)
{
	int32_t x = rect.left + (rect.Width() - area.Width()) / 2;
	int32_t y = rect.top + (rect.Height() - area.Height()) / 2;
	SetArea(x, y, x + area.Width(), y + area.Height());
}

#pragma code_seg(".text$0099C468")
void cGZWin::UpdateCursor()
{
	if (!cursor)
		cursor = winMgr->GetCursorManager()->GetCursor(1);
	if (cursor)
		cursor->SetCursor(true);
}

#pragma code_seg(".text$0099C6F8")
void cGZWin::SetBufferToDrawTo()
{
	member68 = GetPrivateBuffer();
	suppressPresent = true;
	if (!member68)
	{
		for (cIGZWin *win = GetParentWin(); win; win = win->GetParentWin())
		{
			cIGZBuffer *buffer = win->GetPrivateBuffer();
			if (buffer)
			{
				member68 = buffer;
				break;
			}
			if (GetFlag(0x8000000))
				break;
		}
		if (!member68)
		{
			cGraphicSystemPtr graphics;
			if (graphics)
			{
				member68 = static_cast<cIGZGraphicSystem *>(graphics)->ActiveDrawBuffer();
				suppressPresent = false;
			}
		}
	}
	{
		cIGZBufferPixels *pixels = NULL;
		member6C = NULL;
		if (member68 && member68->QueryInterface(0xAB300B2B, (void **)&pixels))
			member6C = pixels->GetPixels();
		if (pixels)
			pixels->Release();
	}
	SetAreaToDrawToRecursive();
}

#pragma code_seg(".text$0099C7BA")
bool cGZWin::UpdateDrawArea()
{
	cIGZWin *win = GetParentWin();
	GetArea(rectB8);
	for (; win; win = win->GetParentWin())
	{
		if (win->GetPrivateBuffer())
			break;
		rectB8.Offset(win->GetL(), win->GetT());
	}
	return true;
}

#pragma code_seg(".text$0099C81B")
int32_t cGZWin::GetW() const
{
	return area.Width();
}

#pragma code_seg(".text$0099C82A")
int32_t cGZWin::GetH() const
{
	return area.bottom - area.top;
}

#pragma code_seg(".text$0099C837")
void cGZWin::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	int32_t width = right - left;
	int32_t height = bottom - top;
	bool resized = width != area.Width() || height != area.Height();
	area.left = left;
	area.top = top;
	area.right = left + width;
	area.bottom = top + height;
	if ((flags & 0x10000) && resized)
		PrivateBuffer(true);
	CalcAbsoluteArea();
	SetAreaToDrawToRecursive();
}

#pragma code_seg(".text$0099C8C5")
void cGZWin::GZWinMoveTo(int32_t x, int32_t y)
{
	cRZRect &rect = area;
	return SetArea(x, y, x + rect.Width(), y + rect.Height());
}

#pragma code_seg(".text$0099C8F5")
bool cGZWin::IsPointInWindowWindowCoordinates(int32_t x, int32_t y)
{
	bool inside = y >= 0 && x >= 0 && y < area.Height() && x < area.Width();
	if (GetFlag(0x80000) && inside)
		inside = !IsTransparentAt(x, y);
	return inside;
}

#pragma code_seg(".text$0099C960")
uint32_t cGZWin::IsPointInWindowParentCoordinates(int32_t x, int32_t y)
{
	return area.Contains(x, y) != 0;
}

#pragma code_seg(".text$0099C97C")
bool cGZWin::IsPointInWindowScreenCoordinates(int32_t x, int32_t y)
{
	bool result = areaAbsolute.Contains(x, y) != 0;
	if (GetFlag(0x80000) && result)
	{
		ScreenToWindowCoordinates(x, y);
		result = !IsTransparentAt(x, y);
	}
	return result;
}

#pragma code_seg(".text$0099C9DF")
bool cGZWin::FocusWindow(cIGZWin *win)
{
	if (winMgr->IsWindowValid(win))
	{
		winMgr->GZSetFocus(win);
		return true;
	}
	return false;
}

#pragma code_seg(".text$0099CA0B")
bool cGZWin::SetWindowManager(cIGZWinMgr *winMgr)
{
	this->winMgr = winMgr;
	return winMgr != NULL;
}

#pragma code_seg(".text$0099CA1E")
bool cGZWin::GetFillColor(cRZColor &color)
{
	color = fillColor;
	return true;
}

#pragma code_seg(".text$0099CA2F")
bool cGZWin::SendMsg(cIGZWin *win, uint32_t type, uint32_t data1, uint32_t data2, uint32_t data3)
{
	cGZMessage msg = { type, data1, data2, data3 };
	return SendMsg(win, msg);
}

#pragma code_seg(".text$0099CA60")
bool cGZWin::PostMsg(cIGZWin *win, uint32_t type, uint32_t data1, uint32_t data2, uint32_t data3)
{
	cGZMessage msg = { type, data1, data2, data3 };
	return PostMsg(win, msg);
}

#pragma code_seg(".text$0099CA91")
void cGZWin::SetShadeColor(cRZColor color)
{
	shadeColor = color;
}

#pragma code_seg(".text$0099CA9E")
void cGZWin::GetShadeColor(cRZColor &color)
{
	color = shadeColor;
}

#pragma code_seg(".text$0099CAAD")
void cGZWin::Fade(uint32_t target, int32_t period)
{
	if ((flags & 0x20) && (flags & 0x10000))
	{
		cRZVariant *variant = new cRZVariant;
		variant->SetValUint8(target);
		SetParam(0xE6E998FB, variant);
		uint32_t start = clock();
		variant = new cRZVariant;
		variant->SetValUint32(start);
		SetParam(0xE6E998FC, variant);
		variant = new cRZVariant;
		variant->SetValSint32(period);
		SetParam(0xE6E998FD, variant);
		if (surface)
		{
			cIGZWinSurfaceFade *fade = NULL;
			if (surface->QueryInterface(0x86D72B57, (void **)&fade))
				fade->SetFade(0xFF, 0xFF, 0xFF, target);
			if (fade)
				fade->Release();
		}
	}
}

#pragma code_seg(".text$0099CCF0")
bool cGZWin::DoMessage(cGZMessage &msg)
{
	FilterList::iterator it = filters.begin();
	bool handled = false;
	bool wasIterating = iteratingFilters;
	iteratingFilters = true;
	for (; !handled && it != filters.end(); ++it)
		handled |= (*it)->DoMessage(this, msg);
	iteratingFilters = wasIterating;
	if (handled)
		return true;
	switch (msg.type)
	{
	case 13:
		return GZOnMouseMove((int16_t)msg.data1, (int16_t)msg.data2, msg.data3 >> 16);
	case 4:
		return GZOnCharacter((uint8_t)msg.data1);
	case 5:
		if (keyAccelerator)
		{
			if (GZOnKeyDown(msg.data1, msg.data2))
				return true;
			return AccelerateKeyboardMsg(msg);
		}
		return GZOnKeyDown(msg.data1, msg.data2);
	case 6:
		if (keyAccelerator)
		{
			if (GZOnKeyUp(msg.data1, msg.data2))
				return true;
			return AccelerateKeyboardMsg(msg);
		}
		return GZOnKeyUp(msg.data1, msg.data2);
	case 7:
		return GZOnMouseDownL((int16_t)msg.data1, (int16_t)msg.data2, msg.data3 >> 16);
	case 8:
		return GZOnMouseDownR((int16_t)msg.data1, (int16_t)msg.data2, msg.data3 >> 16);
	case 10:
		return GZOnMouseUpL((int16_t)msg.data1, (int16_t)msg.data2, msg.data3 >> 16);
	case 11:
		return GZOnMouseUpR((int16_t)msg.data1, (int16_t)msg.data2, msg.data3 >> 16);
	case 14:
		return GZOnMouseWheel(msg.data1, msg.data2, msg.data3 >> 16, (int16_t)msg.data3);
	case 3:
		return GZOnCommand(msg.data1, msg.data2);
	case 1:
	{
		cIGZWin *win = (cIGZWin *)msg.data1;
		return ChildDelete(win);
	}
	case 17:
	{
		cIGZWin *win = (cIGZWin *)msg.data1;
		return GZOnSetFocus(win);
	}
	case 16:
	{
		cIGZWin *win = (cIGZWin *)msg.data1;
		return GZOnKillFocus(win);
	}
	case 18:
	{
		cIGZWin *newCapture = (cIGZWin *)msg.data2;
		cIGZWin *oldCapture = (cIGZWin *)msg.data1;
		return GZOnCaptureChanged(oldCapture, newCapture);
	}
	case 19:
	{
		cIGZWin *win = (cIGZWin *)msg.data1;
		return GZOnMouseEnter(win);
	}
	case 20:
	{
		uint32_t data = msg.data1;
		return GZOnMouseExit((cIGZWin *)data);
	}
	}
	return false;
}

#pragma code_seg(".text$0099CF49")
bool cGZWin::GZOnSetFocus(cIGZWin *lostFocus)
{
	if (!GetFlag(1))
		FocusWindow(notificationTarget);
	return false;
}

#pragma code_seg(".text$0099CF6A")
void cGZWin::SetAreaToDrawTo()
{
	cRZRect &bounds = area;
	if (surface)
	{
		rect24.Set(0, 0, bounds.Width(), bounds.Height());
		UpdateDrawArea();
	}
	else
	{
		rect24 = bounds;
		cRZRect rect = bounds;
		for (cIGZWin *parent = GetParentWin(); parent; parent = parent->GetParentWin())
		{
			if (parent->GetPrivateBuffer())
			{
				rect24 = rect;
				break;
			}
			if (GetFlag(0x8000000))
			{
				rect = areaAbsolute;
				break;
			}
			rect.Offset(parent->GetL(), parent->GetT());
		}
		rect24 = rect;
		static bool sHasSurfaceFactory = static_cast<cIGZDrawSystem *>(cSurfaceFactoryPtr()) != NULL;
		if (sHasSurfaceFactory)
		{
			cRZPoint origin;
			origin.x = 0;
			origin.y = 0;
			rect24.MoveTo(origin);
		}
	}
	cRZRect &drawArea = rect34;
	drawArea = rect24;
	cIGZWin *win = this;
	do
	{
		if (win->GetPrivateBuffer())
			break;
		if (win->GetFlag(0x8000000))
		{
			const cRZRect *absolute = win->GetAreaAbsolute();
			drawArea.Offset(absolute->left, absolute->top);
			break;
		}
		const cRZRect *relative = win->GetArea();
		drawArea.Offset(relative->left, relative->top);
		win = win->GetParentWin();
	}
	while (win);
}

#pragma code_seg(".text$0099D1AA")
void cGZWin::ShowWindow()
{
	if (!GetFlag(1))
	{
		SetFlag(1, true);
		if (GetFlag(0x20))
			Fade(0, fadeA);
	}
}

#pragma code_seg(".text$0099D1EA")
void cGZWin::HideWindow()
{
	if (GetFlag(1))
	{
		SetFlag(1, false);
		if (GetFlag(0x20))
			Fade(0xFF, 0);
	}
}

#pragma code_seg(".text$0099D252")
bool cGZWin::EnumParams(EnumParamsCallback callback, void *context)
{
	for (ParamMap::iterator it = params.begin(); it != params.end(); ++it)
	{
		ParamMap::value_type param = *it;
		if (!callback(this, param.first, param.second, context))
			return false;
	}
	return true;
}

#pragma code_seg(".text$0099D2FE")
bool cGZWin::Shutdown()
{
	if (IsInitialized())
	{
		SetInitialized(false);
		if (keyAccelerator)
		{
			keyAccelerator->Release();
			keyAccelerator = NULL;
		}
		filters.clear();
		pendingFilters.clear();
		HideWindow();
		ChildDeleteAll();
		PrivateBuffer(false);
		for (ParamMap::iterator it = params.begin(); it != params.end(); ++it)
		{
			if (it->second)
				it->second->Release();
		}
		params.clear();
	}
	return true;
}

#pragma code_seg(".text$0099D388")
bool cGZWin::GetParam(uint32_t key, cIGZVariant **variant)
{
	ParamMap::iterator it = params.find(key);
	if (it == params.end())
		return false;
	*variant = it->second;
	(*variant)->AddRef();
	return true;
}

#pragma code_seg(".text$0099D3D2")
void cGZWin::UnlockChildren(cGZWinChildList *list)
{
	if (--list->lockCount == 0 && childList != list)
	{
		ChildIterator end = list->children.end();
		for (ChildIterator it = list->children.begin(); it != end; ++it)
			(*it)->Release();
		delete list;
	}
}

#pragma code_seg(".text$0099D57E")
void cGZWin::SetBufferToDrawToRecursive()
{
	SetBufferToDrawTo();
	cGZWinChildList *list = childList;
	list->lockCount++;
	ChildIterator end = list->children.end();
	for (ChildIterator it = list->children.begin(); it != end; ++it)
		(*it)->SetBufferToDrawToRecursive();
	UnlockChildren(list);
}

#pragma code_seg(".text$0099D5B7")
void cGZWin::SetAreaToDrawToRecursive()
{
	SetAreaToDrawTo();
	cGZWinChildList *list = childList;
	list->lockCount++;
	ChildIterator end = list->children.end();
	for (ChildIterator it = list->children.begin(); it != end; ++it)
		(*it)->SetAreaToDrawToRecursive();
	UnlockChildren(list);
}

#pragma code_seg(".text$0099D5F0")
cIGZWin *cGZWin::IsChildKeyEquivalent(uint32_t key, uint32_t modifiers)
{
	cIGZWin *result = NULL;
	cGZWinChildList *list = childList;
	list->lockCount++;
	ChildIterator end = list->children.end();
	for (ChildIterator it = list->children.begin(); it != end; ++it)
	{
		cIGZWin *child = *it;
		if (child->CheckKeyEquivalent(key, modifiers))
		{
			result = child;
			break;
		}
	}
	UnlockChildren(list);
	return result;
}

#pragma code_seg(".text$0099D645")
bool cGZWin::UpdateChildVisibility(bool visible)
{
	bool failed = false;
	cGZWinChildList *list = childList;
	list->lockCount++;
	ChildIterator end = list->children.end();
	for (ChildIterator it = list->children.begin(); it != end; ++it)
	{
		cIGZWin *child = *it;
		if (child->GetFlag(0x10000))
		{
			if (visible)
			{
				if (child->IsVisible())
					failed |= !child->PrivateBuffer(true);
				else
					static_cast<cGZWin *>(child)->UpdateChildVisibility(false);
			}
			else
				failed |= !child->PrivateBuffer(false);
		}
		else
			static_cast<cGZWin *>(child)->UpdateChildVisibility(visible);
		if (visible)
			child->GZWinMoveTo(child->GetL(), child->GetT());
	}
	UnlockChildren(list);
	return !failed;
}

#pragma code_seg(".text$0099D708")
bool cGZWin::EnumChildren(uint32_t iid, EnumChildrenCallback callback, void *context)
{
	if (!callback)
		return false;
	cGZWinChildList *list = childList;
	list->lockCount++;
	ChildIterator end = list->children.end();
	ChildIterator it = list->children.begin();
	if (it == end)
	{
		UnlockChildren(list);
		return false;
	}
	uint32_t failures = 0;
	do
	{
		cIGZWin *child = *it;
		if (iid == 0x22BA0121)
			failures += !callback(this, child->GetID(), child, context);
		else
		{
			void *object;
			if (child->QueryInterface(iid, &object))
			{
				failures += !callback(this, child->GetID(), object, context);
				child->Release();
			}
		}
		++it;
	}
	while (it != end);
	UnlockChildren(list);
	return failures == 0;
}

#pragma code_seg(".text$0099D7C8")
bool cGZWin::SetParam(uint32_t key, cIGZVariant *variant)
{
	ParamMap::iterator it = params.find(key);
	if (it != params.end())
	{
		if (it->second)
			it->second->Release();
		params.erase(it);
	}
	if (variant)
	{
		variant->AddRef();
		params.insert(params.end(), ParamMap::value_type(key, variant));
	}
	return true;
}

#pragma code_seg(".text$0099D832")
bool cGZWin::AddMessageFilter(cIGZWinMessageFilter *filter)
{
	cRZAutoRefCount<cIGZWinMessageFilter> ref(filter);
	filters.push_back(ref);
	return true;
}

#pragma code_seg(".text$0099D865")
bool cGZWin::RemoveMessageFilter(cIGZWinMessageFilter *filter)
{
	cRZAutoRefCount<cIGZWinMessageFilter> ref(filter);
	FilterList::iterator it = std::find(filters.begin(), filters.end(), ref);
	if (it != filters.end())
	{
		if (iteratingFilters)
			pendingFilters.push_back(*it);
		else
			filters.erase(it);
		return true;
	}
	return false;
}

#pragma code_seg(".text$0099DB6B")
uint32_t cGZWin::SetFlag(uint32_t flag, bool value)
{
	if (value)
		flags |= flag;
	else
		flags &= ~flag;
	switch (flag)
	{
	case 1:
		if (GetFlag(0x10000))
			PrivateBuffer(value);
		else
			UpdateChildVisibility(value);
		if (!value && winMgr->GZGetFocus() == this)
			FocusWindow(notificationTarget);
		if (parent)
			parent->InvalidateSelfAndParents();
		flags &= ~0x400000;
		break;
	case 2:
		if (!value)
		{
			if (IsMouseCaptured())
				ReleaseMouse();
			if (winMgr->GZGetFocus() == this)
				FocusWindow(notificationTarget);
		}
		break;
	case 0x20:
		if (value)
			Fade(0, fadeA);
		else
			Fade(0xFF, 0);
		break;
	case 0x10000:
		if (value && IsVisible())
			PrivateBuffer(true);
		else
			PrivateBuffer(false);
		break;
	case 0x20000:
		if (GetFlag(0x10000))
		{
			SetSurfaceEffect(value);
			InvalidateSelfAndParents();
		}
		break;
	case 0x8000000:
		SetBufferToDrawToRecursive();
		SetAreaToDrawToRecursive();
		break;
	}
	return flags;
}

#pragma code_seg(".text$0099DCE4")
void cGZWin::CalcAbsoluteArea()
{
	cRZRect rect = *GetArea();
	for (cIGZWin *win = GetParentWin(); win; win = win->GetParentWin())
		rect.Offset(win->GetL(), win->GetT());
	areaAbsolute = rect;
	cGZWinChildList *list = childList;
	list->lockCount++;
	ChildIterator end = list->children.end();
	for (ChildIterator it = list->children.begin(); it != end; ++it)
		(*it)->CalcAbsoluteArea();
	UnlockChildren(list);
}

#pragma code_seg(".text$0099DD6F")
bool cGZWin::ChildDeleteAll()
{
	bool failed = false;
	for (;;)
	{
		cGZWinChildList *list = childList;
		cIGZWin *child = NULL;
		list->lockCount++;
		if (!list->children.empty())
			child = list->children.front();
		UnlockChildren(list);
		if (!child)
			break;
		failed |= !winMgr->DestroyWindow(child);
	}
	return !failed;
}

#pragma code_seg(".text$0099DDB3")
int32_t cGZWin::GetChildCount()
{
	cGZWinChildList *list = childList;
	list->lockCount++;
	int32_t count = list->children.size();
	UnlockChildren(list);
	return count;
}

#pragma code_seg(".text$0099DDD5")
bool cGZWin::ChildExists(cIGZWin *win)
{
	if (winMgr->IsWindowValid(win))
	{
		cGZWinChildList *list = childList;
		list->lockCount++;
		ChildConstIterator first = list->children.begin();
		ChildConstIterator last = list->children.end();
		bool found = std::find(first, last, win) != last;
		UnlockChildren(list);
		if (found)
			return true;
	}
	return false;
}

#pragma code_seg(".text$0099DE2A")
bool cGZWin::ChildExists(uint32_t id)
{
	bool found = false;
	cGZWinChildList *list = childList;
	list->lockCount++;
	ChildIterator end = list->children.end();
	for (ChildIterator it = list->children.begin(); it != end; ++it)
	{
		if ((*it)->GetID() == id)
		{
			found = true;
			break;
		}
	}
	UnlockChildren(list);
	return found;
}

#pragma code_seg(".text$0099DE74")
cIGZWin *cGZWin::GetChildWindowFromID(uint32_t id)
{
	cIGZWin *result = NULL;
	cGZWinChildList *list = childList;
	list->lockCount++;
	ChildIterator end = list->children.end();
	for (ChildIterator it = list->children.begin(); it != end; ++it)
	{
		cIGZWin *child = *it;
		if (child->GetID() == id)
		{
			result = child;
			break;
		}
	}
	UnlockChildren(list);
	return result;
}

#pragma code_seg(".text$0099DEC4")
cIGZWin *cGZWin::GetChildWindowFromIDRecursive(uint32_t id)
{
	cIGZWin *result = NULL;
	cGZWinChildList *list = childList;
	list->lockCount++;
	ChildIterator end = list->children.end();
	for (ChildIterator it = list->children.begin(); it != end; ++it)
	{
		result = (*it)->GetChildWindowFromIDRecursive(id);
		if (result)
			break;
	}
	UnlockChildren(list);
	if (!result && GetID() == id)
		result = this;
	return result;
}

#pragma code_seg(".text$0099DF28")
cIGZWin *cGZWin::GetChildWindowFromPoint(int32_t x, int32_t z)
{
	cIGZWin *result = NULL;
	cGZWinChildList *list = childList;
	list->lockCount++;
	ChildIterator end = list->children.end();
	for (ChildIterator it = list->children.begin(); it != end; ++it)
	{
		cIGZWin *child = *it;
		if (child->GetFlag(1))
		{
			result = child->GetChildWindowFromPoint(x, z);
			if (result)
				break;
		}
	}
	UnlockChildren(list);
	if (!result && IsPointInWindowScreenCoordinates(x, z))
		result = this;
	return result;
}

#pragma code_seg(".text$0099DFA9")
cIGZWin *cGZWin::GetChildWindowFromCursorPoint(int32_t x, int32_t z)
{
	cIGZWin *result = NULL;
	cGZWinChildList *list = childList;
	list->lockCount++;
	ChildIterator end = list->children.end();
	for (ChildIterator it = list->children.begin(); it != end; ++it)
	{
		cIGZWin *child = *it;
		if (child->GetFlag(1) && !child->GetFlag(0x200000))
		{
			result = child->GetChildWindowFromCursorPoint(x, z);
			if (result)
				break;
		}
	}
	UnlockChildren(list);
	if (!result && IsPointInWindowScreenCoordinates(x, z))
		result = this;
	return result;
}

#pragma code_seg(".text$0099E03E")
bool cGZWin::IsWinInChildChain(cIGZWin *win)
{
	bool found = false;
	cGZWinChildList *list = childList;
	list->lockCount++;
	ChildIterator end = list->children.end();
	for (ChildIterator it = list->children.begin(); it != end; ++it)
	{
		cIGZWin *child = *it;
		if (child == win)
		{
			found = true;
			break;
		}
		found = child->IsWinInChildChain(win);
		if (found)
			break;
	}
	UnlockChildren(list);
	return found;
}

#pragma code_seg(".text$0099E08F")
cGZWinChildList *cGZWin::DetachChildList()
{
	if (childList->lockCount)
	{
		cGZWinChildList *copy = new cGZWinChildList(*childList);
		ChildIterator end = copy->children.end();
		for (ChildIterator it = copy->children.begin(); it != end; ++it)
			(*it)->AddRef();
		childList = copy;
	}
	return childList;
}

#pragma code_seg(".text$0099E0D6")
bool cGZWin::SortChildren(SortChildrenCallback compare, void *context, bool all)
{
	if (!compare)
		compare = CompareIDs;
	cGZWinChildList *list = DetachChildList();
	bool result = false;
	if (list->children.size() >= 2)
	{
		for (;;)
		{
			ChildIterator it = list->children.begin();
			ChildIterator prev;
			cIGZWin *child;
			do
			{
				prev = it;
				++it;
				if (it == list->children.end())
				{
					result = true;
					goto done;
				}
				child = *it;
			}
			while ((!all && child->GetFlag(0x800)) || !compare(child, *prev, context));
			list->children.erase(it);
			for (it = list->children.begin(); it != list->children.end(); ++it)
			{
				if (compare(child, *it, context))
					break;
			}
			list->children.insert(it, child);
		}
	}
done:
	return result;
}

#pragma code_seg(".text$0099E207")
bool cGZWin::AddChild(cIGZWin *win)
{
	if (!winMgr->IsWindowValid(win))
		return false;
	{
		cGZWinChildList *list = childList;
		list->lockCount++;
		ChildConstIterator first = list->children.begin();
		ChildConstIterator last = list->children.end();
		bool found = std::find(first, last, win) != last;
		UnlockChildren(list);
		if (found)
			return false;
	}
	if (!win->SetParentWin(this))
		return false;
	if (!win->Init())
	{
		win->Shutdown();
		win->SetParentWin(NULL);
		return false;
	}
	cGZWinChildList *list = DetachChildList();
	list->children.push_back(win);
	win->AddRef();
	win->CalcAbsoluteArea();
	win->SetBufferToDrawToRecursive();
	return true;
}

#pragma code_seg(".text$0099E2BD")
bool cGZWin::RemoveChild(cIGZWin *win)
{
	bool valid = winMgr->IsWindowValid(win);
	cGZWinChildList *list = DetachChildList();
	ChildIterator it = std::find(list->children.begin(), list->children.end(), win);
	if (it == list->children.end())
		return false;
	if (valid)
	{
		winMgr->CleanUpWindowReferences(win);
		win->SetParentWin(NULL);
		win->Release();
	}
	list->children.erase(it);
	return true;
}

#pragma code_seg(".text$0099E3A8")
bool cGZWin::ChildToFront(cIGZWin *win)
{
	if (!winMgr->IsWindowValid(win))
		return false;
	cGZWinChildList *list = childList;
	list->lockCount++;
	ChildConstIterator last = list->children.end();
	ChildConstIterator it = std::find(ChildConstIterator(list->children.begin()), last, win);
	bool atFront = it == ChildConstIterator(list->children.begin());
	UnlockChildren(list);
	if (it == last)
		return false;
	if (GetParentWin())
		GetParentWin()->ChildToFront(this);
	if (!win->GetFlag(0x800))
		return false;
	if (!atFront)
	{
		cGZWinChildList *list = DetachChildList();
		list->children.remove(win);
		list->children.push_back(win);
	}
	return true;
}

#pragma code_seg(".text$0099E457")
bool cGZWin::ChildToBack(cIGZWin *win)
{
	if (!winMgr->IsWindowValid(win))
		return false;
	if (!ChildExists(win))
		return false;
	if (!win->GetFlag(0x800))
		return false;
	cGZWinChildList *list = DetachChildList();
	list->children.remove(win);
	list->children.push_front(win);
	return true;
}

#pragma code_seg(".text$0099E4B7")
bool cGZWin::ChildStepFront(cIGZWin *win)
{
	if (!winMgr->IsWindowValid(win))
		return false;
	cGZWinChildList *list = DetachChildList();
	bool result = false;
	ChildIterator it = std::find(list->children.begin(), list->children.end(), win);
	if (it != list->children.end())
	{
		if (it != list->children.begin())
		{
			ChildIterator pos = it;
			--pos;
			list->children.splice(pos, list->children, it);
		}
		result = true;
	}
	return result;
}

#pragma code_seg(".text$0099E525")
bool cGZWin::ChildStepBack(cIGZWin *win)
{
	if (!winMgr->IsWindowValid(win))
		return false;
	cGZWinChildList *list = DetachChildList();
	bool result = false;
	ChildIterator it = std::find(list->children.begin(), list->children.end(), win);
	if (it != list->children.end())
	{
		ChildIterator pos = it;
		++pos;
		if (pos != list->children.end())
		{
			++pos;
			list->children.splice(pos, list->children, it);
		}
		result = true;
	}
	return result;
}

#pragma code_seg(".text$0099E594")
bool cGZWin::ChildMoveRelative(cIGZWin *win, cIGZWin *relativeTo, bool above)
{
	if (ChildExists(win) && ChildExists(relativeTo))
	{
		cGZWinChildList *list = DetachChildList();
		ChildIterator it = std::find(list->children.begin(), list->children.end(), win);
		ChildIterator pos = std::find(list->children.begin(), list->children.end(), relativeTo);
		if (!above)
			++pos;
		if (pos != it)
			list->children.splice(pos, list->children, it);
		return true;
	}
	return false;
}

#pragma code_seg(".text$0099EA66")
bool cGZWin::ChildAdd(cIGZWin *win)
{
	return AddChild(win);
}

#pragma code_seg(".text$0099EA6B")
bool cGZWin::ChildRemove(cIGZWin *win)
{
	return RemoveChild(win);
}

#pragma code_seg(".text$0099D2E7")
cGZWinChildList::cGZWinChildList()
	: lockCount(0)
{
}

#pragma code_seg(".text$0099D938")
cGZWin::cGZWin()
	: refCount(0), id(0), areaAbsolute(0, 0, 0, 0), rect24(0, 0, 0, 0),
	  childList(new cGZWinChildList), parent(NULL), notificationTarget(NULL),
	  surface(NULL), member68(NULL), member6C(NULL), dirty(true), suppressPresent(false),
	  cursor(NULL), keyAccelerator(NULL), iteratingFilters(false), fadeA(500), fadeB(500),
	  keyEquivalent(0), unknownA0(0), unknownA4(0), area(0, 0, 0, 0), rectB8(0, 0, 0, 0),
	  flags(0x8903), instanceID(0),
	  fillColor(0)
{
	winMgr = RZGetWinMgr();
	if (winMgr)
	{
		winMgr->AddWindowToValidList(this);
		keyboard = winMgr->GetKeyboard();
	}
}

#pragma code_seg(".text$0099E1A2")
cGZWin::~cGZWin()
{
	ChildDeleteAll();
	Shutdown();
	winMgr->CleanUpWindowReferences(this);
	winMgr->RemoveWindowFromValidList(this);
	delete childList;
}

#pragma code_seg()
