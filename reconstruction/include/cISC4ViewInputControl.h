#ifndef SC4_CISC4VIEWINPUTCONTROL_H
#define SC4_CISC4VIEWINPUTCONTROL_H
// cISC4ViewInputControl (IID 0xC6BB8345): 26 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZCursor;
class cIGZWin;

class cISC4ViewInputControl : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual uint32_t GetID() = 0;
	virtual void SetID(uint32_t id) = 0;
	virtual cIGZCursor *GetCursor() = 0;
	virtual void SetCursor(cIGZCursor *pIGZCursor) = 0;   // slot 9
	virtual void SetCursor(uint32_t cursorID) = 0;   // slot 8
	virtual void SetWindow(cIGZWin *pWin) = 0;   // slot 10
	virtual bool IsSelfScrollingView() = 0;
	virtual bool ShouldStack() = 0;
	virtual bool OnCharacter(char value) = 0;
	virtual bool OnKeyDown(int32_t vkCode, uint32_t modifiers) = 0;
	virtual bool OnKeyUp(int32_t vkCode, uint32_t modifiers) = 0;
	virtual bool OnMouseDownL(int32_t x, int32_t z, uint32_t modifiers) = 0;
	virtual bool OnMouseDownR(int32_t x, int32_t z, uint32_t modifiers) = 0;
	virtual bool OnMouseUpL(int32_t x, int32_t z, uint32_t modifiers) = 0;
	virtual bool OnMouseUpR(int32_t x, int32_t z, uint32_t modifiers) = 0;
	virtual bool OnMouseMove(int32_t x, int32_t z, uint32_t modifiers) = 0;   // slot 20
	virtual bool OnMouseWheel(int32_t x, int32_t z, uint32_t modifiers, int32_t wheelDelta) = 0;
	virtual bool OnMouseExit() = 0;
	virtual void Activate() = 0;
	virtual void Deactivate() = 0;
	virtual bool AmCapturing() = 0;
};

#endif
