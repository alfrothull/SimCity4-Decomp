#include <deque>
#include <map>
#include "gzcom.h"
#include "cRZString.h"

// smart pointer with the copy operations that the location records use
template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	cRZAutoRefCount(const cRZAutoRefCount &src) : p(src.p)
	{
		if (p)
			p->AddRef();
	}
	~cRZAutoRefCount()
	{
		if (p)
			p->Release();
	}
	// for an out-parameter: releases the current object first
	void **AsPPVoid()
	{
		if (p)
		{
			T *old = p;
			p = 0;
			old->Release();
		}
		return (void **)&p;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }

	T *p;
};

class cIGZOStream_00434760;
class cIGZIStream_00434760 : public cIGZUnknown
{
public:
	virtual bool Skip(uint32_t n) = 0;
	virtual bool GetSint8_00434760(int8_t &v) = 0;
	virtual bool GetUint8(uint8_t &v) = 0;
	virtual bool GetSint16_00434760(int16_t &v) = 0;
	virtual bool GetUint16_00434760(uint16_t &v) = 0;
	virtual bool GetSint32(int32_t &v) = 0;     // 0x20
	virtual bool GetUint32_00434760(uint32_t &v) = 0;
	virtual bool GetSint64_00434760(int64_t &v) = 0;
	virtual bool GetUint64_00434760(uint64_t &v) = 0;
	virtual bool GetFloat32_00434760(float &v) = 0;
	virtual bool GetFloat64_00434760(double &v) = 0;
	virtual bool GetRZCharStr_00434760(char *p, uint32_t max) = 0;
	virtual bool GetGZStr(cIGZString &s) = 0;   // 0x3c
	virtual bool GetGZSerializable_00434760(cIGZUnknown &s) = 0;
	virtual bool GetVoid_00434760(void *p, uint32_t size) = 0;
	virtual bool GetError() = 0;                // 0x48
};
class cIGZSerializable_00434760 : public cIGZUnknown
{
public:
	virtual bool Write(cIGZOStream_00434760 &out) = 0;
	virtual bool Read(cIGZIStream_00434760 &in) = 0;
	virtual uint32_t GetGZCLSID() = 0;
};
class cIGZMessage2_00434760;
class cIGZMessageTarget2_00434760 : public cIGZUnknown
{
public:
	virtual bool DoMessage(cIGZMessage2_00434760 *message) = 0;
};
class cIGZMessageServer2_00434760 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00434760() = 0;
	virtual void vfn_0x10_00434760() = 0;
	virtual bool AddNotification(cIGZMessageTarget2_00434760 *target, uint32_t type) = 0;      // 0x14
	virtual bool RemoveNotification_00434760(cIGZMessageTarget2_00434760 *target, uint32_t type) = 0;   // 0x18
};
class cRZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	uint32_t refCount;   // 0x04
};
class cISC4Occupant_00434760 : public cIGZUnknown
{
};
class cISC4MySim_00434760 : public cIGZUnknown
{
};
class cISC4MySimVehicle_00434760 : public cIGZUnknown   // interface 0x681bd53a
{
};

// one step of the commute; type 0xfe marks a change of vehicle
struct SwitchPathSegment_00434760
{
	uint8_t cellX, cellZ;
	uint8_t travelType;
};
// three numbers that name the model, see SetModelOffset (0x00434FF0)
struct cModelKey_00434760
{
	uint32_t a, b, c;
	cModelKey_00434760() : a(0), b(0), c(0) {}
};
struct cModelOffset_00434760
{
	cModelKey_00434760 key;
	int32_t offset;
	cModelOffset_00434760() : offset(0) {}
};

// where a commute starts or ends; copied member by member (0x00425890)
struct cLocation_00434760
{
	cRZAutoRefCount<cISC4Occupant_00434760> occupant;   // 0x00
	float x;                                   // 0x04
	float z;                                   // 0x08
	int32_t cellX;                             // 0x0c
	int32_t cellZ;                             // 0x10
	int32_t neighborX_00434760;                         // 0x14
	int32_t neighborZ_00434760;                         // 0x18
	bool inCity_00434760;                               // 0x1c
	bool isSet_00434760;                                // 0x1d
	int32_t field_0x20_00434760;
	int32_t field_0x24_00434760;

	cLocation_00434760() : cellX(-1), cellZ(-1), neighborX_00434760(-1), neighborZ_00434760(-1), inCity_00434760(true), isSet_00434760(false),
		field_0x20_00434760(0), field_0x24_00434760(0)
	{
		x = -16.0f;
		z = -16.0f;
	}
	bool Read(cIGZIStream_00434760 &in);                // 0x00431590
};

bool __cdecl ReadBool_00434760(cIGZIStream_00434760 &in, bool &value);                                           // 0x005D9FA0
bool __cdecl ReadGZSerializable_00434760(cIGZIStream_00434760 &in, uint32_t iid, void **object, int32_t flags);  // 0x005D9730
bool __cdecl ReadModelKey_00434760(cIGZIStream_00434760 &in, cModelKey_00434760 &key);                                    // 0x005DA070

