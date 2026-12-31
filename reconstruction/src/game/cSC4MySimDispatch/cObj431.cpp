#include "gzcom.h"
#include "cS3DVector3.h"
#include "cIGZMessageServer2.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4Automaton.h"
#include "cISC4Occupant.h"

template <class T> class cRZOccupantRef
{
public:
	cRZOccupantRef() : p(0) {}
	~cRZOccupantRef()
	{
		if (p)
			p->Release();
	}
	cRZOccupantRef &operator=(T *q)
	{
		if (p != q)
		{
			if (q)
				q->AddRef();
			T *old = p;
			p = q;
			if (old)
				old->Release();
		}
		return *this;
	}
	void **AsPPVoid();   // 0x004F20A0
	T *operator->() const { return p; }
	operator T *() const { return p; }

	T *p;
};

// one step of the commute; type 0xfe marks a change of vehicle
struct SwitchPathSegment
{
	uint8_t cellX, cellZ;
	uint8_t travelType;
};
// The path is a deque of segments. It is declared here because its copies in the binary differ from
// the ones of the repository's <deque>: the range constructor takes no allocator, and the iterators
// are returned into temporaries and then copied as plain structs.
struct cPathIterator
{
	SwitchPathSegment *current, *first, *last;
	SwitchPathSegment **node;

	cPathIterator operator+(int32_t n) const;   // 0x00432150
};
class cPath
{
public:
	cPath(cPathIterator first, cPathIterator last);   // 0x004344A0
	~cPath();                                         // 0x004334B0
	uint32_t size() const;                            // 0x00431DB0
	cPathIterator begin();                            // 0x006C5FE0
	cPathIterator end();                              // 0x00431AC0

