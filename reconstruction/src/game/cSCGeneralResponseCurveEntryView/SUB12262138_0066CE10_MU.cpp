#include <math.h>
#include <vector>
#include <algorithm>
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"
#include "cRZVariant.h"
#include "cIGZWin.h"
#include "cIGZWinTextEdit.h"

class cGZWin : public cIGZWin
{
public:
	bool IsInitialized();   // 0x0099BC31
	virtual bool Init();    // 0x0099C2C3
private:
	uint8_t pad_0x04[0xd8 - 4];
};

// the edit window (iid 0x231A1C57), as in the integrated 0x0066DF60
class cISCPropertyEntryView_0066CE10
{
public:
	virtual void vfn_0x00_0066CE10();
	virtual void vfn_0x04_0066CE10();
	virtual void vfn_0x08_0066CE10();
	virtual void vfn_0x0c_0066CE10();
	virtual void vfn_0x10_0066CE10();
	virtual void vfn_0x14_0066CE10();
	virtual void vfn_0x18_0066CE10();
	virtual void GetValue(cRZVariant *value);   // 0x1c
};
struct cCurvePoint_0066CE10 { float x, y; };

class cSCGeneralResponseCurveEntryView_0066CE10 : public cGZWin, public cISCPropertyEntryView_0066CE10
{
public:
	virtual bool Init();
	bool DoButtonPress(int id);
	void SetCurrentPoint_0066CE10(float x, float y);   // 0x0066C060
	void UpdateCurveDisplay_0066CE10();                // 0x0066C180
private:
	cRZVariant mValue;                // +0xdc
	uint32_t mTextColor;              // +0xf0
	uint32_t field_0xf4;
	uint32_t field_0xf8;
	uint32_t mPropertyID;             // +0xfc
	uint32_t field_0x100;
	std::vector<cCurvePoint_0066CE10> mPoints; // +0x104
};

double RZStringToDoubleA_0066CE10(const char *text);   // 0x0090FC5B

// child window ids
enum
{
	kAddUpdateButton = 0x26c10a3b,
	kDeleteButton = 0x26c10a3c,
	kInputEdit = 0x26c10a3e,
	kOutputEdit = 0x26c10a3f,
	kPreviousButton = 0x26c10a40,
	kNextButton = 0x26c10a41
};

#pragma code_seg(".text$0066CE10")
bool cSCGeneralResponseCurveEntryView_0066CE10::DoButtonPress(int id)
{
	cRZString text;
	cIGZWinTextEdit *edit;
	if (id == kAddUpdateButton)
	{
		cIGZWin *win = GetChildWindowFromID(kInputEdit);
		if (win)
		{
			win->QueryInterface(0x231a1c57, (void **)&edit);
			edit->GetText(text);
			edit->Release();
			float x = (float)RZStringToDoubleA_0066CE10(text.c_str());
			win = GetChildWindowFromID(kOutputEdit);
			if (win)
			{
				win->QueryInterface(0x231a1c57, (void **)&edit);
				edit->GetText(text);
				edit->Release();
			}
			cCurvePoint_0066CE10 point;
			point.x = x;
			point.y = (float)RZStringToDoubleA_0066CE10(text.c_str());
			if (mPoints.size() == 0)
			{
				mPoints.push_back(point);
				UpdateCurveDisplay_0066CE10();
				return true;
			}
			// the points are kept in order of x
			for (std::vector<cCurvePoint_0066CE10>::iterator it = mPoints.begin(), last = mPoints.end(); it != last; ++it)
			{
				if (fabs(it->x - x) < 1e-05)
				{
					it->y = point.y;
					UpdateCurveDisplay_0066CE10();
					return true;
				}
				if (it->x > x)
				{
					mPoints.insert(it, point);
					UpdateCurveDisplay_0066CE10();
					return true;
				}
			}
			mPoints.push_back(point);
			UpdateCurveDisplay_0066CE10();
			return true;
		}
	}
	else if (id == kDeleteButton)
	{
		cIGZWin *win = GetChildWindowFromID(kInputEdit);
		if (win)
		{
			win->QueryInterface(0x231a1c57, (void **)&edit);
			edit->GetText(text);
			edit->Release();
			float x = (float)RZStringToDoubleA_0066CE10(text.c_str());
			for (std::vector<cCurvePoint_0066CE10>::iterator it = mPoints.begin(), last = mPoints.end(); it != last; ++it)
			{
				if (fabs(it->x - x) < 1e-05)
				{
					it = mPoints.erase(it);
					UpdateCurveDisplay_0066CE10();
					if (!mPoints.empty())
					{
						if (it == mPoints.end())
							--it;
						SetCurrentPoint_0066CE10(it->x, it->y);
					}
					return true;
				}
			}
		}
	}
	else if (id == kPreviousButton || id == kNextButton)
	{
		cIGZWin *win = GetChildWindowFromID(kInputEdit);
		if (win)
		{
			win->QueryInterface(0x231a1c57, (void **)&edit);
			edit->GetText(text);
			edit->Release();
			float x = (float)RZStringToDoubleA_0066CE10(text.c_str());
			int index = -1;
			int count = mPoints.size();
			for (int i = 0; i < count; i++)
			{
				if (fabs(mPoints[i].x - x) < 1e-05)
				{
					// the neighbouring point, wrapping around at both ends
					if (id == kPreviousButton)
						index = i == 0 ? count - 1 : i - 1;
					else
						index = i == count - 1 ? 0 : i + 1;
					break;
				}
			}
			if (index != -1)
			{
				SetCurrentPoint_0066CE10(mPoints[index].x, mPoints[index].y);
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
