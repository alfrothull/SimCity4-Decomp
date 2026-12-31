#include <list>
#include <map>
#include <stddef.h>
#include <vector>
#include "cRZAutoRefCount.h"
#include "cIGZIStream.h"
#include "cISC4Lot.h"
#include "gzcom.h"

class cIGZSerializable_006C35F0 : public cIGZUnknown
{
public:
	virtual bool Write(void *stream);
	virtual char Read(cIGZIStream *stream);	// byte result: the binary computes it with sbb al,al (bool gives sbb eax,eax)
	virtual uint32_t GetGZCLSID();
};

cIGZIStream *ReadBool_006C35F0(cIGZIStream *stream, bool *value);	// 0x5D9FA0
bool ReadGZSerializable_006C35F0(cIGZIStream *stream, uint32_t iid, void **object, int flags);	// 0x5D9730

class cSCPropertyHolder_006C35F0
{
public:
	bool Read(cIGZIStream *stream);
	char pad_0x00[0x18];
};

// path of a trip; its copy constructor is the shared one at 0x459E80
struct cTripPath_006C35F0 : std::vector<uint8_t>
{
	cTripPath_006C35F0() {}
	cTripPath_006C35F0(const cTripPath_006C35F0 &other);
};

struct cSC4TripData_006C35F0
{
	cTripPath_006C35F0 path0;
	cTripPath_006C35F0 path1;
	uint32_t time;
	uint8_t field_0x1c, field_0x1d, field_0x1e, field_0x1f;
	uint16_t field_0x20, field_0x22;
	float length;
	uint32_t destination;
	bool Read(cIGZIStream *stream);	// 0x70E160
};

typedef std::map<unsigned long, uint16_t> CapacityMap_006C35F0;

// the game's resize() takes only the count (0x6C3560)
struct CapacityMapVector_006C35F0 : std::vector<CapacityMap_006C35F0> { void resize(uint32_t count); };

class cSC4Lot_006C35F0 : public cISC4Lot, public cIGZSerializable_006C35F0
{
public:
	virtual char Read(cIGZIStream *stream);
	// the binary forms the address of the whole lot (this - 4) for this update, but uses this + 0x75 for the read above it
	void SetFlag8_006C35F0(bool value)
	{
		if (value)
			flags |= 8;
		else
			flags &= ~8;
	}

	cSCPropertyHolder_006C35F0 properties;	// +0x08
	uint8_t bounds[4];	// +0x20
	float field_0x24, field_0x28, field_0x2c;
	uint32_t field_0x30;
	int field_0x34;
	uint32_t field_0x38, field_0x3c;
	char pad_0x40[0xc];
	void *building;	// +0x4c
	cRZAutoRefCount<cIGZUnknown> configuration;	// +0x50
	CapacityMapVector_006C35F0 capacities;	// +0x54
	CapacityMap_006C35F0 jobs;	// +0x60
	float field_0x6c, field_0x70, field_0x74;
	bool loaded;	// +0x78
	uint8_t flags;	// +0x79
	uint8_t field_0x7a, field_0x7b, field_0x7c, field_0x7d, field_0x7e;
	uint8_t habitationState;	// +0x7f
	uint8_t field_0x80, field_0x81, field_0x82, field_0x83;
	std::list<cSC4TripData_006C35F0> trips;	// +0x84
	uint8_t field_0x88;
};