	cPathIterator start, finish;
	SwitchPathSegment **map;
	uint32_t mapSize;
};
class cISC4TrafficAutomaton : public cIGZUnknown   // interface 0x8b99ee7c
{
public:
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void vfn_0x38() = 0;
	virtual void vfn_0x3c() = 0;
	virtual void vfn_0x40() = 0;
	virtual void vfn_0x44() = 0;
	virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0;
	virtual void vfn_0x50() = 0;
	virtual void vfn_0x54() = 0;
	virtual void vfn_0x58() = 0;
	virtual void vfn_0x5c() = 0;
	virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0;
	virtual void vfn_0x68() = 0;
	virtual void vfn_0x6c() = 0;
	virtual void vfn_0x70() = 0;
	virtual void vfn_0x74() = 0;
	virtual void vfn_0x78() = 0;
	virtual void vfn_0x7c() = 0;
	virtual void vfn_0x80() = 0;
	virtual void vfn_0x84() = 0;
	virtual void vfn_0x88() = 0;
	virtual void vfn_0x8c() = 0;
	virtual void vfn_0x90() = 0;
	virtual void vfn_0x94() = 0;
	virtual void vfn_0x98() = 0;
	virtual void vfn_0x9c() = 0;
	virtual void vfn_0xa0() = 0;
	virtual void vfn_0xa4() = 0;
	virtual void vfn_0xa8() = 0;
	virtual void vfn_0xac() = 0;
	virtual void vfn_0xb0() = 0;
	virtual void vfn_0xb4() = 0;
	virtual void vfn_0xb8() = 0;
	virtual void vfn_0xbc() = 0;
	virtual void vfn_0xc0() = 0;
	virtual void vfn_0xc4() = 0;
	virtual void vfn_0xc8() = 0;
	virtual void vfn_0xcc() = 0;
	virtual void vfn_0xd0() = 0;
	virtual void vfn_0xd4() = 0;
	virtual void vfn_0xd8() = 0;
	virtual void vfn_0xdc() = 0;
	virtual void vfn_0xe0() = 0;
	virtual void vfn_0xe4() = 0;
	virtual void vfn_0xe8() = 0;
	virtual void vfn_0xec() = 0;
	virtual void vfn_0xf0() = 0;
	virtual void vfn_0xf4() = 0;
	virtual void vfn_0xf8() = 0;
	virtual void vfn_0xfc() = 0;
	virtual void vfn_0x100() = 0;
	virtual void vfn_0x104() = 0;
	virtual void vfn_0x108() = 0;
	virtual void vfn_0x10c() = 0;
	virtual void vfn_0x110() = 0;
	virtual void vfn_0x114() = 0;
	virtual void vfn_0x118() = 0;
	virtual void vfn_0x11c() = 0;
	virtual void vfn_0x120() = 0;
	virtual void vfn_0x124() = 0;
	virtual void vfn_0x128() = 0;
	virtual void vfn_0x12c() = 0;
	virtual void vfn_0x130() = 0;
	virtual void vfn_0x134() = 0;
	virtual void vfn_0x138() = 0;
	virtual void vfn_0x13c() = 0;
	virtual void vfn_0x140() = 0;
	virtual void vfn_0x144() = 0;
	virtual void vfn_0x148() = 0;
	virtual void vfn_0x14c() = 0;
	virtual void vfn_0x150() = 0;
	virtual void vfn_0x154() = 0;
	virtual void vfn_0x158() = 0;
	virtual void vfn_0x15c() = 0;
	virtual void vfn_0x160() = 0;
	virtual void vfn_0x164() = 0;
	virtual void vfn_0x168() = 0;
	virtual void vfn_0x16c() = 0;
	virtual void vfn_0x170() = 0;
	virtual void vfn_0x174() = 0;
	virtual void vfn_0x178() = 0;
	virtual void vfn_0x17c() = 0;
	virtual void vfn_0x180() = 0;
	virtual void vfn_0x184() = 0;
	virtual void vfn_0x188() = 0;
	virtual void vfn_0x18c() = 0;
	virtual void vfn_0x190() = 0;
	virtual void vfn_0x194() = 0;
	virtual void vfn_0x198() = 0;
	virtual void vfn_0x19c() = 0;
	virtual void vfn_0x1a0() = 0;
	virtual void vfn_0x1a4() = 0;
	virtual void vfn_0x1a8() = 0;
	virtual void vfn_0x1ac() = 0;
	virtual void vfn_0x1b0() = 0;
	virtual void vfn_0x1b4() = 0;
	virtual void vfn_0x1b8() = 0;
	virtual void vfn_0x1bc() = 0;
	virtual void vfn_0x1c0() = 0;
	virtual void vfn_0x1c4() = 0;
	virtual void vfn_0x1c8() = 0;
	virtual void vfn_0x1cc() = 0;
	virtual void vfn_0x1d0() = 0;
	virtual void vfn_0x1d4() = 0;
	virtual void vfn_0x1d8() = 0;
	virtual void vfn_0x1dc() = 0;
	virtual void vfn_0x1e0() = 0;
	virtual void vfn_0x1e4() = 0;
	virtual void vfn_0x1e8() = 0;
	virtual void vfn_0x1ec() = 0;
	virtual void vfn_0x1f0() = 0;
	virtual void vfn_0x1f4() = 0;
	virtual void vfn_0x1f8() = 0;
	virtual void vfn_0x1fc() = 0;
	virtual void vfn_0x200() = 0;
	virtual void vfn_0x204() = 0;
	virtual void vfn_0x208() = 0;
	virtual void vfn_0x20c() = 0;
	virtual void vfn_0x210() = 0;
	virtual void vfn_0x214() = 0;
	virtual void vfn_0x218() = 0;
	virtual void vfn_0x21c() = 0;
	virtual void vfn_0x220() = 0;
	virtual void vfn_0x224() = 0;
	virtual void vfn_0x228() = 0;
	virtual void vfn_0x22c() = 0;
	virtual void vfn_0x230() = 0;
	virtual void vfn_0x234() = 0;
	virtual void vfn_0x238() = 0;
	virtual void vfn_0x23c() = 0;
	virtual cPath *GetRouteInfo() = 0;   // 0x240
	virtual void SetRouteInfo(const cPath &path, bool a, bool b) = 0;   // 0x244
};
class cIGZMessage2 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0;
	virtual uint32_t GetType() = 0;   // 0x10
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual uint8_t GetByte() = 0;   // 0x24
	virtual cISC4Automaton *GetAutomaton() = 0;   // 0x28
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual int32_t GetData1() = 0;   // 0x38
	virtual void vfn_0x3c() = 0;
	virtual void vfn_0x40() = 0;
	virtual void vfn_0x44() = 0;
	virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0;
	virtual void vfn_0x50() = 0;
	virtual void vfn_0x54() = 0;
	virtual void vfn_0x58() = 0;
	virtual void vfn_0x5c() = 0;
	virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0;
	virtual void vfn_0x68() = 0;
	virtual void vfn_0x6c() = 0;
	virtual void vfn_0x70() = 0;
	virtual void vfn_0x74() = 0;
	virtual void vfn_0x78() = 0;
	virtual void vfn_0x7c() = 0;
	virtual void vfn_0x80() = 0;   // called before GetByte
};
class cISC4VehicleManager : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual bool vfn_0x34() = 0;
	virtual void vfn_0x38() = 0;
	virtual void vfn_0x3c() = 0;
	virtual void vfn_0x40() = 0;
	virtual void vfn_0x44() = 0;
	virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0;
	virtual void vfn_0x50() = 0;
	virtual void vfn_0x54() = 0;
	virtual void vfn_0x58() = 0;
	virtual void vfn_0x5c() = 0;
	virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0;
	virtual void vfn_0x68() = 0;
	virtual void vfn_0x6c() = 0;
	virtual void vfn_0x70() = 0;
	virtual void vfn_0x74() = 0;
	virtual void vfn_0x78() = 0;
	virtual void vfn_0x7c() = 0;
	virtual void vfn_0x80() = 0;
	virtual void vfn_0x84() = 0;
	virtual void vfn_0x88(int32_t value) = 0;
	virtual bool vfn_0x8c() = 0;
};
class cRZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	uint32_t refCount;   // 0x04
};

