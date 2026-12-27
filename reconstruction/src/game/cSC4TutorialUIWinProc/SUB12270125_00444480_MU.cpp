#include <string.h>
#include <string>
#include "cIGZString.h"
#include "cRZAutoRefCount.h"

// (cRZString.h with the converting constructor and the destructor out of line: this function calls both)
class cRZString : public cIGZString, public std::string
{
public:
	cRZString(const cIGZString &src);   // 0x0040AE00
	virtual ~cRZString();               // 0x00414250

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};

struct cS3DVector3_00444480 { float x, y, z; };

// inclusive cell rectangle
struct cCellRect_00444480
{
	int left, top, right, bottom;
	bool Contains(int x, int z) const;   // 0x0043FDE0
};
// 0x00441B20, written after its asm, not byte-verified in this file. Visible here because the binary loads the next field of the task_00444480's rectangle before it stores the
// previous one, so the local copy does not count as escaped when its address is passed to this function
inline bool operator==(const cCellRect_00444480 &a, const cCellRect_00444480 &b)
{
	return a.left == b.left && a.top == b.top && a.right == b.right && a.bottom == b.bottom;
}

class cRZCellMapBool_00444480
{
public:
	virtual ~cRZCellMapBool_00444480() { DestroyData_00444480(); }
	void DestroyData_00444480();   // 0x00441A60
private:
	uint32_t mWidth, mHeight, mWordsPerColumn;
	void **mData;
};
class cSC4CellRegion_00444480
{
public:
	cSC4CellRegion_00444480(const cCellRect_00444480 &cells, bool fill);   // 0x00442640
private:
	cCellRect_00444480 mBounds;
	cRZCellMapBool_00444480 mCells;
};

class cISC4HighlightWindow_00444480 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444480(); virtual void vfn_0x10_00444480(); virtual void vfn_0x14_00444480(); virtual void vfn_0x18_00444480(); virtual void vfn_0x1C_00444480(); virtual void vfn_0x20_00444480();
	virtual void vfn_0x24_00444480(); virtual void vfn_0x28_00444480(); virtual void vfn_0x2C_00444480(); virtual void vfn_0x30_00444480(); virtual void vfn_0x34_00444480(); virtual void vfn_0x38_00444480();
	virtual void vfn_0x3C_00444480(); virtual void vfn_0x40(); virtual void vfn_0x44_00444480(); virtual void vfn_0x48_00444480();
	virtual void GetItemPosition(int item, int *x, int *y);   // +0x4C
	virtual void vfn_0x50_00444480();
	virtual void SetItemHighlight(int item, int duration, int interval);   // +0x54
};
class cISC4Occupant_00444480 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444480(); virtual void vfn_0x10_00444480(); virtual void vfn_0x14_00444480(); virtual void vfn_0x18_00444480(); virtual void vfn_0x1C_00444480();
	virtual void GetPosition(cS3DVector3_00444480 *position);   // +0x20
	virtual void vfn_0x24_00444480(); virtual void vfn_0x28_00444480();
	virtual void GetBoundingCityCells(cCellRect_00444480 *cells);   // +0x2C
};
class cIGZMessage2Standard_00444480 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444480();
	virtual uint32_t GetType();   // +0x10
	virtual void vfn_0x14_00444480(); virtual void vfn_0x18_00444480(); virtual void vfn_0x1C_00444480(); virtual void vfn_0x20_00444480();
	virtual int GetData1();   // +0x24
	virtual cISC4Occupant_00444480 *GetVoid1();   // +0x28
	virtual void vfn_0x2C_00444480(); virtual void vfn_0x30_00444480(); virtual void vfn_0x34_00444480();
	virtual int GetData2();   // +0x38
	virtual const cCellRect_00444480 *GetVoid2();   // +0x3C
	virtual void vfn_0x40(); virtual void vfn_0x44_00444480(); virtual void vfn_0x48_00444480();
	virtual int GetData3();   // +0x4C
	virtual void vfn_0x50_00444480();
	virtual void SetData3(int data);   // +0x54
	virtual void vfn_0x58_00444480(); virtual void vfn_0x5C_00444480(); virtual void vfn_0x60_00444480();
	virtual cISC4HighlightWindow_00444480 *GetVoid4();   // +0x64
	virtual void vfn_0x68_00444480(); virtual void vfn_0x6C_00444480(); virtual void vfn_0x70_00444480(); virtual void vfn_0x74_00444480(); virtual void vfn_0x78_00444480(); virtual void vfn_0x7C_00444480();
	virtual cIGZUnknown *GetIGZUnknown();   // +0x80
};
class cIGZMessageTarget2_00444480 : public cIGZUnknown { public: virtual bool DoMessage(cIGZMessage2Standard_00444480 *message) = 0; };

