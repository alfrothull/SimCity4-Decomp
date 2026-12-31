#ifndef SC4_CIGZCANVAS_H
#define SC4_CIGZCANVAS_H
// cIGZCanvas (IID 0x66B217A1): 21 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZString;
class cIGZVariant;
struct cRZRect;

class cIGZCanvas : public cIGZUnknown
{
public:
	virtual bool Init(const cRZRect &area) = 0;   // slot 4
	virtual bool Init(uint32_t unknown1, uint32_t width, uint32_t height) = 0;   // slot 3
	virtual bool IsInitialized() = 0;
	virtual bool Shutdown() = 0;
	virtual bool Uninitialize() = 0;
	virtual bool Restore() = 0;
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;
	virtual cRZRect GetArea() const = 0;   // slot 10; 0x0098CAB0 pops 4 bytes, the hidden pointer
	virtual void ShowWindow() = 0;
	virtual void HideWindow() = 0;
	virtual void SetCaption(const cIGZString &caption) = 0;
	virtual void Paint() = 0;
	virtual void ForceFullSystemRedraw() = 0;
	virtual int32_t LastCursorPositionX() = 0;
	virtual int32_t LastCursorPositionY() = 0;
	virtual bool FlushInputMessageQueue() = 0;
	virtual bool PostSystemMessage(cIGZVariant *pVariant) = 0;
	virtual void *GetSystemCanvasIdentifier() = 0;   // slot 20
};

#endif