#pragma code_seg(".text$006C35F0")
char cSC4Lot_006C35F0::Read(cIGZIStream *stream)
{
	uint16_t version;
	loaded = true;
	stream->GetUint16(reinterpret_cast<unsigned short &>(version));
	if (version > 8)
		return false;
	stream->GetUint32(field_0x30);
	stream->GetUint8(flags);
	if (version < 6)
	{
		int corners[4];
		stream->GetSint32(corners[0]);
		stream->GetSint32(corners[1]);
		stream->GetSint32(corners[2]);
		stream->GetSint32(corners[3]);
		bounds[0] = (uint8_t)corners[0];
		bounds[2] = (uint8_t)corners[2];
		bounds[1] = (uint8_t)corners[1];
		bounds[3] = (uint8_t)corners[3];
	}
	else
	{
		uint8_t *corner = bounds;	// kept in ebx over the four calls
		stream->GetUint8(*corner);
		stream->GetUint8(*(corner + 1));
		stream->GetUint8(*(corner + 2));
		stream->GetUint8(*(corner + 3));
	}
	if (version < 6)
	{
		{
			int value;
			stream->GetSint32(value);
			field_0x7a = (uint8_t)value;
		}
		{
			int value;
			stream->GetSint32(value);
			field_0x7b = (uint8_t)value;
		}
	}
	else
	{
		stream->GetUint8(field_0x7a);
		stream->GetUint8(field_0x7b);
	}
	stream->GetFloat32(field_0x24);
	stream->GetFloat32(field_0x2c);
	stream->GetFloat32(field_0x28);
	if (version < 6)
	{
		{
			int value;
			stream->GetSint32(value);
			field_0x7c = (uint8_t)value;
		}
		{
			int value;
			stream->GetSint32(value);
			field_0x7d = (uint8_t)value;
		}
	}
	else
	{
		stream->GetUint8(field_0x7c);
		stream->GetUint8(field_0x7d);
	}
	stream->GetUint8(field_0x7e);
	stream->GetUint8(habitationState);
	stream->GetUint8(field_0x80);
	stream->GetUint8(field_0x81);
	uint8_t wealthType;
	stream->GetUint8(wealthType);
	field_0x82 = wealthType;
	if (version < 6)
	{
		bool value;
		ReadBool_006C35F0(stream, &value);
		SetVerticesAreLocked(value);
	}
	stream->GetUint32(field_0x38);
	stream->GetUint32(field_0x3c);
	if (version < 6)
	{
		bool value;
		ReadBool_006C35F0(stream, &value);
		SetFlag8_006C35F0(value);
		ReadBool_006C35F0(stream, &value);
		SetHasPower(value);
		ReadBool_006C35F0(stream, &value);
		SetHistorical(value);
	}
	stream->GetUint8(field_0x83);
	ReadGZSerializable_006C35F0(stream, 0x6a233069, &building, 0);
	ReadGZSerializable_006C35F0(stream, 0xe818fced, configuration.AsPPVoid(), 0);

	uint8_t mapCount;
	stream->GetUint8(mapCount);
	capacities.resize(mapCount);
	for (int i = 0; i < mapCount; i++)
	{
		uint8_t entryCount;
		stream->GetUint8(entryCount);
		for (int j = 0; j < entryCount; j++)
		{
			unsigned long key;
			uint16_t value;
			stream->GetUint32(*((uint32_t *)&key));
			stream->GetUint16(reinterpret_cast<unsigned short &>(value));
			capacities[i][key] = value;
		}
	}
	uint8_t jobCount;
	stream->GetUint8(jobCount);
	for (int k = 0; k < jobCount; k++)
	{
		unsigned long key;
		uint16_t value;
		stream->GetUint32(*((uint32_t *)&key));
		stream->GetUint16(reinterpret_cast<unsigned short &>(value));
		jobs[key] = value;
	}
	stream->GetFloat32(field_0x6c);
	stream->GetFloat32(field_0x70);
	stream->GetFloat32(field_0x74);
	properties.Read(stream);
	if (version > 6)
	{
		uint32_t tripCount;
		stream->GetUint32(tripCount);
		for (uint32_t i = 0; i < tripCount; i++)
		{
			cSC4TripData_006C35F0 trip;
			if (!trip.Read(stream))
				return false;
			trips.push_back(trip);
		}
	}
	if (version > 7)
		stream->GetUint8(field_0x88);
	return !stream->GetError();
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
