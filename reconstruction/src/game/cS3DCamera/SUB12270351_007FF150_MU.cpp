#include "cS3DVector2.h"

struct RectF_007FF150 { float left, top, right, bottom; };

struct cS3DCamera_007FF150
{
	char pad_0x0[8];
	cS3DVector2 viewSize;   // +0x08
	char pad_0x10[4];
	bool flag14;   // +0x14
	char pad_0x15[3];
	RectF_007FF150 viewport;   // +0x18
	char pad_0x28[0x17c - 0x28];
	int changeCount;   // +0x17C

	// Two inline setters that each count one change: the original adds 2 and reads both arguments a second time.
	void SetViewSize_007FF150(float width, float height)
	{
		viewSize.x = width;
		viewSize.y = height;
		++changeCount;
	}
	void SetViewportRect_007FF150(float left, float top, float right, float bottom)
	{
		viewport.left = left;
		viewport.top = top;
		viewport.right = right;
		viewport.bottom = bottom;
		flag14 = false;
		++changeCount;
	}
	void SetViewport(float width, float height);
};

#pragma code_seg(".text$007FF150")
void cS3DCamera_007FF150::SetViewport(float width, float height)
{
	SetViewSize_007FF150(width, height);
	SetViewportRect_007FF150(0.0f, 0.0f, width, height);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