struct cCell
{
	int32_t x, z;
};
bool __cdecl operator!=(const cCell &a, const cCell &b);   // 0x007AA8E0

// where a commute starts or ends
struct cLocation
{
	cRZOccupantRef<cISC4Occupant> occupant;   // 0x00
	float x;                                   // 0x04
	float z;                                   // 0x08
	cCell cell;                                // 0x0c
	cCell neighbor;                            // 0x14
	bool inCity;                               // 0x1c
	bool isSet;                                // 0x1d
	int32_t field_0x20;
	int32_t field_0x24;

	cLocation();                               // 0x00431320
	void SetPosition(float x, float z);        // 0x00431400
};

extern cIGZMessageServer2 *DAT_00b43ccc;
extern cISC4VehicleManager *DAT_00b43d44;

class cSC4MySimDispatch : public cRZUnknown, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual bool DoMessage(cIGZMessage2 *message);

	void SendChange(uint32_t property, int32_t oldValue, int32_t newValue, int32_t extra);   // 0x00431A30
	void SetNextPathLeg();                         // 0x00434230
	void Update();                                 // 0x004365C0
	bool SetFlag(uint32_t mask, bool on);          // 0x00431BC0
	bool GoTo(cLocation &destination);             // 0x00437130
	void OnLoaded();                               // 0x00433EB0

	// the binary shifts the flag down and tests bit 0: the bit is read as a bool value
	bool GetFlagBit0() const { return flags & 1; }
	bool GetFlagBit16() const { return (flags >> 16) & 1; }
	bool GetFlagBit17() const { return (flags >> 17) & 1; }
	bool field_0x10;
	int32_t radius;                                // 0x14, in cells
	char pad_0x18[0x34 - 0x18];
	int32_t changeCount;                           // 0x34
	int32_t field_0x38;
	int32_t field_0x3c;
	int32_t state;                                 // 0x40
	int32_t previousState;                         // 0x44
	uint32_t flags;                                // 0x48
	int32_t field_0x4c;
	char pad_0x50[0x5c - 0x50];
	cLocation current;                             // 0x5c
	cLocation home;                                // 0x84
	cLocation destination;                         // 0xac
	cLocation field_0xd4;
	char pad_0xfc[0x118 - 0xfc];
	cRZOccupantRef<cISC4Occupant> traveler;       // 0x118
	char pad_0x11c[0x124 - 0x11c];
	void *picker;                                  // 0x124
	char pad_0x128[0x188 - 0x128];
	bool isLoaded;                                 // 0x188
};
#pragma code_seg(".text$00431BC0")
// 0x00431BC0 (integrated in cObj431.cpp). Its body is visible here: every call with a constant second
// argument is expanded in DoMessage, the one with a computed argument is a call.
bool cSC4MySimDispatch::SetFlag(uint32_t mask, bool on)
{
	uint32_t oldFlags = flags;
	if (on)
		flags |= mask;
	else
		flags &= ~mask;
	if (oldFlags != flags)
	{
		SendChange(0x4bb2d020, oldFlags, flags, 0);
		changeCount++;
	}
	return true;
}
#pragma code_seg()
#pragma code_seg(".text$00437500")
// follows the traveler of the commute and the state of the city view
bool cSC4MySimDispatch::DoMessage(cIGZMessage2 *message)
{
	switch (message->GetType())
	{
	case 0x0bb324bd:
		if (GetFlagBit16() && message->GetData1() == 1)
			vfn_0x20();
		break;
	case 0x09d92fc3:
		switch (message->GetData1())
		{
		case 5:
			if (state == 2 && !GetFlagBit16())
			{
				cRZOccupantRef<cISC4TrafficAutomaton> follower;
				traveler->QueryInterface(0x8b99ee7c, follower.AsPPVoid());
				cPath *path = follower->GetRouteInfo();
				if (path->size() > 1)
				{
					cPath rest(path->begin() + 1, path->end());
					follower->SetRouteInfo(rest, true, false);
				}
				else
				{
					cS3DVector3 position;
					traveler->GetPosition(reinterpret_cast<cS3DVector3 *>(&position));
					current.SetPosition(position.x, position.z);
					SetFlag(0x420, true);
					SetNextPathLeg();
					Update();
				}
			}
			break;
		case 1:
			if (GetFlagBit0())
			{
				SetFlag(0x2000, true);
				Update();
			}
			break;
		case 9:
			if (traveler && message->GetAutomaton()->AsOccupant() == traveler)
			{
				if (current.occupant)
				{
					current.occupant = 0;
					changeCount++;
				}
				if (GetFlagBit17())
				{
					SetFlag(0x20000, false);
					vfn_0x1c();
				}
				cS3DVector3 position;
				traveler->GetPosition(reinterpret_cast<cS3DVector3 *>(&position));
				cLocation location;
				location.SetPosition(position.x, position.z);
				if (location.cell != current.cell && !GetFlagBit16())
				{
					int32_t dx = location.cell.x - destination.cell.x;
					int32_t dz = location.cell.z - destination.cell.z;
					SetFlag(0x8000, dz * dz + dx * dx < radius * radius);
				}
				current.SetPosition(position.x, position.z);
			}
			break;
		case 2:
			if (traveler && message->GetAutomaton()->AsOccupant() == traveler)
			{
				if (GetFlagBit16())
				{
					vfn_0x20();
				}
				else
				{
					GoTo(destination);
					SetFlag(0x401, true);
				}
			}
			break;
		}
		break;
	case 0x26d31ec1:
		if (isLoaded)
		{
			OnLoaded();
			isLoaded = false;
			DAT_00b43ccc->RemoveNotification(this, 0x26d31ec1);
			SendChange(0x4bb2d020, 0, flags, 0);
			SendChange(0x4bb2cfc0, -2, state, 0);
		}
		break;
	case 0x44778231:
		if (picker)
			field_0x4c += 5;
		break;
	case 0x86ad10ee:
		if (picker)
			Update();
		break;
	case 0xa6b79601:
	case 0xa6b79611:
	{
		cISC4VehicleManager *view = DAT_00b43d44;   // read before field_0x10 is tested
		if (field_0x10 && !view->vfn_0x8c() && !view->vfn_0x34())
		{
			view->vfn_0x88(0);
			field_0x10 = false;
		}
		break;
	}
	case 0x8bbbd22a:
		message->vfn_0x80();
		field_0x10 = message->GetByte();
		break;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/cSC4MySimDispatch/cObj431.cpp
// merge-vas: 00437500

// Functions around 0x431000. The owning classes are not identified yet, so
// they carry placeholder names derived from their addresses.
#include "cRZAutoRefCount.h"
union cObj431Flags_00431180
{
	uint32_t all;
	struct
	{
		unsigned b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1, b8 : 1;
	} bits;
};
struct cObj431_00431180
{
	cIGZUnknown *m00;
	float m04;
	float m08;
	int m0C;
	int m10;
	int m14;
	int m18;
	bool m1C;
	bool m1D;
	char pad_0xad1e[2];
	int m20;
	int m24;
	char pad_0x28[0x34 - 0x28];
	int m34;               // bumped whenever the flags change
	char pad_0x38[0x48 - 0x38];
	cObj431Flags_00431180 m48;
	int m4C;
	int m50;
	int m54;
	char pad_0x58[0x84 - 0x58];
	char m84[0xAC - 0x84];
	char mAC[0xD4 - 0xAC];
	char mD4[4];

	int Equals(const int *o) const;
	void SetCell(int x, int y);
	bool MarkDirty();
	bool HasFlag(uint32_t mask) const;
	char *Get84();
	char *GetAC();
	char *GetD4();
	bool SetFlag(uint32_t mask, bool on);
	void Notify(uint32_t msg, uint32_t oldFlags, uint32_t newFlags, int extra);
	void Refresh100();
	void Update();
};
#pragma code_seg(".text$00431180")
int cObj431_00431180::Equals(const int *o) const
{
	const int *s = (const int *)this;
	if (s[0] == o[0] && s[1] == o[1] && s[2] == o[2])
		return 1;
	return 0;
}
#pragma code_seg(".text$004311B0")
void cObj431_00431180::SetCell(int x, int y)
{
	m0C = x;
	m10 = y;
	m04 = (float)(x << 4);
	m08 = (float)(y << 4);
}
#pragma code_seg(".text$004311E0")
bool cObj431_00431180::MarkDirty()
{
	return m1D = true;
}
#pragma code_seg(".text$00431260")
bool cObj431_00431180::HasFlag(uint32_t mask) const
{
	return (m48.all & mask) != 0;
}
#pragma code_seg(".text$00431290")
char *cObj431_00431180::GetAC()
{
	return mAC;
}
#pragma code_seg(".text$004312A0")
char *cObj431_00431180::Get84()
{
	return m84;
}
#pragma code_seg(".text$004312B0")
char *cObj431_00431180::GetD4()
{
	return mD4;
}
#pragma code_seg(".text$00431FE0")
void cObj431_00431180::Update()
{
	bool keep = m48.bits.b8 != 0;
	Refresh100();
	reinterpret_cast<cSC4MySimDispatch *>(this)->SetFlag(0x100, keep);
}
// --- equality including a sub-object compare --------------------------------
bool __cdecl SubEquals_00424EC0_00431180(const void *a, const void *b);
struct cObj431b_00431180
{
	int m00;
	int m04;
	int m08;
	int m0C;
	int m10;
	char m14[8];
	bool m1C;
	bool m1D;
	int Equals(const cObj431b_00431180 &o) const;
};
#pragma code_seg(".text$00431640")
int cObj431b_00431180::Equals(const cObj431b_00431180 &o) const
{
	if (m1C == o.m1C && m00 == o.m00 && m1D == o.m1D && m0C == o.m0C && m10 == o.m10 &&
	    SubEquals_00424EC0_00431180(m14, o.m14))
		return 1;
	return 0;
}
// --- interface probe ------------------------------------------------------------
#pragma code_seg(".text$00431730")
bool __stdcall SupportsInterface87DDA3A9_00431180(cIGZUnknown **pp)
{
	cRZAutoRefCount<cIGZUnknown> r;
	if (*pp && (*pp)->QueryInterface(0x87DDA3A9, (void **)&r.p))
		return true;
	return false;
}
// --- 00434DF0 -------------------------------------------------------------------
struct Cell3_00431180
{
	char a, b;
	unsigned char c;
};
struct CellArray_00431180
{
	Cell3_00431180 *At(int i);
};
struct cObj434DF0_00431180
{
	char pad_0xad[0x2C];
	int m2C;
	int m30;
	char pad_0x34[0x128 - 0x34];
	CellArray_00431180 m128;
	void Advance();
	bool HasMore();
};
#pragma code_seg(".text$00434DF0")
bool cObj434DF0_00431180::HasMore()
{
	if (m30 < m2C)
	{
		Advance();
		if (m30 < m2C && m128.At(m30)->c != 0xFE)
			return true;
	}
	return false;
}