class cISC4NetworkOccupant_00444480 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444480(); virtual void vfn_0x10_00444480(); virtual void vfn_0x14_00444480(); virtual void vfn_0x18_00444480(); virtual void vfn_0x1C_00444480();
	virtual bool HasNetworkFlag(uint32_t flags);   // +0x20
	virtual void vfn_0x24_00444480(); virtual void vfn_0x28_00444480(); virtual void vfn_0x2C_00444480(); virtual void vfn_0x30_00444480(); virtual void vfn_0x34_00444480(); virtual void vfn_0x38_00444480();
	virtual void vfn_0x3C_00444480(); virtual void vfn_0x40(); virtual void vfn_0x44_00444480(); virtual void vfn_0x48_00444480(); virtual void vfn_0x4C_00444480(); virtual void vfn_0x50_00444480();
	virtual void vfn_0x54_00444480();
	virtual bool IsOfType(int network);   // +0x58
	virtual void vfn_0x5C_00444480(); virtual void vfn_0x60_00444480(); virtual void vfn_0x64_00444480(); virtual void vfn_0x68_00444480(); virtual void vfn_0x6C_00444480(); virtual void vfn_0x70_00444480();
	virtual void vfn_0x74_00444480(); virtual void vfn_0x78_00444480(); virtual void vfn_0x7C_00444480(); virtual void vfn_0x80_00444480(); virtual void vfn_0x84_00444480(); virtual void vfn_0x88_00444480();
	virtual void vfn_0x8C_00444480(); virtual void vfn_0x90_00444480(); virtual void vfn_0x94_00444480(); virtual void vfn_0x98_00444480(); virtual void vfn_0x9C_00444480(); virtual void vfn_0xA0_00444480();
	virtual void vfn_0xA4_00444480(); virtual void vfn_0xA8_00444480(); virtual void vfn_0xAC_00444480(); virtual void vfn_0xB0_00444480(); virtual void vfn_0xB4_00444480(); virtual void vfn_0xB8_00444480();
	virtual bool ConnectsToNeighbor(int edge, int network);   // +0xBC
	virtual void vfn_0xC0_00444480(); virtual void vfn_0xC4_00444480(); virtual void vfn_0xC8_00444480(); virtual void vfn_0xCC_00444480(); virtual void vfn_0xD0_00444480(); virtual void vfn_0xD4_00444480();
	virtual void vfn_0xD8_00444480(); virtual void vfn_0xDC_00444480(); virtual void vfn_0xE0_00444480(); virtual void vfn_0xE4_00444480(); virtual void vfn_0xE8_00444480();
	virtual void GetOccupiedCell(int *x, int *z);   // +0xEC
};
class cISC4PowerLineOccupant_00444480 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444480(); virtual void vfn_0x10_00444480();
	virtual void GetCell(int *x, int *z);   // +0x14
	virtual bool IsPreview();   // +0x18
};
class cISC4PowerPoleOccupant_00444480 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444480(); virtual void vfn_0x10_00444480(); virtual void vfn_0x14_00444480(); virtual void vfn_0x18_00444480(); virtual void vfn_0x1C_00444480();
	virtual void GetCell(int *x, int *z);   // +0x20
	virtual void vfn_0x24_00444480(); virtual void vfn_0x28_00444480(); virtual void vfn_0x2C_00444480(); virtual void vfn_0x30_00444480();
	virtual bool IsPreview();   // +0x34
};
class cISC4BuildingOccupant_00444480 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444480();
	virtual int GetBuildingType();   // +0x10
};
class cISC4Lot_00444480 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444480(); virtual void vfn_0x10_00444480(); virtual void vfn_0x14_00444480(); virtual void vfn_0x18_00444480(); virtual void vfn_0x1C_00444480(); virtual void vfn_0x20_00444480();
	virtual void vfn_0x24_00444480(); virtual void vfn_0x28_00444480(); virtual void vfn_0x2C_00444480(); virtual void vfn_0x30_00444480(); virtual void vfn_0x34_00444480();
	virtual void GetBoundingRect(cCellRect_00444480 *cells);   // +0x38
};

