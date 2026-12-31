// cSC4WinCatalogView_0079AA70::GZPaint: draws the visible icons of the building catalogue column under each other. Every icon
// image holds four frames side by side: disabled, normal, selected and highlighted (under the pointer or flashing).
#include <vector>
#include "cRZRect.h"
#include "cIGZBuffer.h"
#include "cIGZLanguageManager.h"

#define SLOT_0079AA70(n) virtual void vfn_0x##n();   // slots are named after their vtable offset
#define SLOT4_0079AA70(n) SLOT_0079AA70(n##0) SLOT_0079AA70(n##4) SLOT_0079AA70(n##8) SLOT_0079AA70(n##c)

class cISC4CatalogItem_0079AA70   // slot names from the class tables (vtable 0x00AB6FE4)
{
public:
	SLOT4_0079AA70(0) SLOT_0079AA70(10) SLOT_0079AA70(14)
	virtual cIGZBuffer *GetIcon() const;                    // +0x18
	SLOT_0079AA70(1c) SLOT_0079AA70(20)
	virtual bool GetEnabled() const;                        // +0x24
};

class cIGZLanguageUtility;
class cIGZGraphicSystem;
cIGZLanguageManager *RZGetLanguageManager_0079AA70();   // 0x00913D7A
cIGZGraphicSystem *RZGetGraphicSystem();       // 0x00913C1A

class cISC4WinCatalogView_0079AA70 { public: SLOT_0079AA70(0) };
class cGZWin
{
public:
	SLOT4_0079AA70(0) SLOT4_0079AA70(1) SLOT4_0079AA70(2) SLOT4_0079AA70(3) SLOT4_0079AA70(4) SLOT4_0079AA70(5) SLOT4_0079AA70(6) SLOT4_0079AA70(7) SLOT4_0079AA70(8) SLOT4_0079AA70(9) SLOT4_0079AA70(a) SLOT4_0079AA70(b) SLOT4_0079AA70(c) SLOT4_0079AA70(d) SLOT4_0079AA70(e) SLOT4_0079AA70(f)
	SLOT4_0079AA70(10) SLOT4_0079AA70(11) SLOT4_0079AA70(12) SLOT4_0079AA70(13) SLOT4_0079AA70(14) SLOT4_0079AA70(15)
	virtual bool GZPaint();                     // +0x160

	char pad_0x04[0x24 - 0x04];
	int mLeft;                                  // +0x24
	int mTop;                                   // +0x28
	char pad_0x2c[0x68 - 0x2c];
	cIGZBuffer *mCanvas;                        // +0x68
	char pad_0x6c[0xa8 - 0x6c];
	cRZRect mArea;                              // +0xa8
	char pad_0xb8[0xd8 - 0xb8];
};

// The window is the second base, so the function gets the address of that base; offsets count from there.
class cSC4WinCatalogView_0079AA70 : public cISC4WinCatalogView_0079AA70, public cGZWin
{
public:
	virtual bool GZPaint();

private:
	// The same quotient stands in the matched 0x0079A8A0 and 0x0079A660, which stay exact with this member. Written out
	// in GZPaint it changes the load order in the step of y (0.016).
	int VisibleItemCount_0079AA70() const { return (mArea.bottom - mArea.top + mIconGap) / (mIconHeight + mIconGap); }

	std::vector<cISC4CatalogItem_0079AA70 *> mItems;         // +0xd8
	int mItemCount;                             // +0xe4
	int mFirstVisible;                          // +0xe8
	int mHighlightedIndex;                      // +0xec, set by SetHighlightedItem (0x0079B850)
	int mSelectedIndex;                         // +0xf0
	int mIconWidth;                             // +0xf4
	int mIconHeight;                            // +0xf8
	int mIconGap;                               // +0xfc
	char pad_0x100[0x134 - 0x100];
	unsigned int mFlashCount;                   // +0x134, set by FlashItemByID (0x0079A510), counted down in DoMessage
	int mFlashIndex;                            // +0x138
};

#pragma code_seg(".text$0079AA70")
bool cSC4WinCatalogView_0079AA70::GZPaint()
{
	unsigned int visibleCount = VisibleItemCount_0079AA70();
	int y = mTop;
	RZGetLanguageManager_0079AA70()->GetLanguageUtility(0);
	RZGetGraphicSystem();
	for (unsigned int i = 0; i < visibleCount; ++i)
	{
		int index = mFirstVisible + i;
		if (index >= mItemCount)
			break;
		cISC4CatalogItem_0079AA70 *item = mItems[index];
		cIGZBuffer *image = item->GetIcon();
		if (image)
		{
			int frameX = 0;
			if (item->GetEnabled())
			{
				if (index == mHighlightedIndex)
					frameX = mIconWidth * 3;
				else if (index == mFlashIndex && (mFlashCount & 1))
					frameX = mIconWidth * 3;
				else if (index == mSelectedIndex)
					frameX = mIconWidth * 2;
				else
					frameX = mIconWidth;
			}
			cRZRect source;
			source.left = frameX;
			source.top = 0;
			source.right = source.left + mIconWidth;
			source.bottom = source.top + mIconHeight;
			cRZRect target;
			target.left = mLeft;
			target.top = y;
			target.right = target.left + mIconWidth;
			target.bottom = target.top + mIconHeight;
			if (mCanvas->Lock(0x8010))
			{
				mCanvas->Blt(image, source, target, 0);
				mCanvas->Unlock(0x8010);
			}
			y += mIconHeight + mIconGap;
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
