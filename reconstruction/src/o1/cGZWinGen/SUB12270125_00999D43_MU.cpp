// flags: o1
// cGZWinGen_00999D43::on_layout: asks the message target for the limits of the inner area (message 0xA2BF8AD2) and resizes the
// window when they change its size; otherwise the target is told about the inner area (0xA2BF8AD3).
#include <climits>
#include "gzcom.h"

struct cRZRect
{
	cRZRect() {}
	cRZRect(int32_t l, int32_t t, int32_t r, int32_t b) : left(l), top(t), right(r), bottom(b) {}
	int32_t Width() const { return right - left; }
	int32_t Height() const { return bottom - top; }
	void SetWidth_00999D43(int32_t width) { right = left + width; }
	void SetHeight_00999D43(int32_t height) { bottom = top + height; }

	int32_t left, top, right, bottom;
};

struct cGZMessage
{
	uint32_t type;
	void *data1;
	uint32_t data2, data3;
};

class cIGZWin;
class cIGZWinMessageTarget_00999D43 : public cIGZUnknown
{
public:
	virtual bool DoWinMessage(cIGZWin *window, cGZMessage &message) = 0;                     // +0x0c
	virtual bool DoWinMsg(cIGZWin *window, uint32_t type, void *data1, uint32_t data2, uint32_t data3) = 0;   // +0x10
};

class cIGZWin : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00999D43();
	virtual void vfn_0x10_00999D43();
	virtual void vfn_0x14_00999D43();
	virtual void vfn_0x18_00999D43();
	virtual void vfn_0x1c_00999D43();
	virtual void vfn_0x20_00999D43();
	virtual void vfn_0x24_00999D43();
	virtual void vfn_0x28_00999D43();
	virtual void vfn_0x2c_00999D43();
	virtual void vfn_0x30_00999D43();
	virtual void vfn_0x34_00999D43();
	virtual void vfn_0x38_00999D43();
	virtual void vfn_0x3c_00999D43();
	virtual void vfn_0x40_00999D43();
	virtual void vfn_0x44_00999D43();
	virtual void vfn_0x48_00999D43();
	virtual void vfn_0x4c_00999D43();
	virtual void vfn_0x50_00999D43();
	virtual void vfn_0x54_00999D43();
	virtual void vfn_0x58_00999D43();
	virtual void vfn_0x5c_00999D43();
	virtual void vfn_0x60_00999D43();
	virtual void vfn_0x64_00999D43();
	virtual void vfn_0x68_00999D43();
	virtual void vfn_0x6c_00999D43();
	virtual void vfn_0x70_00999D43();
	virtual void vfn_0x74_00999D43();
	virtual void vfn_0x78_00999D43();
	virtual void vfn_0x7c_00999D43();
	virtual void vfn_0x80_00999D43();
	virtual void vfn_0x84_00999D43();
	virtual void vfn_0x88_00999D43();
	virtual void vfn_0x8c_00999D43();
	virtual void vfn_0x90_00999D43();
	virtual void vfn_0x94_00999D43();
	virtual void vfn_0x98_00999D43();
	virtual void vfn_0x9c_00999D43();
	virtual void vfn_0xa0_00999D43();
	virtual int32_t GetW();   // 0xa4
	virtual int32_t GetH();   // 0xa8
	virtual void vfn_0xac_00999D43();
	virtual void vfn_0xb0_00999D43();
	virtual void vfn_0xb4_00999D43();
	virtual void vfn_0xb8_00999D43();
	virtual void vfn_0xbc_00999D43();
	virtual uint32_t GetArea();   // 0xc0
	virtual void vfn_0xc4_00999D43();
	virtual void vfn_0xc8_00999D43();
	virtual void vfn_0xcc_00999D43();
	virtual void vfn_0xd0_00999D43();
	virtual void SetSize(int32_t width, int32_t height);   // 0xd4
	virtual void vfn_0xd8_00999D43();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0xdc
};
class cGZWin : public cIGZWin
{
public:
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x0099C837
	uint8_t pad_0x04[0xe8 - 4];   // TODO(layout): the members of cGZWin and the first ones of cGZWinGen_00999D43
};

class cGZWinGen_00999D43 : public cGZWin
{
public:
	bool on_layout();

private:
	bool GetOuterArea_00999D43(const cRZRect *inner, cRZRect *outer);            // 0x009992AE

	uint8_t pad_0xe8[0xfc - 0xe8];
	cRZRect innerArea;                      // +0xfc
	cIGZWinMessageTarget_00999D43 *messageTarget;    // +0x10c
};

#pragma code_seg(".text$00999D43")
bool cGZWinGen_00999D43::on_layout()
{
	if (messageTarget)
	{
		cRZRect inner = innerArea;
		cRZRect limits(0, 0, INT_MAX, INT_MAX);
		cGZMessage message = { 0xa2bf8ad2, &limits, reinterpret_cast<uint32_t>(&inner), 0 };
		if (messageTarget->DoWinMessage(this, message)
			|| (messageTarget && messageTarget->DoWinMsg(this, message.type, message.data1, message.data2, 0)))
		{
			if (inner.Width() < limits.left)
				inner.right = inner.left + limits.left;
			else if (inner.Width() > limits.right)
				inner.right = inner.left + limits.right;
			if (inner.Height() < limits.top)
				inner.bottom = inner.top + limits.top;
			else if (inner.Height() > limits.bottom)
				inner.bottom = inner.top + limits.bottom;
			cRZRect outer;
			GetOuterArea_00999D43(&inner, &outer);
			int32_t width = outer.Width();
			int32_t height = outer.Height();
			if (width != GetW() || height != GetH())
			{
				SetSize(width, height);
				return true;
			}
		}
		cGZMessage layoutMessage = { 0xa2bf8ad3, &innerArea, 0, 0 };
		layoutMessage.data2 = GetArea();
		if (!messageTarget->DoWinMessage(this, layoutMessage) && messageTarget)
			messageTarget->DoWinMsg(this, layoutMessage.type, layoutMessage.data1, layoutMessage.data2, layoutMessage.data3);
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// improves: 00999D43
// submitted: noratheexplora; model Claude Opus 5.6
