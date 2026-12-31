// cSC4WinSnapshotAlbum_007BAD30::on_shutdown (007BAD30)
#include <list>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZWin.h"

// cRZAutoRefCount.h with the old pointer taken inside the test of operator=: the original compares the raw
// pointers, then stores the new one to its slot and releases the old one from the register it was compared in.

class cIGZCanvasInput_007BAD30
{
public:
	virtual void vfn_0x00_007BAD30();
	virtual void vfn_0x04_007BAD30();
	virtual void vfn_0x08_007BAD30();
	virtual void vfn_0x0c_007BAD30();
	virtual void vfn_0x10_007BAD30();
	virtual void vfn_0x14_007BAD30();
	virtual void Pop(cIGZWin *window);   // 0x18
};
extern cIGZCanvasInput_007BAD30 *DAT_00b43ce0_007BAD30;

class cSC4WinSnapshotAlbum_007BAD30
{
public:
	virtual void vfn_0x00_007BAD30();
	bool on_shutdown(int);

private:
	uint32_t field_0x04;
	bool mbInitialized;
	cIGZWin *mWindow;               // +0x0c
	cIGZUnknown *field_0x10, *field_0x14, *field_0x18, *field_0x1c, *field_0x20, *field_0x24;
	cIGZUnknown *field_0x28, *field_0x2c, *field_0x30, *field_0x34, *field_0x38;
	uint8_t pad_0x3c[0x18];
	std::vector<cRZString> field_0x54;
	uint8_t pad_0x60[0x14];
	std::list<cRZString> field_0x74;
};

template <class T> inline void ReleaseAndClear_007BAD30(T *&object)
{
	if (object)
	{
		object->Release();
		object = 0;
	}
}

#pragma code_seg(".text$007BAD30")
bool cSC4WinSnapshotAlbum_007BAD30::on_shutdown(int)
{
	if (mbInitialized)
	{
		mbInitialized = false;
		field_0x74.clear();
		field_0x54.clear();
		cRZAutoRefCount<cIGZWin> window(mWindow->GetChildWindowFromIDRecursive(0x0a8cd3ff));
		DAT_00b43ce0_007BAD30->Pop(window);
		window = mWindow->GetChildWindowFromIDRecursive(0x0a8cd3ef);
		DAT_00b43ce0_007BAD30->Pop(window);
		ReleaseAndClear_007BAD30(mWindow);
		ReleaseAndClear_007BAD30(field_0x10);
		ReleaseAndClear_007BAD30(field_0x14);
		ReleaseAndClear_007BAD30(field_0x18);
		ReleaseAndClear_007BAD30(field_0x1c);
		ReleaseAndClear_007BAD30(field_0x20);
		ReleaseAndClear_007BAD30(field_0x24);
		ReleaseAndClear_007BAD30(field_0x28);
		ReleaseAndClear_007BAD30(field_0x2c);
		ReleaseAndClear_007BAD30(field_0x30);
		ReleaseAndClear_007BAD30(field_0x34);
		ReleaseAndClear_007BAD30(field_0x38);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