class cSC4TutorialTask_00444480 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444480(); virtual void vfn_0x10_00444480();
	virtual const cCellRect_00444480 *GetCells();   // +0x14
	virtual void vfn_0x18_00444480(); virtual void vfn_0x1C_00444480();
	virtual const cIGZString &GetText();   // +0x20
	virtual const cIGZString &GetHint();   // +0x24
	virtual void vfn_0x28_00444480();
	virtual int GetBuildingType();   // +0x2C
	virtual void vfn_0x30_00444480(); virtual void vfn_0x34_00444480(); virtual void vfn_0x38_00444480();
	virtual void HandleMistake();   // +0x3C
	virtual void vfn_0x40(); virtual void vfn_0x44_00444480();
	virtual int GetCount();   // +0x48
	virtual void vfn_0x4C_00444480();
	virtual int GetTaskType();   // +0x50

	bool MarkCell(int x, int z);   // 0x004404F0
	char pad_0x04[0xF0 - 4];
	bool mFlag_0xF0;
};

class cISC4ResidentialSimulator_00444480 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444480(); virtual void vfn_0x10_00444480(); virtual void vfn_0x14_00444480(); virtual void vfn_0x18_00444480(); virtual void vfn_0x1C_00444480(); virtual void vfn_0x20_00444480();
	virtual void vfn_0x24_00444480(); virtual void vfn_0x28_00444480(); virtual void vfn_0x2C_00444480(); virtual void vfn_0x30_00444480(); virtual void vfn_0x34_00444480(); virtual void vfn_0x38_00444480();
	virtual void vfn_0x3C_00444480();
	virtual int vfn_0x40();   // +0x40
};
extern cISC4ResidentialSimulator_00444480 *gService_00B43DA4_00444480;
class cISC4DisasterManager_00444480 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444480(); virtual void vfn_0x10_00444480(); virtual void vfn_0x14_00444480(); virtual void vfn_0x18_00444480(); virtual void vfn_0x1C_00444480(); virtual void vfn_0x20_00444480();
	virtual void vfn_0x24_00444480();
	virtual uint32_t GetActiveInstanceCount();   // +0x28
};
class cISC4DisasterLayer_00444480 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444480(); virtual void vfn_0x10_00444480(); virtual void vfn_0x14_00444480(); virtual void vfn_0x18_00444480();
	virtual cISC4DisasterManager_00444480 *GetDisasterManager(uint32_t type);   // +0x1C
};
extern cISC4DisasterLayer_00444480 *gService_00B43D3C_00444480;
class cIGZMessageServer2_00444480 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444480(); virtual void vfn_0x10_00444480(); virtual void vfn_0x14_00444480(); virtual void vfn_0x18_00444480();
	virtual void GeneralMessagePostToTarget(cIGZMessage2Standard_00444480 *message, cIGZMessageTarget2_00444480 *target);   // +0x1C
};
extern cIGZMessageServer2_00444480 *gMessageServer2_00444480;   // 0x00B43CCC
struct sMarkerInfo_00444480
{
	char pad_0x00[0x14];
	cS3DVector3_00444480 position;
	char pad_0x20[0x2C - 0x20];
};
class cISC4DispatchManager_00444480 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444480(); virtual void vfn_0x10_00444480(); virtual void vfn_0x14_00444480(); virtual void vfn_0x18_00444480(); virtual void vfn_0x1C_00444480(); virtual void vfn_0x20_00444480();
	virtual void vfn_0x24_00444480();
	virtual void GetDispatchInfo(int marker, sMarkerInfo_00444480 *info);   // +0x28
};
extern cISC4DispatchManager_00444480 *gService_00B43D04_00444480;
class cISC4City_00444480 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444480(); virtual void vfn_0x10_00444480(); virtual void vfn_0x14_00444480(); virtual void vfn_0x18_00444480(); virtual void vfn_0x1C_00444480(); virtual void vfn_0x20_00444480();
	virtual void vfn_0x24_00444480(); virtual void vfn_0x28_00444480(); virtual void vfn_0x2C_00444480(); virtual void vfn_0x30_00444480(); virtual void vfn_0x34_00444480(); virtual void vfn_0x38_00444480();
	virtual void vfn_0x3C_00444480(); virtual void vfn_0x40(); virtual void vfn_0x44_00444480(); virtual void vfn_0x48_00444480(); virtual void vfn_0x4C_00444480(); virtual void vfn_0x50_00444480();
	virtual void vfn_0x54_00444480(); virtual void vfn_0x58_00444480(); virtual void vfn_0x5C_00444480(); virtual void vfn_0x60_00444480(); virtual void vfn_0x64_00444480(); virtual void vfn_0x68_00444480();
	virtual void vfn_0x6C_00444480(); virtual void vfn_0x70_00444480(); virtual void vfn_0x74_00444480(); virtual void vfn_0x78_00444480(); virtual void vfn_0x7C_00444480(); virtual void vfn_0x80_00444480();
	virtual void vfn_0x84_00444480(); virtual void vfn_0x88_00444480(); virtual void vfn_0x8C_00444480(); virtual void vfn_0x90_00444480(); virtual void vfn_0x94_00444480(); virtual void vfn_0x98_00444480();
	virtual void vfn_0x9C_00444480(); virtual void vfn_0xA0_00444480(); virtual void vfn_0xA4_00444480(); virtual void vfn_0xA8_00444480(); virtual void vfn_0xAC_00444480(); virtual void vfn_0xB0_00444480();
	virtual void vfn_0xB4_00444480(); virtual void vfn_0xB8_00444480(); virtual void vfn_0xBC_00444480(); virtual void vfn_0xC0_00444480(); virtual void vfn_0xC4_00444480(); virtual void vfn_0xC8_00444480();
	virtual void vfn_0xCC_00444480(); virtual void vfn_0xD0_00444480(); virtual void vfn_0xD4_00444480(); virtual void vfn_0xD8_00444480(); virtual void vfn_0xDC_00444480(); virtual void vfn_0xE0_00444480();
	virtual void vfn_0xE4_00444480(); virtual void vfn_0xE8_00444480(); virtual void vfn_0xEC_00444480(); virtual void vfn_0xF0_00444480(); virtual void vfn_0xF4_00444480(); virtual void vfn_0xF8_00444480();
	virtual void vfn_0xFC_00444480(); virtual void vfn_0x100_00444480(); virtual void vfn_0x104_00444480(); virtual void vfn_0x108_00444480(); virtual void vfn_0x10C_00444480(); virtual void vfn_0x110_00444480();
	virtual void vfn_0x114_00444480(); virtual void vfn_0x118_00444480(); virtual void vfn_0x11C_00444480(); virtual void vfn_0x120_00444480(); virtual void vfn_0x124_00444480(); virtual void vfn_0x128_00444480();
	virtual void vfn_0x12C_00444480(); virtual void vfn_0x130_00444480(); virtual void vfn_0x134_00444480(); virtual void vfn_0x138_00444480(); virtual void vfn_0x13C_00444480(); virtual void vfn_0x140_00444480();
	virtual void vfn_0x144_00444480(); virtual void vfn_0x148_00444480(); virtual void vfn_0x14C_00444480(); virtual void vfn_0x150_00444480(); virtual void vfn_0x154_00444480(); virtual void vfn_0x158_00444480();
	virtual void vfn_0x15C_00444480(); virtual void vfn_0x160_00444480(); virtual void vfn_0x164_00444480(); virtual void vfn_0x168_00444480(); virtual void vfn_0x16C_00444480(); virtual void vfn_0x170_00444480();
	virtual void vfn_0x174_00444480(); virtual void vfn_0x178_00444480();
	virtual bool PositionToCell(float x, float z, int *cellX, int *cellZ);   // +0x17C
};
extern cISC4City_00444480 *gCity_00444480;   // 0x00B43CEC
class cISC4Demolition_00444480 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444480(); virtual void vfn_0x10_00444480(); virtual void vfn_0x14_00444480();
	virtual void DemolishRegion(int style, const cSC4CellRegion_00444480 *region, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11);   // +0x18
};
extern cISC4Demolition_00444480 *gService_00B43D00_00444480;

