#include <stddef.h>
#include <string>
#include "gzcom.h"

// codegen-only: novtable, the string constructors here store only the cRZString vtable
class __declspec(novtable) cIGZUnknownNV
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};
class __declspec(novtable) cIGZString : public cIGZUnknownNV
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString &operator=(const cIGZString &other) = 0;
	virtual void Copy(const cIGZString &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Append(const cIGZString &src) = 0;
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual void Sprintf(const char *format, ...) = 0;
};


// codegen-only: copy of the cRZString model whose default constructor and destructor are forced inline
// (tested: with the header itself cl calls both for some of the strings)
class cRZString : public cIGZString, public std::string
{
public:
	__forceinline cRZString() : refCount(0) {}
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	__forceinline virtual ~cRZString() {}

	void MakeLower();
	cRZString *Assign(const cRZString &src);   // 0x00424380 (out-of-line operator=)
	cRZString Mid(uint32_t position, uint32_t count) const;   // 0x0090EA57
	bool BeginsWith(const char *prefix, uint32_t length);   // 0x0090E443
	cRZString SplitToken(const char *delimiters);   // 0x0090E98C (d16)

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


// Virtual slots without a known role are named after their vtable offset.
#define SLOT_00437D10(n) virtual void vfn_0x##n();
#define SLOT4_00437D10(n) SLOT_00437D10(n##0) SLOT_00437D10(n##4) SLOT_00437D10(n##8) SLOT_00437D10(n##c)

struct cS3DVector3_00437D10
{
	float x, y, z;
	cS3DVector3_00437D10() {}
};
struct cRZPoint
{
	int x, y;
	cRZPoint(int x_, int y_) : x(x_), y(y_) {}
};
struct cRZRect
{
	int left, top, right, bottom;
	cRZRect(int left_, int top_, int right_, int bottom_) : left(left_), top(top_), right(right_), bottom(bottom_) {}
};
struct cGZPersistResourceKey
{
	uint32_t type, group, instance;
	cGZPersistResourceKey(uint32_t type_, uint32_t group_, uint32_t instance_) : type(type_), group(group_), instance(instance_) {}
};

// reference-counted interface pointer
template <class T> class cAutoRef_00437D10
{
public:
	cAutoRef_00437D10() : p(0) {}
	~cAutoRef_00437D10() { if (p) p->Release(); }
	// 0x5447B0
	cAutoRef_00437D10 &operator=(T *object)
	{
		T *old = p;
		if (object != old)
		{
			if (object)
				object->AddRef();
			p = object;
			if (old)
				old->Release();
		}
		return *this;
	}
	// codegen-only: forced (tested: as a plain inline function cl leaves it a call here)
	__forceinline cAutoRef_00437D10 &operator=(const cAutoRef_00437D10 &other)
	{
		if (&other != this)
		{
			T *object = other.p;
			T *old = p;
			if (object != old)
			{
				if (object)
					object->AddRef();
				p = object;
				if (old)
					old->Release();
			}
		}
		return *this;
	}
	// codegen-only: forced (tested: as a plain inline function cl leaves it a call here)
	__forceinline void Clear()
	{
		if (p)
		{
			T *old = p;
			p = 0;
			old->Release();
		}
	}
	void **AsPPVoid() { Clear(); return reinterpret_cast<void **>(&p); }
	T *operator->() const { return p; }
	operator T *() const { return p; }
	T *p;
};

class cIGZWin
{
public:
	SLOT4_00437D10(0) SLOT4_00437D10(1) SLOT4_00437D10(2) SLOT_00437D10(30) SLOT_00437D10(34)
	virtual void ChildAdd(cIGZWin *window);                // +0x38
	SLOT_00437D10(3c) SLOT4_00437D10(4) SLOT4_00437D10(5) SLOT4_00437D10(6) SLOT4_00437D10(7) SLOT4_00437D10(8) SLOT4_00437D10(9) SLOT4_00437D10(a) SLOT4_00437D10(b) SLOT4_00437D10(c) SLOT4_00437D10(d)
	virtual void GZWinMoveTo(int x, int y);               // +0xe0
	SLOT_00437D10(e4) SLOT_00437D10(e8) SLOT_00437D10(ec) SLOT4_00437D10(f) SLOT4_00437D10(10) SLOT_00437D10(110)
	virtual void ShowWindow();                             // +0x114
	virtual void HideWindow();                             // +0x118
};
class cIGZWinOwner_00437D10                                   // window implementation with an embedded cIGZWin
{
public:
	SLOT_00437D10(0) SLOT_00437D10(4) SLOT_00437D10(8)
	virtual cIGZWin *AsWin();                        // +0x0c
};
extern cIGZWin *gMainWindow_00437D10;                      // 0xB43DC8
// (the original reads the global once, before the AsWin() call)
inline cIGZWin *GetMainWindow() { return gMainWindow_00437D10; }

class cSC4WinCalloutBox_00437D10 : public cIGZUnknown
{
public:
	cSC4WinCalloutBox_00437D10();                             // 0x799DD0
	void *operator new(size_t size);                 // 0x5E55E0
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZWin *AsWin();                                                   // +0x0c
	virtual void SetIcon(void *image, int width, int height);                   // +0x10
	SLOT_00437D10(14)
	virtual void SetTitle(const cIGZString &title);                             // +0x18
	SLOT_00437D10(1c)
	virtual void SetText(const cIGZString &text);                               // +0x20
	SLOT_00437D10(24)
	virtual void vfn_0x28(uint32_t id);
	virtual void vfn_0x2c(uint32_t id);
	virtual void vfn_0x30(int value);
	SLOT_00437D10(34)
	virtual void SetGauge(void *image, int count, float fraction);              // +0x38
	virtual void PointAt(const cRZPoint &point);                                // +0x3c
	SLOT_00437D10(40)
	virtual void SetPointerArea(const cRZRect &area);                           // +0x44
	char pad_0x04[0x1b0];
};

class cISC4PickedOccupant_00437D10 : public cIGZUnknown
{
public:
	SLOT_00437D10(c) SLOT_00437D10(10) SLOT_00437D10(14) SLOT_00437D10(18)
	virtual uint32_t GetType();                      // +0x1c
	virtual void GetPosition(cS3DVector3_00437D10 &position); // +0x20
};
class cOccupant_00437D10 : public cIGZUnknown
{
public:
	SLOT_00437D10(c) SLOT4_00437D10(1)
	virtual void GetPosition(cS3DVector3_00437D10 &position); // +0x20
	SLOT_00437D10(24) SLOT_00437D10(28) SLOT_00437D10(2c) SLOT4_00437D10(3)
	virtual int GetHighlight();                      // +0x40
	virtual void SetHighlight(int highlight, int arg2);   // +0x44
};
struct cCondition_00437D10
{
	float value;
	bool AtLeast(const float &limit) const;          // 0x437AD0
};
class cISC4BuildingOccupant_00437D10 : public cIGZUnknown     // iid 0x87DDA3A9
{
public:
	virtual cOccupant_00437D10 *AsOccupant();                 // +0x0c
	SLOT4_00437D10(1) SLOT_00437D10(20)
	virtual const cCondition_00437D10 &vfn_0x24();
	SLOT_00437D10(28)
	virtual const int &vfn_0x2c();
	SLOT4_00437D10(3) SLOT_00437D10(40) SLOT_00437D10(44) SLOT_00437D10(48)
	virtual void GetName(cIGZString &name);          // +0x4c
};
class cISC4Lot_00437D10 : public cIGZUnknown
{
public:
	SLOT_00437D10(c) SLOT4_00437D10(1) SLOT4_00437D10(2) SLOT4_00437D10(3) SLOT4_00437D10(4) SLOT4_00437D10(5) SLOT4_00437D10(6) SLOT4_00437D10(7) SLOT_00437D10(80)
	virtual int vfn_0x84();
	SLOT_00437D10(88)
	virtual int vfn_0x8c_00437D10();
	SLOT4_00437D10(9) SLOT_00437D10(a0)
	virtual int vfn_0xa4();
	SLOT_00437D10(a8) SLOT_00437D10(ac) SLOT4_00437D10(b) SLOT4_00437D10(c) SLOT4_00437D10(d) SLOT4_00437D10(e) SLOT_00437D10(f0) SLOT_00437D10(f4) SLOT_00437D10(f8)
	virtual float vfn_0xfc_00437D10(int kind);
};
class cISC4LotManager_00437D10
{
public:
	SLOT4_00437D10(0) SLOT_00437D10(10)
	virtual cISC4Lot_00437D10 *GetLot_00437D10(const cS3DVector3_00437D10 &position);     // +0x14
	SLOT_00437D10(18) SLOT_00437D10(1c) SLOT4_00437D10(2) SLOT_00437D10(30) SLOT_00437D10(34)
	virtual cISC4Lot_00437D10 *GetOccupantLot(cOccupant_00437D10 *occupant);     // +0x38
};
extern cISC4LotManager_00437D10 *gLotManager_00437D10;                 // 0xB43D08

class cISC4View3DWin_00437D10
{
public:
	SLOT4_00437D10(0) SLOT4_00437D10(1) SLOT4_00437D10(2) SLOT4_00437D10(3) SLOT4_00437D10(4) SLOT4_00437D10(5) SLOT4_00437D10(6) SLOT4_00437D10(7) SLOT4_00437D10(8) SLOT_00437D10(90)
	virtual bool PickOccupant(int x, int y, cISC4PickedOccupant_00437D10 *&occupant);   // +0x94
};
// loads an image resource and holds it
class cImageHolder_00437D10
{
public:
	cImageHolder_00437D10(const cGZPersistResourceKey &key, int arg2, bool arg3);   // 0x602B00
	virtual ~cImageHolder_00437D10();                                              // 0x602BE0
	void *image;
	cGZPersistResourceKey key;
	cRZString name;
	int field_0x28;
	bool field_0x2c;
};
class cIGZMouseFilter_00437D10
{
public:
	SLOT4_00437D10(0) SLOT4_00437D10(1) SLOT_00437D10(20)
	virtual int vfn_0x24(cISC4BuildingOccupant_00437D10 *building);
};
class cISC4City_00437D10
{
public:
	SLOT4_00437D10(0) SLOT4_00437D10(1) SLOT4_00437D10(2) SLOT4_00437D10(3) SLOT4_00437D10(4) SLOT4_00437D10(5) SLOT4_00437D10(6) SLOT4_00437D10(7) SLOT4_00437D10(8) SLOT4_00437D10(9) SLOT4_00437D10(a) SLOT4_00437D10(b)
	SLOT4_00437D10(c) SLOT4_00437D10(d) SLOT4_00437D10(e) SLOT4_00437D10(f) SLOT4_00437D10(10) SLOT4_00437D10(11) SLOT4_00437D10(12) SLOT4_00437D10(13) SLOT4_00437D10(14) SLOT4_00437D10(15) SLOT4_00437D10(16)
	SLOT_00437D10(170) SLOT_00437D10(174) SLOT_00437D10(178)
	virtual bool PositionToCell(float x, float z, int &cellX, int &cellZ);   // +0x17c
};
extern cISC4City_00437D10 *gCity_00437D10;                             // 0xB43CEC
class cISC4ResidentialSimulator_00437D10
{
public:
	SLOT4_00437D10(0) SLOT4_00437D10(1) SLOT4_00437D10(2) SLOT4_00437D10(3) SLOT4_00437D10(4) SLOT4_00437D10(5) SLOT4_00437D10(6) SLOT4_00437D10(7) SLOT4_00437D10(8) SLOT_00437D10(90)
	virtual float vfn_0x94(int cellX, int cellZ, int level);
	virtual float vfn_0x98(int cellX, int cellZ, int level);
};
extern cISC4ResidentialSimulator_00437D10 *gResidentialSimulator_00437D10;               // 0xB43DA4
class cQueryTarget_00437D10
{
public:
	SLOT4_00437D10(0) SLOT_00437D10(10) SLOT_00437D10(14) SLOT_00437D10(18)
	virtual bool vfn_0x1c(cISC4BuildingOccupant_00437D10 *building, int arg2, int arg3);
};
struct cMySimHouseTarget_00437D10
{
	char pad_0x00[0xb8];
	cQueryTarget_00437D10 query;                              // +0xb8
};
extern const float kMinCondition_00437D10;                    // 0xB07E04
void GetFirstRatingText_00437D10(float value, cRZString &text);    // 0x437A30
void GetSecondRatingText_00437D10(float value, cRZString &text);   // 0x437A80

class cSC4MySimInputControlChangeHouse_00437D10
{
public:
	bool OnMouseMove(int x, int y, uint32_t modifiers);
	char pad_0x00[0x1c];
	cISC4View3DWin_00437D10 *view;                             // +0x1c
	char pad_0x20[8];
	cMySimHouseTarget_00437D10 *target;                       // +0x28
	cAutoRef_00437D10<cISC4BuildingOccupant_00437D10> highlighted;     // +0x2c
	int oldHighlight;                                // +0x30
	cIGZMouseFilter_00437D10 *filter;                         // +0x34
	cAutoRef_00437D10<cSC4WinCalloutBox_00437D10> callout;             // +0x38
	cIGZWinOwner_00437D10 *validCursor;                       // +0x3c
	cIGZWin *invalidCursor;                          // +0x40
	int cursorOffsetY;                               // +0x44
	int cursorOffsetX;                               // +0x48
};

#pragma code_seg(".text$00437D10")
bool cSC4MySimInputControlChangeHouse_00437D10::OnMouseMove(int x, int y, uint32_t modifiers)
{
	cAutoRef_00437D10<cISC4PickedOccupant_00437D10> picked;
	cAutoRef_00437D10<cISC4BuildingOccupant_00437D10> building;
	cRZString name;
	if (view->PickOccupant(x, y, picked.p) && picked->GetType() == 0x278128a0
		&& picked->QueryInterface(0x87dda3a9, building.AsPPVoid())
		&& filter && filter->vfn_0x24(building) == 0
		&& building->vfn_0x24().AtLeast(kMinCondition_00437D10) && building->vfn_0x2c() == 1
		&& target->query.vfn_0x1c(building, 1, 1))
	{
		cISC4LotManager_00437D10 *lotManager = gLotManager_00437D10;
		int level = lotManager->GetOccupantLot(building->AsOccupant())->vfn_0xa4();
		building->GetName(name);
		cOccupant_00437D10 *occupant = building->AsOccupant();
		cISC4Lot_00437D10 *lot = gLotManager_00437D10->GetOccupantLot(occupant);
		bool ready = false;
		if (lot)
			ready = lot->vfn_0x84() == 3;
		if (ready)
		{
			invalidCursor->HideWindow();
			validCursor->AsWin()->GZWinMoveTo(x - cursorOffsetX, y - cursorOffsetY);
			validCursor->AsWin()->ShowWindow();
			if (highlighted)
			{
				highlighted->AsOccupant()->SetHighlight(oldHighlight, 0);
				highlighted.Clear();
			}
			highlighted = building;
			oldHighlight = building->AsOccupant()->GetHighlight();
			building->AsOccupant()->SetHighlight(1, 0);
			if (!callout)
			{
				callout = new cSC4WinCalloutBox_00437D10;
				callout->vfn_0x2c(0xa85f1a83);
				callout->vfn_0x28(0xa52f5c6);
				callout->vfn_0x30(0);
				cImageHolder_00437D10 icon(cGZPersistResourceKey(0x856ddbac, 0x46a006b0, 0x14416208), 1, false);
				callout->SetIcon(icon.image, 12, 10);
				GetMainWindow()->ChildAdd(callout->AsWin());
				cRZRect pointerArea_00437D10(-cursorOffsetX, -1000, cursorOffsetX, 28);
				callout->SetPointerArea(pointerArea_00437D10);
			}
			float fraction;
			switch (level)
			{
			case 1:
				fraction = 0.33f;
				break;
			case 2:
				fraction = 0.66f;
				break;
			case 3:
				fraction = 1.0f;
				break;
			}
			cImageHolder_00437D10 gauge_00437D10(cGZPersistResourceKey(0x856ddbac, 0x46a006b0, 0x1441621f), 1, false);
			callout->SetGauge(gauge_00437D10.image, 3, fraction);
			callout->SetTitle(name);
			cS3DVector3_00437D10 position;
			building->AsOccupant()->GetPosition(position);
			int cellX, cellZ;
			gCity_00437D10->PositionToCell(position.x, position.z, cellX, cellZ);
			cISC4ResidentialSimulator_00437D10 *source = gResidentialSimulator_00437D10;
			float first = source->vfn_0x94(cellX, cellZ, level);
			float second = source->vfn_0x98(cellX, cellZ, level);
			cRZString firstText;
			cRZString secondText;
			cRZString text;
			GetFirstRatingText_00437D10(first, firstText);
			GetSecondRatingText_00437D10(second, secondText);
			text.Sprintf("%s\n%s", firstText.c_str(), secondText.c_str());
			callout->SetText(text);
			callout->PointAt(cRZPoint(x + 1, y));
			callout->AsWin()->ShowWindow();
			return true;
		}
	}
	validCursor->AsWin()->HideWindow();
	invalidCursor->GZWinMoveTo(x - cursorOffsetX, y - cursorOffsetY);
	invalidCursor->ShowWindow();
	if (callout)
		callout->AsWin()->HideWindow();
	if (highlighted)
	{
		highlighted->AsOccupant()->SetHighlight(oldHighlight, 0);
		highlighted.Clear();
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