extern cIGZMessageServer2_00434760 *DAT_00b43ccc_00434760;

class cSC4MySimDispatch_00434760 : public cRZUnknown, public cIGZMessageTarget2_00434760, public cIGZSerializable_00434760
{
public:
	enum eState_00434760 { kStateNone };   // read through an int32_t, so not an integer member; other values unknown

	virtual bool Read(cIGZIStream_00434760 &in);

	bool field_0x10;
	int32_t field_0x14;
	int32_t field_0x18;
	int32_t field_0x1c;
	int32_t field_0x20_00434760;
	int32_t field_0x24_00434760;
	int32_t field_0x28;
	int32_t legEnd;                                  // 0x2c, first segment behind the current leg
	int32_t legStart;                                // 0x30
	int32_t changeCount;                             // 0x34
	int32_t field_0x38;
	int32_t field_0x3c;
	eState_00434760 state;                                    // 0x40
	eState_00434760 previousState;                            // 0x44
	int32_t flags;                                   // 0x48
	int32_t field_0x4c;
	int32_t field_0x50;
	int32_t field_0x54;
	int32_t field_0x58;
	cLocation_00434760 field_0x5c;
	cLocation_00434760 home;                                  // 0x84
	cLocation_00434760 field_0xac;
	cLocation_00434760 field_0xd4;
	cRZAutoRefCount<cISC4Occupant_00434760> field_0xfc;
	int32_t field_0x100;
	cRZString field_0x104;
	cRZAutoRefCount<cISC4Occupant_00434760> field_0x118;
	cRZAutoRefCount<cISC4MySim_00434760> mySim;               // 0x11c
	cRZAutoRefCount<cISC4MySimVehicle_00434760> vehicle;      // 0x120
	void *picker;                                    // 0x124
	std::deque<SwitchPathSegment_00434760> path;              // 0x128
	std::map<long, cModelOffset_00434760> modelOffsets;       // 0x150
	eState_00434760 field_0x15c;
	std::deque<cLocation_00434760> locations;                 // 0x160
	bool isLoaded;                                   // 0x188
};
#pragma code_seg(".text$00434760")
// loads the dispatch state; false when the stream has failed
bool cSC4MySimDispatch_00434760::Read(cIGZIStream_00434760 &in)
{
	int32_t version = 0;
	in.GetSint32(version);
	ReadBool_00434760(in, field_0x10);
	in.GetSint32(field_0x14);
	in.GetSint32(field_0x18);
	in.GetSint32(field_0x1c);
	in.GetSint32(field_0x20_00434760);
	in.GetSint32(field_0x24_00434760);
	in.GetSint32(field_0x28);
	in.GetSint32(legEnd);
	in.GetSint32(legStart);
	in.GetSint32(changeCount);
	in.GetSint32(field_0x38);
	in.GetSint32(field_0x3c);
	int32_t value;
	in.GetSint32(value);
	state = static_cast<eState_00434760>(value);
	in.GetSint32(value);
	previousState = static_cast<eState_00434760>(value);
	in.GetSint32(flags);
	in.GetSint32(field_0x4c);
	in.GetSint32(field_0x50);
	in.GetSint32(field_0x54);
	in.GetSint32(field_0x58);
	field_0x5c.Read(in);
	home.Read(in);
	field_0xac.Read(in);
	field_0xd4.Read(in);
	ReadGZSerializable_00434760(in, 0x26bb767e, field_0xfc.AsPPVoid(), 0);
	in.GetSint32(field_0x100);
	in.GetGZStr(field_0x104);
	ReadGZSerializable_00434760(in, 0x26bb767e, field_0x118.AsPPVoid(), 0);
	ReadGZSerializable_00434760(in, 0x8bc01ffe, mySim.AsPPVoid(), 0);
	ReadGZSerializable_00434760(in, 0x681bd53a, vehicle.AsPPVoid(), 0);

	int32_t count;
	int i;   // one counter for the three loops: the last loop keeps it in the slot of the first one
	in.GetSint32(count);
	for (i = 0; i < count; i++)
	{
		SwitchPathSegment_00434760 segment;
		in.GetUint8(segment.cellX);
		in.GetUint8(segment.cellZ);
		in.GetUint8(segment.travelType);
		path.push_back(segment);
	}

	std::map<long, cModelOffset_00434760>::value_type entry;
	in.GetSint32(count);
	for (i = 0; i < count; i++)
	{
		in.GetSint32(reinterpret_cast<int32_t &>(const_cast<long &>(entry.first)));
		ReadModelKey_00434760(in, entry.second.key);
		in.GetSint32(entry.second.offset);
		modelOffsets.insert(entry);
	}
	in.GetSint32(value);
	field_0x15c = static_cast<eState_00434760>(value);

	cLocation_00434760 location;
	in.GetSint32(count);
	for (i = 0; i < count; i++)
	{
		location.Read(in);
		locations.push_back(location);
	}

	DAT_00b43ccc_00434760->AddNotification(this, 0x26d31ec1);
	isLoaded = !in.GetError();
	return isLoaded;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