class cIGZWinProc_00444480 : public cIGZUnknown { public: virtual bool DoWinProcMessage_00444480(void *window, void *message) = 0; };
class cSC4TutorialUIWinProcBase_00444480 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444480(); virtual void vfn_0x10_00444480(); virtual void vfn_0x14_00444480(); virtual void vfn_0x18_00444480();
	virtual void ShowUIHintsForUsers_00444480();   // +0x1C
	virtual void HandleCatalogView_00444480();   // +0x20
	virtual cSC4TutorialTask_00444480 *GetCurrentTask_00444480();   // +0x24
};
class cSC4TutorialUIWinProcRoot_00444480 : public cSC4TutorialUIWinProcBase_00444480 { protected: uint32_t mRefCount; };
class cSC4TutorialUIWinProc_00444480 : public cSC4TutorialUIWinProcRoot_00444480, public cIGZWinProc_00444480, public cIGZMessageTarget2_00444480
{
public:
	virtual bool DoMessage(cIGZMessage2Standard_00444480 *message);
	void MoveToNextTask_00444480();                                                                      // 0x00443BD0
	void PostTutorialMessage_00444480(int data1, int data2, int data3, void *data4, void *data5);        // 0x00442200
	void HighlightWindow_00444480(cISC4HighlightWindow_00444480 *window);                                         // 0x00442760
	void HighlightArea_00444480(int left, int top, int right, int bottom);                               // 0x00442430
	bool AreCellsInside_00444480(const cCellRect_00444480 *cells, const cCellRect_00444480 *changedCells);                 // 0x00441A10
	void SetHintText_00444480(const cRZString &text);                                                    // 0x00443930
	bool IsRightBuildingPosition_00444480(float x, float z);                                             // 0x00442120
private:
	char pad_0x10[0x2C - 0x10];
	cRZAutoRefCount<cISC4HighlightWindow_00444480> mpHighlightWindow;   // +0x2C
	char pad_0x30[0x3A - 0x30];
	bool mFlag_0x3A;                                           // +0x3A
};

#pragma code_seg(".text$00444480")
bool cSC4TutorialUIWinProc_00444480::DoMessage(cIGZMessage2Standard_00444480 *message)
{
	uint32_t type = message->GetType();
	cRZAutoRefCount<cSC4TutorialTask_00444480> task_00444480(GetCurrentTask_00444480());
	if (task_00444480)
	{
		switch (type)
		{
		case 0x66956816:
			if (task_00444480->GetTaskType() == 13)
			{
				int count = gService_00B43DA4_00444480->vfn_0x40();
				if (count > task_00444480->GetCount())
					MoveToNextTask_00444480();
			}
			break;
		case 0x4C05A5E6:   // posted by PostTutorialMessage_00444480()
			switch (message->GetData1())
			{
			case 1:
				if (mFlag_0x3A && task_00444480->GetTaskType() == 12)
				{
					bool hasItems = false;
					if (gService_00B43D3C_00444480)
					{
						cISC4DisasterManager_00444480 *items = gService_00B43D3C_00444480->GetDisasterManager(0x621CDA33);
						if (items)
							hasItems = items->GetActiveInstanceCount() > 0;
					}
					if (!hasItems)
					{
						mFlag_0x3A = false;
						MoveToNextTask_00444480();
					}
					else
						PostTutorialMessage_00444480(1, 0, 0, 0, 0);
				}
				break;
			case 2:
				ShowUIHintsForUsers_00444480();
				break;
			case 4:
				HighlightWindow_00444480(message->GetVoid4());
				break;
			case 3:
			{
				int delay = message->GetData3();
				if (delay != 0)
				{
					message->SetData3(delay - 1);
					gMessageServer2_00444480->GeneralMessagePostToTarget(message, this);
				}
				else
				{
					int x = 0;
					int y = 0;
					cISC4HighlightWindow_00444480 *window = message->GetVoid4();
					int item = message->GetData2();
					window->GetItemPosition(item, &x, &y);
					window->SetItemHighlight(item, 0x7FFFFFFF, 200);
					mpHighlightWindow = window;
					HighlightArea_00444480(x, y, x, y);
				}
				break;
			}
			}
			break;
		case 0x07699455:
		{
			const cCellRect_00444480 *changedCells = message->GetVoid2();
			int count = message->GetData3();
			if (task_00444480->GetTaskType() == 1 && count > 0)
			{
				const cCellRect_00444480 *taskCells = task_00444480->GetCells();
				if (AreCellsInside_00444480(taskCells, changedCells) && count == task_00444480->GetCount())
					MoveToNextTask_00444480();
				else if (count != 15)
				{
					task_00444480->HandleMistake();
					SetHintText_00444480(task_00444480->GetHint());
				}
			}
			return true;
		}
		case 0x894671F6:
			if (mFlag_0x3A)
			{
				int data1 = message->GetData1();
				message->GetData2();   // read and not used
				if (data1 == 1)
				{
					if (task_00444480->GetTaskType() == 12)
						MoveToNextTask_00444480();
					mFlag_0x3A = false;
				}
			}
			break;
		case 0xE94671EB:
		{
			int data1 = message->GetData1();
			int marker = message->GetData2();
			if (data1 == 1)
			{
				sMarkerInfo_00444480 info;
				gService_00B43D04_00444480->GetDispatchInfo(marker, &info);
				int x = 0;
				int z = 0;
				gCity_00444480->PositionToCell(info.position.x, info.position.z, &x, &z);
				const cCellRect_00444480 *taskCells = task_00444480->GetCells();
				if (taskCells->Contains(x, z))
				{
					mFlag_0x3A = true;
					PostTutorialMessage_00444480(1, 0, 0, 0, 0);
					MoveToNextTask_00444480();
				}
				else
				{
					task_00444480->HandleMistake();
					SetHintText_00444480(task_00444480->GetHint());
				}
			}
			SetHintText_00444480(task_00444480->GetText());
			break;
		}
		case 0xE8BDA2E7:
			if (task_00444480->GetTaskType() == 5)
			{
				cRZAutoRefCount<cIGZUnknown> object(message->GetIGZUnknown());
				cRZAutoRefCount<cISC4Lot_00444480> lot;
				if (object->QueryInterface(0xE818FCED, lot.AsPPVoid()))
				{
					int change = message->GetData2();
					if (lot && change == 6)
					{
						cCellRect_00444480 taskCells = *task_00444480->GetCells();
						cCellRect_00444480 cells;
						lot->GetBoundingRect(&cells);
						if (cells == taskCells)
							MoveToNextTask_00444480();
						else
							SetHintText_00444480(task_00444480->GetHint());
					}
				}
			}
			break;
		case 0x99EF1142:   // an occupant was added
			if (task_00444480->GetTaskType() == 2)
			{
				cISC4Occupant_00444480 *occupant = message->GetVoid1();
				cISC4NetworkOccupant_00444480 *network = 0;
				if (occupant->QueryInterface(0xA821EF94, reinterpret_cast<void **>(&network)) && !network->HasNetworkFlag(0x80000000))
				{
					int networkType = task_00444480->GetCount();
					if (network->IsOfType(networkType) && !network->HasNetworkFlag(0x200000))
					{
						int x = 0;
						int z = 0;
						network->GetOccupiedCell(&x, &z);
						bool isRight = false;
						if (task_00444480->mFlag_0xF0)
						{
							if (network->ConnectsToNeighbor(1, networkType) && network->ConnectsToNeighbor(3, networkType) && task_00444480->MarkCell(x, z))
								isRight = true;
						}
						else if (network->ConnectsToNeighbor(0, networkType) && network->ConnectsToNeighbor(2, networkType) && task_00444480->MarkCell(x, z))
							isRight = true;
						if (isRight)
							MoveToNextTask_00444480();
						else
							SetHintText_00444480(task_00444480->GetHint());
					}
				}
				if (network)
					network->Release();
			}
			else if (task_00444480->GetTaskType() == 17)
			{
				cISC4Occupant_00444480 *occupant = message->GetVoid1();
				cRZAutoRefCount<cISC4PowerLineOccupant_00444480> powerLine;
				cRZAutoRefCount<cISC4PowerPoleOccupant_00444480> powerPole;
				if (occupant->QueryInterface(0xC98F3B24, powerLine.AsPPVoid()) && !powerLine->IsPreview())
				{
					int x = 0;
					int z = 0;
					powerLine->GetCell(&x, &z);
					if (task_00444480->mFlag_0xF0)
					{
						if (task_00444480->MarkCell(x, z))
							MoveToNextTask_00444480();
						else
							SetHintText_00444480(task_00444480->GetHint());
					}
					else
					{
						if (task_00444480->MarkCell(x, z))
							MoveToNextTask_00444480();
						else
							SetHintText_00444480(task_00444480->GetHint());
					}
				}
				else if (occupant->QueryInterface(0xA8C86142, powerPole.AsPPVoid()) && !powerPole->IsPreview())
				{
					int x = 0;
					int z = 0;
					powerPole->GetCell(&x, &z);
					if (task_00444480->mFlag_0xF0)
					{
						if (task_00444480->MarkCell(x, z))
							MoveToNextTask_00444480();
						else
							SetHintText_00444480(task_00444480->GetHint());
					}
					else
					{
						if (task_00444480->MarkCell(x, z))
							MoveToNextTask_00444480();
						else
							SetHintText_00444480(task_00444480->GetHint());
					}
				}
				return true;
			}
			else if (task_00444480->GetTaskType() == 3)
			{
				cISC4Occupant_00444480 *occupant = message->GetVoid1();
				int buildingType = task_00444480->GetBuildingType();
				cRZAutoRefCount<cISC4BuildingOccupant_00444480> building;
				if (occupant->QueryInterface(0x87DDA3A9, building.AsPPVoid()) && building->GetBuildingType() == buildingType)
				{
					cS3DVector3_00444480 position;
					occupant->GetPosition(&position);
					if (IsRightBuildingPosition_00444480(position.x, position.z))
						MoveToNextTask_00444480();
					else
					{
						cCellRect_00444480 cells;
						occupant->GetBoundingCityCells(&cells);
						cSC4CellRegion_00444480 wrongCells_00444480(cells, true);
						gService_00B43D00_00444480->DemolishRegion(1, &wrongCells_00444480, 0, 1, 0, 0, 0, 0, 0, 0, 0);
						SetHintText_00444480(task_00444480->GetHint());
					}
				}
			}
			break;
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// improves: 00444480
// submitted: noratheexplora; model Claude Opus 5.6
